// Layouts de clases: combina las declaraciones de IV-SDK, IV-SDK.NET y plugin-sdk (plugin_IV) y las
// contrasta estaticamente con el EXE canonico. Genera docs/MemoryMap/layouts.csv y Layouts.md.
// Solo lee; no ejecuta ni modifica el juego. capstone.dll (x64) por P/Invoke: compilar con /platform:x64.
//
// Evidencia usada:
//   tamano   push <tam> + call <asignador> seguido de escritura de vtable o de un constructor (confirma);
//            ranura de un pool, con nombre o construido en linea (solo cota superior);
//   campos   accesos [this+off] en metodos virtuales, constructores, direcciones de miembro de los SDK,
//            funciones "confirmado" de inventory_cped.csv y llamadas directas con ECX=this;
//   bases    RTTI (classes.csv).
// El EXE confirma posicion y ancho, nunca el nombre: los nombres son los del SDK.
//
// Enlace pendiente en la herramienta: <Compile Include="ClassLayouts.cs" /> en el csproj y en Program.cs
//   case "layouts": return ClassLayouts.Run(root, exe, capstone, Path.Combine(root, "docs", "MemoryMap"));
// Compilacion independiente: /define:CLASSLAYOUTS_STANDALONE junto con Csv.cs y Repo.cs; argumentos:
//   <raiz ReIV> <GTAIV.exe> <capstone.dll> [carpeta de salida]
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;

namespace ReIV.Tools
{
    public static class ClassLayouts
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        const string Confirmed = "confirmado_exe", Consistent = "consistente", SdkOnly = "solo_sdk", Contra = "contradiccion";
        static readonly string[] Priority = { "CEntity", "CDynamicEntity", "CPhysical", "CPed", "CPlayerPed", "CBaseDC", "CDrawRectDC", "CDrawSpriteDC" };

        // ================= 1. Lectura de cabeceras de los SDK =================
        sealed class Field { public string Name, Type; public long Off; public int Size; public bool Composite, Bit, Float, Pointer, Array; }
        sealed class Decl
        {
            public string Sdk, Name, Base, File, Body; public long Size = -1, ValidSize = -1; public bool Laid, Laying, Union, Virtual;
            public List<Field> Fields = new List<Field>(); public Dictionary<string, long> Offsets = new Dictionary<string, long>();
            public int Align = 1; public string Note = "";
        }

        sealed class Sdk
        {
            public string Name; public Dictionary<string, Decl> Classes = new Dictionary<string, Decl>(); public Dictionary<string, int> Enums = new Dictionary<string, int>();

            static readonly Dictionary<string, int> Builtin = new Dictionary<string, int>
            {
                {"bool",1},{"char",1},{"signed char",1},{"unsigned char",1},{"uint8_t",1},{"int8_t",1},{"uint8",1},{"int8",1},{"BYTE",1},{"u8",1},{"s8",1},
                {"short",2},{"unsigned short",2},{"uint16_t",2},{"int16_t",2},{"uint16",2},{"int16",2},{"WORD",2},{"wchar_t",2},{"u16",2},{"s16",2},
                {"int",4},{"unsigned int",4},{"unsigned",4},{"long",4},{"unsigned long",4},{"float",4},{"uint32_t",4},{"int32_t",4},{"uint32",4},{"int32",4},{"DWORD",4},{"size_t",4},{"std::size_t",4},{"u32",4},{"s32",4},{"BOOL",4},
                {"double",8},{"uint64_t",8},{"int64_t",8},{"__int64",8},{"unsigned __int64",8},{"u64",8},{"__m128",16}
            };

            public void Load(string dir)
            {
                foreach (var file in Directory.GetFiles(dir, "*.h", SearchOption.AllDirectories).OrderBy(f => f, StringComparer.Ordinal))
                {
                    var text = File.ReadAllText(file);
                    text = Regex.Replace(text, @"/\*.*?\*/", " ", RegexOptions.Singleline);
                    text = Regex.Replace(text, @"//[^\n]*", "");
                    text = Regex.Replace(text, @"^[ \t]*#[^\n]*", "", RegexOptions.Multiline);
                    Scan(text, "", file);
                    foreach (Match m in Regex.Matches(text, @"VALIDATE_SIZE\s*\(\s*([\w:]+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)"))
                    { Decl d = Find(m.Groups[1].Value, ""); if (d != null) d.ValidSize = Num(m.Groups[2].Value); }
                    foreach (Match m in Regex.Matches(text, @"VALIDATE_OFFSET\s*\(\s*([\w:]+)\s*,\s*(\w+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)"))
                    { Decl d = Find(m.Groups[1].Value, ""); if (d != null) d.Offsets[m.Groups[2].Value] = Num(m.Groups[3].Value); }
                }
                foreach (var d in Classes.Values.ToList()) Lay(d);
            }

            static int Close(string s, int open)
            {
                int depth = 0;
                for (int i = open; i < s.Length; i++) { if (s[i] == '{') depth++; else if (s[i] == '}' && --depth == 0) return i; }
                return s.Length - 1;
            }

            static readonly Regex Head = new Regex(@"\b(?:(namespace)\s+(\w+)\s*\{|(enum)\s+(?:class\s+)?(\w+)\s*(?::\s*([\w ]+?))?\s*\{|(class|struct|union)\s+(?:__declspec\(\w+\(\d+\)\)\s+)?(\w+)(?:\s+final)?\s*(?::\s*(?:public\s+|private\s+|protected\s+|virtual\s+)*([\w:]+)(?:<[^{]*>)?[^{;]*)?\{)", RegexOptions.Compiled);

            void Scan(string text, string scope, string file)
            {
                int pos = 0;
                while (true)
                {
                    var m = Head.Match(text, pos); if (!m.Success) return;
                    int open = m.Index + m.Length - 1, close = Close(text, open);
                    var body = text.Substring(open + 1, Math.Max(0, close - open - 1));
                    if (m.Groups[1].Success) Scan(body, scope + m.Groups[2].Value + "::", file);
                    else if (m.Groups[3].Success) Enums[m.Groups[4].Value] = m.Groups[5].Success && Builtin.ContainsKey(m.Groups[5].Value.Trim()) ? Builtin[m.Groups[5].Value.Trim()] : 4;
                    else if (!Regex.IsMatch(text.Substring(Math.Max(0, m.Index - 12), Math.Min(12, m.Index)), @"template|<"))
                    {
                        var name = scope + m.Groups[7].Value;
                        if (!Classes.ContainsKey(name))
                            Classes[name] = new Decl { Sdk = Name, Name = name, Base = m.Groups[8].Success ? m.Groups[8].Value : "", Body = body, File = file, Union = m.Groups[6].Value == "union" };
                        Scan(body, name + "::", file);
                    }
                    pos = close + 1;
                }
            }

            Decl Find(string type, string scope)
            {
                Decl d;
                for (var s = scope; ; )
                {
                    if (Classes.TryGetValue(s + type, out d)) return d;
                    if (s.Length == 0) break;
                    var i = s.LastIndexOf("::", s.Length - 3, StringComparison.Ordinal); s = i < 0 ? "" : s.Substring(0, i + 2);
                }
                var tail = "::" + type.Split(new[] { "::" }, StringSplitOptions.None).Last();
                var hits = Classes.Keys.Where(k => k.EndsWith(tail, StringComparison.Ordinal) || "::" + k == tail).ToList();
                return hits.Count == 1 ? Classes[hits[0]] : null;
            }

            static readonly Regex Member = new Regex(@"^(?<name>\w+)\s*(?<arr>(?:\[[^\]]*\]\s*)*)(?::\s*(?<bits>\d+))?\s*(?:=.*)?$", RegexOptions.Compiled);

            void Lay(Decl d)
            {
                if (d.Laid || d.Laying) return;
                d.Laying = true;
                long off = 0, max = 0; bool known = true;
                Decl b = d.Base.Length > 0 ? Find(d.Base, d.Name + "::") : null;
                d.Virtual = Regex.IsMatch(d.Body, @"\bvirtual\b") || (b != null && b.Virtual);
                if (b != null) { Lay(b); off = b.Size >= 0 ? b.Size : b.ValidSize; if (off < 0) { known = false; off = 0; } d.Align = b.Align; if (d.Virtual && !b.Virtual) off += 4; }
                else if (d.Base.Length > 0) known = false;
                else if (d.Virtual) { off = 4; d.Align = 4; }
                long unit = -1; int unitSize = 0, used = 0;
                foreach (var statement in Statements(d.Body))
                {
                    var s = statement.Decl;
                    s = Regex.Replace(s, @"\b(public|private|protected)\s*:", " ").Trim();
                    if (statement.Body == null) s = Regex.Replace(s, @"\b(mutable|volatile|const|class|struct(?!\s*\x01)|unsigned(?=\s+(__int64|char|short|long|int)\b)\s*)\b", m => m.Value.StartsWith("unsigned") ? "unsigned " : "").Trim();
                    if (s.Length == 0 || Regex.IsMatch(s, @"^(static|using|typedef|friend|template|enum|VALIDATE_)")) continue;
                    long inner = -1; string type; List<string> names;
                    if (statement.Body != null)
                    {
                        // struct/union anonimo o con nombre declarado dentro de la clase
                        var tail = statement.Tail.Trim();
                        var temp = new Decl { Sdk = Name, Name = d.Name + "::<anon>", Base = "", Body = statement.Body, Union = s.StartsWith("union") };
                        Lay(temp); inner = temp.Size;
                        if (tail.Length == 0)
                        {
                            if (Regex.IsMatch(s, @"^(struct|union)\s+\w+")) continue; // solo definicion de tipo
                            foreach (var f in temp.Fields) d.Fields.Add(new Field { Name = f.Name, Type = f.Type, Off = off + f.Off, Size = f.Size, Composite = f.Composite, Bit = f.Bit, Float = f.Float, Pointer = f.Pointer, Array = f.Array });
                            if (inner < 0) known = false; else if (d.Union) max = Math.Max(max, inner); else off += inner;
                            unit = -1; continue;
                        }
                        type = "struct"; names = new List<string> { tail };
                    }
                    else
                    {
                        if (s.Contains("(")) continue;
                        var m = Regex.Match(s, @"^(?<type>(?:unsigned\s+|signed\s+)?[\w:]+(?:\s*<.*>)?)(?<ptr>(?:\s*[\*&])*)\s*(?<rest>\w.*)$", RegexOptions.Singleline);
                        if (!m.Success) continue;
                        type = m.Groups["type"].Value.Trim() + m.Groups["ptr"].Value.Replace(" ", "");
                        names = m.Groups["rest"].Value.Split(',').Select(x => x.Trim()).ToList();
                    }
                    foreach (var decl in names)
                    {
                        var text = decl.TrimStart('*', '&', ' ');
                        var t = type + (decl.StartsWith("*") ? "*" : "");
                        var m = Member.Match(text); if (!m.Success) continue;
                        bool pointer = t.EndsWith("*") || t.EndsWith("&");
                        int size = -1, align = 4; bool composite = false, array = false;
                        var key = t.StartsWith("std::") ? t : t.TrimStart(':');
                        int n;
                        if (pointer) size = 4;
                        else if (inner >= 0) { size = (int)inner; composite = true; }
                        else if (Builtin.TryGetValue(key, out n)) { size = n; align = n == 16 ? 4 : n; }
                        else if (Enums.TryGetValue(key.Split(':').Last(), out n)) { size = n; align = n; }
                        else
                        {
                            var c = Find(key, d.Name + "::");
                            if (c != null) { Lay(c); size = (int)(c.ValidSize >= 0 ? c.ValidSize : c.Size); align = Math.Min(4, c.Align); composite = true; }
                        }
                        foreach (Match a in Regex.Matches(m.Groups["arr"].Value, @"\[([^\]]*)\]"))
                        {
                            long count = Num(a.Groups[1].Value.Trim()); composite = true; array = true;
                            size = count < 0 || size < 0 ? -1 : (int)(size * count);
                        }
                        long fieldOff;
                        int bits = m.Groups["bits"].Success ? int.Parse(m.Groups["bits"].Value) : 0;
                        string name = m.Groups["name"].Value;
                        long forced; bool has = d.Offsets.TryGetValue(name, out forced);
                        if (bits > 0 && size > 0)
                        {
                            if (unit < 0 || unitSize != size || used + bits > size * 8)
                            {
                                off = Up(off, size); unit = off; unitSize = size; used = 0;
                                if (d.Union) { unit = 0; max = Math.Max(max, size); } else off += size;
                            }
                            fieldOff = unit; used += bits;
                        }
                        else
                        {
                            unit = -1;
                            if (size < 0) { if (has) { off = forced; known = true; d.Fields.Add(new Field { Name = name, Type = t, Off = off, Size = 0, Composite = true }); } known = false; continue; }
                            if (d.Union) { fieldOff = 0; max = Math.Max(max, size); }
                            else
                            {
                                off = Up(off, align);
                                if (has) { off = forced; known = true; }
                                fieldOff = off; off += size;
                            }
                        }
                        d.Align = Math.Max(d.Align, Math.Min(4, Math.Max(1, align)));
                        if (known || has)
                            d.Fields.Add(new Field { Name = name, Type = t + (bits > 0 ? ":" + bits : ""), Off = fieldOff, Size = size, Composite = composite, Array = array, Bit = bits > 0, Pointer = pointer && !composite, Float = t == "float" && !composite });
                    }
                }
                if (d.Union) off = max;
                d.Size = known ? Up(off, d.Align) : -1;
                if (d.ValidSize == 1 && d.Fields.Count == 0) d.ValidSize = -1; // clase sin datos (solo estaticos): no declara tamano
                if (d.ValidSize >= 0 && d.Size >= 0 && d.Size != d.ValidSize)
                    d.Note = "el calculo de la declaracion (0x" + d.Size.ToString("X") + ") no cuadra con su VALIDATE_SIZE (0x" + d.ValidSize.ToString("X") + ")";
                if (d.ValidSize >= 0) d.Size = d.ValidSize;
                d.Laid = true; d.Laying = false;
            }

            static long Up(long v, int a) { return a <= 1 ? v : (v + a - 1) / a * a; }

            sealed class Statement { public string Decl, Body, Tail; }

            // Sentencias de nivel 0 de una clase; los cuerpos de funciones se descartan.
            static IEnumerable<Statement> Statements(string body)
            {
                var sb = new StringBuilder(); int parens = 0;
                for (int i = 0; i < body.Length; i++)
                {
                    char c = body[i];
                    if (c == '(') parens++; else if (c == ')') parens--;
                    if (c == ';' && parens == 0) { yield return new Statement { Decl = sb.ToString() }; sb.Clear(); }
                    else if (c == '{')
                    {
                        int close = Close(body, i);
                        var head = Regex.Replace(sb.ToString(), @"\b(public|private|protected)\s*:", " ").Trim();
                        if (Regex.IsMatch(head, @"^(struct|union)\b[^()]*$") && !head.Contains("="))
                        {
                            int end = body.IndexOf(';', close); if (end < 0) end = body.Length;
                            yield return new Statement { Decl = head, Body = body.Substring(i + 1, close - i - 1), Tail = body.Substring(close + 1, Math.Max(0, end - close - 1)) };
                            i = end; sb.Clear();
                        }
                        else if (Regex.IsMatch(head, @"^(class|enum|template)\b")) { int end = body.IndexOf(';', close); i = end < 0 ? close : end; sb.Clear(); }
                        else { i = close; if (head.Contains("(")) sb.Clear(); } // funcion o inicializador
                        parens = 0;
                    }
                    else sb.Append(c);
                }
            }
        }

        static long Num(string s)
        {
            long v;
            if (s.StartsWith("0x", StringComparison.OrdinalIgnoreCase)) return long.TryParse(s.Substring(2), NumberStyles.HexNumber, null, out v) ? v : -1;
            return long.TryParse(s, out v) ? v : -1;
        }

        // ================= 2. EXE =================
        [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string path);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern int cs_open(int arch, int mode, out IntPtr handle);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr cs_disasm(IntPtr handle, IntPtr code, IntPtr size, ulong address, IntPtr count, out IntPtr insn);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern void cs_free(IntPtr insn, IntPtr count);

        sealed class Ins { public long Va; public int Size; public string M; public string[] Ops; }
        static byte[] image; static long textStart, textEnd; static int textRaw;
        static readonly List<long[]> sections = new List<long[]>();
        static IntPtr cs, buffer;
        static readonly Dictionary<long, Ins> cache = new Dictionary<long, Ins>();
        static long[] starts;

        static void LoadImage(string exe)
        {
            image = File.ReadAllBytes(exe);
            string sha; using (var h = SHA256.Create()) sha = BitConverter.ToString(h.ComputeHash(image)).Replace("-", "").ToLowerInvariant();
            if (sha != ExeSha) throw new InvalidOperationException("SHA-256 distinto del binario de referencia: " + sha);
            int pe = BitConverter.ToInt32(image, 0x3C), count = BitConverter.ToUInt16(image, pe + 6), optional = BitConverter.ToUInt16(image, pe + 20);
            long imageBase = BitConverter.ToUInt32(image, pe + 52);
            for (int i = 0; i < count; i++)
            {
                int h = pe + 24 + optional + i * 40;
                long vsize = BitConverter.ToUInt32(image, h + 8), va = imageBase + BitConverter.ToUInt32(image, h + 12), raw = BitConverter.ToUInt32(image, h + 16), ptr = BitConverter.ToUInt32(image, h + 20);
                sections.Add(new[] { va, vsize, ptr, raw });
                if (Encoding.ASCII.GetString(image, h, 8).TrimEnd('\0') == ".text") { textStart = va; textEnd = va + Math.Min(vsize, raw); textRaw = (int)ptr; }
            }
        }

        static int Offset(long va) { foreach (var s in sections) if (va >= s[0] && va < s[0] + s[3]) return (int)(va - s[0] + s[2]); return -1; }

        static Ins Decode(long va)
        {
            Ins ins;
            if (cache.TryGetValue(va, out ins)) return ins;
            if (va >= textStart && va < textEnd)
            {
                int off = Offset(va);
                Marshal.Copy(image, off, buffer, Math.Min(16, image.Length - off));
                IntPtr p;
                if ((long)cs_disasm(cs, buffer, (IntPtr)16, (ulong)va, (IntPtr)1, out p) == 1)
                {
                    string m = Marshal.PtrToStringAnsi(p + 42), o = Marshal.PtrToStringAnsi(p + 74);
                    ins = new Ins { Va = va, Size = (ushort)Marshal.ReadInt16(p, 16), M = m, Ops = o.Length == 0 ? new string[0] : o.Split(new[] { ", " }, StringSplitOptions.None) };
                    cs_free(p, (IntPtr)1);
                }
            }
            cache[va] = ins;
            return ins;
        }

        static readonly string[] Regs = { "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
        static int Reg(string s) { return Array.IndexOf(Regs, s); }
        static int AnyReg(string s)
        {
            int r = Reg(s); if (r >= 0) return r;
            switch (s) { case "al": case "ah": case "ax": return 0; case "cl": case "ch": case "cx": return 1; case "dl": case "dh": case "dx": return 2; case "bl": case "bh": case "bx": return 3; case "si": return 6; case "di": return 7; default: return -1; }
        }
        sealed class Mem { public int Base = -1, Width; public bool Index; public long Disp; }
        static readonly Regex MemRx = new Regex(@"^(?:(byte|word|dword|qword|xword|tbyte|xmmword) ptr )?(?:([a-z]s):)?\[(.*)\]$", RegexOptions.Compiled);
        static Mem ParseMem(string op)
        {
            if (op.IndexOf('[') < 0) return null;
            var m = MemRx.Match(op); if (!m.Success || m.Groups[2].Value == "fs" || m.Groups[2].Value == "gs") return null;
            var w = m.Groups[1].Value;
            var mem = new Mem { Width = w == "byte" ? 1 : w == "word" ? 2 : w == "dword" ? 4 : w == "qword" ? 8 : w == "xmmword" ? 16 : 0 };
            long sign = 1;
            foreach (var part in m.Groups[3].Value.Split(' '))
            {
                if (part == "+") sign = 1; else if (part == "-") sign = -1;
                else if (part.Contains("*")) mem.Index = true;
                else if (Reg(part) >= 0) { if (mem.Base < 0) mem.Base = Reg(part); else mem.Index = true; }
                else { long v = Num(part); if (v >= 0) mem.Disp += sign * v; }
            }
            return mem;
        }
        static long Target(Ins i) { return i.Ops.Length == 1 && i.Ops[0].StartsWith("0x") ? Num(i.Ops[0]) : -1; }

        static long Start(long va) { int i = Array.BinarySearch(starts, va); if (i < 0) i = ~i - 1; return i < 0 ? -1 : starts[i]; }
        static long End(long start) { int i = Array.BinarySearch(starts, start + 1); if (i < 0) i = ~i; return i < starts.Length ? Math.Min(starts[i], start + 0x8000) : Math.Min(textEnd, start + 0x8000); }

        // ---- asignaciones: push tam / call asignador / constructor o vtable ----
        sealed class Obj { public long Size = -1, Alloc, Site, Pool = -1; public List<string> Classes = new List<string>(); }
        sealed class PoolInfo { public string Name; public long Entry, Site; }
        static readonly Dictionary<long, PoolInfo> pools = new Dictionary<long, PoolInfo>();

        static string CString(long va)
        {
            int o = Offset(va); if (o < 0 || (va >= textStart && va < textEnd)) return null;
            int e = o; while (e < image.Length && e - o < 64 && image[e] >= 0x20 && image[e] < 0x7F) e++;
            return e - o >= 3 && e < image.Length && image[e] == 0 ? Encoding.ASCII.GetString(image, o, e - o) : null;
        }

        static void Allocations(long fn, Dictionary<long, string> vtables, Dictionary<long, string> ctors, List<Obj> found)
        {
            var reg = new Obj[8]; var global = new long[8]; for (int r = 0; r < 8; r++) global[r] = -1;
            var pushes = new List<long>(); PoolInfo pending = null; long end = End(fn);
            for (long a = fn; a < end; )
            {
                var i = Decode(a); if (i == null) { a++; continue; }
                a += i.Size;
                if (i.M == "push") { long v = i.Ops.Length == 1 ? Num(i.Ops[0]) : -1; pushes.Add(v); continue; }
                if (i.M == "jmp" && reg[1] != null) { string tail; if (ctors.TryGetValue(Target(i), out tail)) reg[1].Classes.Add(tail); continue; }
                if (i.M == "call")
                {
                    long t = Target(i); string cls; Obj obj = null;
                    if (t >= 0 && ctors.TryGetValue(t, out cls) && reg[1] != null) { reg[1].Classes.Add(cls); obj = reg[1]; }
                    else if (global[1] >= 0 && pools.ContainsKey(global[1]) && t >= 0)
                    {
                        // Pool::New: los push anteriores son argumentos del constructor que sigue
                        var fresh = new Obj { Pool = global[1], Alloc = t, Site = i.Va }; found.Add(fresh);
                        reg[0] = fresh; reg[1] = null; reg[2] = null; global[0] = global[1] = global[2] = -1; continue;
                    }
                    else if (pushes.Count > 0 && pushes[pushes.Count - 1] >= 4 && pushes[pushes.Count - 1] < 0x100000 && t >= 0)
                        obj = new Obj { Size = pushes[pushes.Count - 1], Alloc = t, Site = i.Va };
                    
                    // construccion de un pool: push ranura, push "nombre", push cantidad
                    for (int k = pushes.Count - 1; k > 0 && k >= pushes.Count - 3; k--)
                    {
                        var name = pushes[k] > 0x400000 ? CString(pushes[k]) : null;
                        if (name != null && pushes[k - 1] >= 4 && pushes[k - 1] < 0x100000) { pending = new PoolInfo { Name = name, Entry = pushes[k - 1], Site = i.Va }; break; }
                    }
                    if (obj != null && !found.Contains(obj)) found.Add(obj);
                    reg[0] = obj; reg[1] = null; reg[2] = null; global[0] = global[1] = global[2] = -1; pushes.Clear();
                    continue;
                }
                if (i.M == "ret" || i.M == "int3") { Array.Clear(reg, 0, 8); pushes.Clear(); continue; }
                if (i.Ops.Length != 2) { if (i.M == "pop" && i.Ops.Length == 1 && Reg(i.Ops[0]) >= 0) reg[Reg(i.Ops[0])] = null; continue; }
                var mem = ParseMem(i.Ops[0]); int d = AnyReg(i.Ops[0]);
                if (i.M == "mov" && mem != null)
                {
                    long imm = Num(i.Ops[1]); string cls; int s = Reg(i.Ops[1]);
                    if (mem.Base >= 0 && mem.Disp == 0 && !mem.Index && imm >= 0 && vtables.TryGetValue(imm, out cls) && reg[mem.Base] != null) reg[mem.Base].Classes.Add(cls);
                    else if (mem.Base < 0 && !mem.Index && s == 0 && pending != null) { pools[mem.Disp] = pending; pending = null; }
                }
                else if (d >= 0 && i.M != "cmp" && i.M != "test")
                {
                    var src = i.M == "mov" ? ParseMem(i.Ops[1]) : null;
                    var value = i.M == "mov" && Reg(i.Ops[1]) >= 0 ? reg[Reg(i.Ops[1])] : null;
                    reg[d] = value; global[d] = src != null && src.Base < 0 && !src.Index ? src.Disp : -1;
                }
            }
        }

        // Pools con constructor en linea: mov [reg+0xC], ranura ... mov [reg+8], cantidad; y "call ctor; mov [global], eax".
        static void InlinePools()
        {
            var found = new Dictionary<long, long>();
            for (long a = textStart; a < textEnd - 0x80; a++)
            {
                int o = (int)(a - textStart) + textRaw;
                if (image[o] != 0xC7 || (image[o + 1] != 0x46 && image[o + 1] != 0x47) || image[o + 2] != 0x0C) continue;
                long entry = BitConverter.ToUInt32(image, o + 3);
                if (entry < 4 || entry >= 0x10000) continue;
                for (int k = o + 7; k < o + 0x60; k++)
                    if (image[k] == 0xC7 && image[k + 1] == image[o + 1] && image[k + 2] == 0x08 && BitConverter.ToUInt32(image, k + 3) - 1 < 0x100000) { found[Start(a)] = entry; break; }
            }
            for (long a = textStart; a < textEnd - 32; a++)
            {
                int o = (int)(a - textStart) + textRaw; long entry;
                if (image[o] != 0xE8 || !found.TryGetValue(a + 5 + BitConverter.ToInt32(image, o + 1), out entry)) continue;
                for (int k = o + 5; k < o + 16; k++)
                    if (image[k] == 0xA3) { pools[BitConverter.ToUInt32(image, k + 1)] = new PoolInfo { Name = "(en linea)", Entry = entry, Site = a }; break; }
            }
        }

        // ---- accesos a [this+off] ----
        sealed class Access { public int Width; public bool Float; public long Va; }
        sealed class Flow { public int Regs; public HashSet<long> Slots = new HashSet<long>(); }

        static void Method(long entry, Dictionary<long, List<Access>> acc, HashSet<long> callees)
        {
            var states = new Dictionary<long, Flow> { { entry, new Flow { Regs = 1 << 1 } } };
            var work = new Stack<long>(); work.Push(entry); int budget = 12000; long end = entry + 0x6000;
            var seen = new HashSet<long>();
            while (work.Count > 0 && budget > 0)
            {
                long a = work.Pop(); var st = new Flow { Regs = states[a].Regs, Slots = new HashSet<long>(states[a].Slots) };
                while (budget-- > 0)
                {
                    var i = Decode(a); if (i == null || a >= end || a < entry - 0x1000) break;
                    if (st.Regs == 0 && st.Slots.Count == 0) break;
                    var next = a + i.Size;
                    if (i.M == "ret" || i.M == "int3") break;
                    if (i.M == "call")
                    {
                        long t = Target(i);
                        if ((st.Regs & 2) != 0 && t >= 0 && callees != null) callees.Add(t);
                        st.Regs &= ~7;
                    }
                    else if (i.M[0] == 'j')
                    {
                        long t = Target(i);
                        if (t >= 0 && !(i.M == "jmp" && Array.BinarySearch(starts, t) >= 0)) Merge(states, work, t, st);
                        else if (t >= 0 && (st.Regs & 2) != 0 && callees != null) callees.Add(t);
                        if (i.M == "jmp") break;
                    }
                    else
                    {
                        bool fl = (i.M[0] == 'f' && !i.M.StartsWith("fi")) || i.M.EndsWith("ss") || i.M.EndsWith("sd") || i.M.EndsWith("ps") || i.M.EndsWith("ups");
                        bool lea = i.M == "lea";
                        foreach (var op in i.Ops)
                        {
                            var m = ParseMem(op); if (m == null || m.Base < 0 || (st.Regs >> m.Base & 1) == 0 || m.Disp <= 0 || m.Disp >= 0x8000) continue;
                            if (!seen.Add(i.Va)) continue;
                            List<Access> list; if (!acc.TryGetValue(m.Disp, out list)) acc[m.Disp] = list = new List<Access>();
                            list.Add(new Access { Width = lea || m.Index ? 0 : m.Width, Float = fl && !lea, Va = i.Va });
                        }
                        if (i.Ops.Length >= 1 && i.M != "cmp" && i.M != "test" && i.M != "push")
                        {
                            var dm = ParseMem(i.Ops[0]); int d = AnyReg(i.Ops[0]);
                            if (dm != null && dm.Base == 5 && !dm.Index)
                            {
                                if (i.M == "mov" && i.Ops.Length == 2 && Reg(i.Ops[1]) >= 0 && (st.Regs >> Reg(i.Ops[1]) & 1) != 0) st.Slots.Add(dm.Disp); else st.Slots.Remove(dm.Disp);
                            }
                            else if (d >= 0 && i.M[0] != 'f')
                            {
                                bool isThis = false;
                                if (i.M == "mov" && i.Ops.Length == 2)
                                {
                                    var sm = ParseMem(i.Ops[1]); int s = Reg(i.Ops[1]);
                                    isThis = s >= 0 ? (st.Regs >> s & 1) != 0 : sm != null && sm.Base == 5 && !sm.Index && st.Slots.Contains(sm.Disp);
                                }
                                if (i.M == "xchg" && i.Ops[0] == i.Ops[1]) isThis = (st.Regs >> d & 1) != 0;
                                if (isThis) st.Regs |= 1 << d; else st.Regs &= ~(1 << d);
                                if (i.M == "xchg") { int s = AnyReg(i.Ops[1]); if (s >= 0 && s != d) st.Regs &= ~(1 << s); }
                            }
                        }
                        if (i.M == "cdq" || i.M == "mul" || i.M == "div" || i.M == "idiv") st.Regs &= ~5;
                    }
                    a = next;
                    if (states.ContainsKey(a)) { Merge(states, work, a, st); break; }
                }
            }
        }
        static void Merge(Dictionary<long, Flow> states, Stack<long> work, long target, Flow st)
        {
            Flow old;
            if (!states.TryGetValue(target, out old)) { states[target] = new Flow { Regs = st.Regs, Slots = new HashSet<long>(st.Slots) }; work.Push(target); return; }
            int r = old.Regs & st.Regs; int n = old.Slots.Count; old.Slots.IntersectWith(st.Slots);
            if (r != old.Regs || n != old.Slots.Count) { old.Regs = r; work.Push(target); }
        }

        // ================= 3. Contraste =================
        sealed class Rtti { public string Name; public string[] Bases; public long Vtable = -1; }
        sealed class Row { public string Class, Kind, Member = "", Offset = "", Size = "", Type = "", Sdk = "", Exe = "", Status, Evidence = ""; }

        static string Hex(long v) { return v < 0 ? "" : "0x" + v.ToString("X"); }
        static string Va(long v) { return "0x" + v.ToString("X8"); }
        static string Norm(string name) { return Regex.Replace(name, @"^(m_)?(p(?=[A-Z])|n(?=[A-Z])|f(?=[A-Z])|b(?=[A-Z])|v(?=[A-Z]))?", "").ToLowerInvariant(); }
        static bool Placeholder(string n) { return Regex.IsMatch(n, @"^(_?pad\w*|field_?[0-9A-Fa-f]+|_f[0-9a-f]*|weaponspad\d*|m_b\w*Flags\d?_\d+|unk_?\d*|__\w+)$", RegexOptions.IgnoreCase); }

        public static int Run(string root, string exe, string capstone, string outDir)
        {
            LoadImage(exe);
            if (LoadLibrary(capstone) == IntPtr.Zero) throw new InvalidOperationException("No se pudo cargar " + capstone);
            if (cs_open(3, 4, out cs) != 0) throw new InvalidOperationException("cs_open fallo");
            buffer = Marshal.AllocHGlobal(16);
            var map = Path.Combine(root, "docs", "MemoryMap");

            // ---- SDKs ----
            var contrib = Path.Combine(root, "contrib");
            var plugin = Directory.GetDirectories(contrib, "Plugin SDK*").First();
            var sdks = new List<Sdk>();
            foreach (var pair in new[] {
                new[] { "IV-SDK", Path.Combine(contrib, "IV SDK", "IV-SDK-main", "include") },
                new[] { "IV-SDK.NET", Path.Combine(contrib, "IV SDK.Net", "IV-SDK-DotNet-main", "IVSDKDotNet", "IVSDK") },
                new[] { "plugin-sdk", Path.Combine(plugin, "plugin-sdk-master", "plugin_IV") } })
            { var s = new Sdk { Name = pair[0] }; s.Load(pair[1]); sdks.Add(s); }

            // ---- RTTI ----
            var rtti = new Dictionary<string, Rtti>();
            foreach (var r in Csv.Read(Path.Combine(map, "classes.csv")))
                rtti[r.Get("name")] = new Rtti { Name = r.Get("name"), Bases = r.Get("bases").Split(new[] { ';' }, StringSplitOptions.RemoveEmptyEntries) };
            var vtables = new Dictionary<long, string>();
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv")))
            {
                if (r.Get("object_offset") != "0") continue;
                long va = Csv.Hex(r.Get("va")); vtables[va] = r.Get("owner");
                Rtti c; if (rtti.TryGetValue(r.Get("owner"), out c) && c.Vtable < 0) c.Vtable = va;
            }
            Func<string, string, bool> isA = (derived, ancestor) => derived == ancestor || (rtti.ContainsKey(derived) && rtti[derived].Bases.Contains(ancestor));
            var shortNames = rtti.Keys.Where(k => k.IndexOf('<') < 0).GroupBy(k => k.Split(new[] { "::" }, StringSplitOptions.None).Last()).Where(g => g.Count() == 1).ToDictionary(g => g.Key, g => g.First());
            Func<string, string> canon = n => { string v; if (rtti.ContainsKey(n)) return n; return shortNames.TryGetValue(n.Split(new[] { "::" }, StringSplitOptions.None).Last(), out v) ? v : n; };

            // ---- limites de funciones ----
            var set = new SortedSet<long>();
            foreach (var file in new[] { "function_entries.csv", "discovered_functions.csv" })
                foreach (var r in Csv.Read(Path.Combine(map, file))) { long v = Csv.Hex(r.Get("va")); if (v > 0) set.Add(v); }
            var slots = Csv.Read(Path.Combine(map, "virtual_slots.csv"));
            foreach (var r in slots) set.Add(Csv.Hex(r.Get("function_va")));
            // destinos de CALL rel32 tras relleno CC / alineados: tambien son inicios
            for (long a = textStart; a < textEnd - 5; a++)
            {
                int o = (int)(a - textStart) + textRaw;
                if (image[o] != 0xE8) continue;
                long t = a + 5 + BitConverter.ToInt32(image, o + 1);
                if (t > textStart && t < textEnd && (t & 15) == 0) set.Add(t);
            }
            starts = set.ToArray();

            // ---- constructores: escrituras mov [reg], vtable ----
            var writers = new Dictionary<long, List<string>>();
            for (long a = textStart; a < textEnd - 6; a++)
            {
                int o = (int)(a - textStart) + textRaw;
                if (image[o] != 0xC7 || image[o + 1] > 7 || image[o + 1] == 4 || image[o + 1] == 5) continue;
                string cls; if (!vtables.TryGetValue(BitConverter.ToUInt32(image, o + 2), out cls)) continue;
                long f = Start(a); List<string> l; if (!writers.TryGetValue(f, out l)) writers[f] = l = new List<string>(); l.Add(cls);
            }
            var ctors = new Dictionary<long, string>();
            foreach (var w in writers)
            {
                var best = w.Value.Where(c => w.Value.All(x => isA(c, x))).FirstOrDefault();
                if (best != null) ctors[w.Key] = best;
            }
            var callers = new HashSet<long>(writers.Keys);
            for (long a = textStart; a < textEnd - 5; a++)
            {
                int o = (int)(a - textStart) + textRaw;
                if ((image[o] == 0xE8 || image[o] == 0xE9) && ctors.ContainsKey(a + 5 + BitConverter.ToInt32(image, o + 1))) callers.Add(Start(a));
                // constructores de pools: push de una cadena
                if (image[o] == 0x68)
                {
                    var name = CString(BitConverter.ToUInt32(image, o + 1));
                    if (name != null && name.Length < 40 && (image[o - 2] == 0x6A || image[o - 5] == 0x68)) callers.Add(Start(a));
                }
            }
            InlinePools();
            var objects = new List<Obj>();
            foreach (var f in callers.OrderBy(x => x)) if (f > 0) Allocations(f, vtables, ctors, new List<Obj>()); // 1a pasada: pools
            foreach (var f in callers.OrderBy(x => x)) if (f > 0) Allocations(f, vtables, ctors, objects);
            var allocators = new HashSet<long>(objects.Where(x => x.Size > 0 && x.Classes.Count > 0).GroupBy(x => x.Alloc).Where(g => g.Select(x => x.Size).Distinct().Count() >= 3).Select(g => g.Key));
            var sizes = new Dictionary<string, SortedDictionary<long, List<long>>>();
            var pooled = new Dictionary<string, PoolInfo>();
            foreach (var x in objects)
            {
                var final = x.Classes.Where(c => x.Classes.All(y => isA(c, y))).FirstOrDefault();
                if (final == null) continue;
                if (x.Size > 0 && allocators.Contains(x.Alloc))
                {
                    SortedDictionary<long, List<long>> d; if (!sizes.TryGetValue(final, out d)) sizes[final] = d = new SortedDictionary<long, List<long>>();
                    List<long> l; if (!d.TryGetValue(x.Size, out l)) d[x.Size] = l = new List<long>(); l.Add(x.Site);
                }
                PoolInfo p;
                if (x.Pool > 0 && pools.TryGetValue(x.Pool, out p)) { PoolInfo old; if (!pooled.TryGetValue(final, out old) || p.Entry < old.Entry) pooled[final] = p; }
            }

            // ---- accesos por clase ----
            var holders = new Dictionary<long, HashSet<string>>();
            foreach (var r in slots)
            {
                long f = Csv.Hex(r.Get("function_va")); HashSet<string> h;
                if (!holders.TryGetValue(f, out h)) holders[f] = h = new HashSet<string>(); h.Add(r.Get("owner"));
            }
            var sdkClasses = new HashSet<string>(sdks.SelectMany(s => s.Classes.Keys).Select(canon));
            Func<string, bool> relevant = c => sdkClasses.Contains(c) || (rtti.ContainsKey(c) && rtti[c].Bases.Any(sdkClasses.Contains));
            var methods = new Dictionary<long, string>();
            foreach (var h in holders)
            {
                var owner = h.Value.FirstOrDefault(c => h.Value.All(x => isA(x, c)));
                if (owner != null && relevant(owner)) methods[h.Key] = owner;
            }
            foreach (var w in ctors) if (relevant(w.Value) && !methods.ContainsKey(w.Key)) methods[w.Key] = w.Value;
            foreach (var r in Csv.Read(Path.Combine(map, "sdk_addresses.csv")))
            {
                var owner = canon(r.Get("owner")); long va = Csv.Hex(r.Get("va"));
                // solo miembros declarados con this (__thiscall)
                if (r.Get("kind") != "function_reference" || !sdkClasses.Contains(owner) || methods.ContainsKey(va)) continue;
                long line = Num(r.Get("line")); var path = Path.Combine(root, r.Get("file").Replace('/', '\\'));
                if (File.Exists(path) && line > 0 && File.ReadLines(path).Skip((int)line - 1).Take(1).Any(x => x.Contains("__thiscall*)(" + owner))) methods[va] = owner;
            }
            foreach (var r in Csv.Read(Path.Combine(map, "inventory_cped.csv")))
                if (r.Get("status") == "confirmado") { long va = Csv.Hex(r.Get("va")); if (!methods.ContainsKey(va)) methods[va] = r.Get("class"); }

            var accesses = new Dictionary<string, Dictionary<long, List<Access>>>();
            var done = new HashSet<string>();
            var queue = new Queue<Tuple<long, string, int>>(methods.OrderBy(x => x.Key).Select(x => Tuple.Create(x.Key, x.Value, 0)));
            while (queue.Count > 0)
            {
                var q = queue.Dequeue();
                if (!done.Add(q.Item1 + "|" + q.Item2)) continue;
                Dictionary<long, List<Access>> acc; if (!accesses.TryGetValue(q.Item2, out acc)) accesses[q.Item2] = acc = new Dictionary<long, List<Access>>();
                var callees = q.Item3 == 0 ? new HashSet<long>() : null;
                Method(q.Item1, acc, callees);
                // un destino virtual de otra jerarquia no hereda la clase
                if (callees != null) foreach (var t in callees) if (!holders.ContainsKey(t) && !methods.ContainsKey(t)) queue.Enqueue(Tuple.Create(t, q.Item2, 1));
            }
            var merged = new Dictionary<string, Dictionary<long, List<Access>>>();
            Func<string, Dictionary<long, List<Access>>> accessOf = c =>
            {
                Dictionary<long, List<Access>> r;
                if (merged.TryGetValue(c, out r)) return r;
                merged[c] = r = new Dictionary<long, List<Access>>();
                foreach (var kv in accesses.Where(k => isA(k.Key, c)).OrderBy(k => k.Key == c ? 0 : 1).ThenBy(k => k.Key, StringComparer.Ordinal))
                    foreach (var o in kv.Value) { List<Access> l; if (!r.TryGetValue(o.Key, out l)) r[o.Key] = l = new List<Access>(); l.AddRange(o.Value); }
                return r;
            };

            // ---- tamanos ----
            var rows = new List<Row>();
            var decls = new SortedDictionary<string, List<Decl>>(StringComparer.Ordinal);
            foreach (var s in sdks) foreach (var d in s.Classes.Values)
            {
                if (d.Fields.Count == 0 && d.ValidSize < 0) continue;
                var n = canon(d.Name); List<Decl> l; if (!decls.TryGetValue(n, out l)) decls[n] = l = new List<Decl>(); l.Add(d);
            }
            var exactSize = new Dictionary<string, long>();
            foreach (var s in sizes) if (s.Value.Count == 1) exactSize[s.Key] = s.Value.Keys.First();
            foreach (var name in decls.Keys.Union(sizes.Keys).Union(pooled.Keys).OrderBy(x => x, StringComparer.Ordinal))
            {
                List<Decl> l; if (!decls.TryGetValue(name, out l)) l = new List<Decl>();
                var claims = l.Where(d => d.ValidSize >= 0).GroupBy(d => d.ValidSize).ToList();
                SortedDictionary<long, List<long>> ex; sizes.TryGetValue(name, out ex);
                PoolInfo pool; pooled.TryGetValue(name, out pool);
                var bounds = sizes.Where(s => s.Key != name && isA(s.Key, name)).SelectMany(s => s.Value.Select(v => Tuple.Create(v.Key, v.Value[0], s.Key)))
                    .Concat(pooled.Where(s => s.Key != name && isA(s.Key, name)).Select(s => Tuple.Create(s.Value.Entry, s.Value.Site, s.Key))).OrderBy(t => t.Item1).ThenBy(t => t.Item3, StringComparer.Ordinal).FirstOrDefault();
                string exeValue = "", evidence = "";
                if (ex != null) { exeValue = string.Join("|", ex.Keys.Select(Hex)); evidence = string.Join(" ", ex.Select(v => "alloc " + Hex(v.Key) + " en " + string.Join("/", v.Value.Distinct().Take(3).Select(Va)))); }
                else if (pool != null) { exeValue = "<=" + Hex(pool.Entry); evidence = "ranura del pool \"" + pool.Name + "\" creado en " + Va(pool.Site); }
                else if (bounds != null) { exeValue = "<=" + Hex(bounds.Item1); evidence = "no mayor que su derivada " + bounds.Item3 + ", segun " + Va(bounds.Item2); }
                Func<long, string> judge = size =>
                {
                    if (ex != null) return ex.ContainsKey(size) ? (ex.Count == 1 ? Confirmed : Consistent) : Contra;
                    if (pool != null) return size <= pool.Entry ? Consistent : Contra;
                    if (bounds != null) return size <= bounds.Item1 ? Consistent : Contra;
                    return SdkOnly;
                };
                if (claims.Count == 0) { if (ex != null || pool != null) rows.Add(new Row { Class = name, Kind = "size", Size = ex != null ? exeValue : "", Exe = exeValue, Status = ex != null && ex.Count == 1 ? Confirmed : Consistent, Evidence = evidence }); }
                else foreach (var c in claims)
                {
                    var st = judge(c.Key);
                    rows.Add(new Row { Class = name, Kind = "size", Size = Hex(c.Key), Sdk = string.Join(";", c.Select(d => d.Sdk).Distinct()), Exe = exeValue, Status = st, Evidence = evidence });
                    if (st == Confirmed) exactSize[name] = c.Key;
                }
            }

            // ---- bases ----
            foreach (var c in rtti.Values.OrderBy(x => x.Name, StringComparer.Ordinal))
            {
                List<Decl> l; if (!decls.TryGetValue(c.Name, out l)) l = new List<Decl>();
                var claimed = l.Where(d => d.Base.Length > 0).GroupBy(d => canon(d.Base.Replace("rage::", ""))).ToList();
                var actual = c.Bases.Length > 0 ? c.Bases[0] : "";
                var ev = c.Vtable > 0 ? "RTTI, vtable " + Va(c.Vtable) : "RTTI";
                foreach (var g in claimed)
                    rows.Add(new Row { Class = c.Name, Kind = "base", Member = g.Key, Sdk = string.Join(";", g.Select(d => d.Sdk).Distinct()), Exe = string.Join(";", c.Bases), Status = g.Key == actual ? Confirmed : c.Bases.Contains(g.Key) ? Consistent : Contra, Evidence = ev });
                if (claimed.Count == 0 && actual.Length > 0) rows.Add(new Row { Class = c.Name, Kind = "base", Member = actual, Exe = string.Join(";", c.Bases), Status = Confirmed, Evidence = ev });
            }

            // ---- campos ----
            foreach (var d in decls)
            {
                var name = d.Key; var acc = accessOf(name); long exact; if (!exactSize.TryGetValue(name, out exact)) exact = -1;
                long bound = exact;
                if (bound < 0) { var p = rows.FirstOrDefault(r => r.Kind == "size" && r.Class == name && r.Exe.StartsWith("<=")); if (p != null) bound = Num(p.Exe.Substring(2)); }
                var fields = d.Value.SelectMany(x => x.Fields.Where(f => !Placeholder(f.Name)).Select(f => new { x.Sdk, F = f }))
                    .GroupBy(x => x.F.Off + "|" + Norm(x.F.Name)).Select(g => g.ToList()).OrderBy(g => g[0].F.Off).ThenBy(g => g[0].F.Name, StringComparer.Ordinal).ToList();
                var list = new List<Row>();
                foreach (var g in fields)
                {
                    var f = g[0].F; var row = new Row { Class = name, Kind = "field", Member = f.Name, Offset = Hex(f.Off), Size = f.Size > 0 ? Hex(f.Size) : "", Type = f.Type + (f.Array ? "[]" : ""), Sdk = string.Join(";", g.Select(x => x.Sdk).Distinct()) };
                    var inside = acc.Where(o => o.Key >= f.Off && o.Key < f.Off + Math.Max(1, f.Size)).OrderBy(o => o.Key).ToList();
                    List<Access> at; acc.TryGetValue(f.Off, out at);
                    var good = f.Bit ? inside.SelectMany(o => o.Value).Where(x => x.Width > 0).ToList()
                        : at == null ? new List<Access>() : at.Where(x => f.Composite ? true : x.Width == f.Size && (!f.Float || x.Float)).ToList();
                    bool integer = !f.Composite && !f.Bit && !f.Float;
                    if (bound >= 0 && f.Off + Math.Max(1, f.Size) > bound) { row.Status = Contra; row.Evidence = "queda fuera del tamano del EXE (" + Hex(bound) + ")"; }
                    else if (integer && at != null && at.All(x => x.Float)) { row.Status = Contra; row.Evidence = "entero o puntero segun el SDK, solo acceso float en " + Va(at[0].Va); }
                    else if (good.Count > 0) { row.Status = Confirmed; row.Evidence = (good.Any(x => x.Float) ? "float " : "") + "acceso " + (good[0].Width > 0 ? good[0].Width + " B" : "por direccion") + " en " + string.Join("/", good.Select(x => Va(x.Va)).Distinct().Take(3)) + " (" + good.Count + ")"; }
                    else if (inside.Count > 0) { row.Status = Consistent; var x = inside[0]; row.Evidence = "acceso de otro ancho o interior: +" + Hex(x.Key) + " " + x.Value[0].Width + " B en " + Va(x.Value[0].Va); }
                    else if (exact >= 0) { row.Status = Consistent; row.Evidence = "cabe en el tamano confirmado; sin acceso observado"; }
                    else row.Status = SdkOnly;
                    list.Add(row);
                }
                // mismo nombre en offsets distintos segun el SDK
                foreach (var g in list.GroupBy(r => Norm(r.Member)).Where(g => g.Select(r => r.Offset).Distinct().Count() > 1))
                {
                    var all = string.Join(" / ", g.Select(r => r.Offset + " (" + r.Sdk + ", " + r.Status + ")"));
                    bool anyGood = g.Any(r => r.Status == Confirmed), bothGood = g.Count(r => r.Status == Confirmed) > 1;
                    var ambiguous = new List<Row>();
                    foreach (var r in g)
                    {
                        if (!anyGood || r.Status != Confirmed || g.Count(x => x.Status == Confirmed) > 1) ambiguous.Add(r);
                        r.Evidence = (bothGood ? "el EXE accede en ambos offsets y no decide; " : "") + "los SDK discrepan: " + all + (r.Evidence.Length > 0 ? "; " + r.Evidence : "");
                    }
                    foreach (var r in ambiguous) r.Status = Contra;
                }
                rows.AddRange(list);
            }

            // ---- salida ----
            Directory.CreateDirectory(outDir);
            Csv.Write(Path.Combine(outDir, "layouts.csv"), new[] { "class", "kind", "member", "offset", "size", "type", "sdk", "exe", "status", "evidence" },
                rows.Select(r => (IList<string>)new[] { r.Class, r.Kind, r.Member, r.Offset, r.Size, r.Type, r.Sdk, r.Exe, r.Status, r.Evidence }));
            Report(outDir, rows, rtti, sdks, decls, exactSize, accesses, methods.Count);
            return 0;
        }

        static void Report(string outDir, List<Row> rows, Dictionary<string, Rtti> rtti, List<Sdk> sdks, SortedDictionary<string, List<Decl>> decls,
            Dictionary<string, long> exactSize, Dictionary<string, Dictionary<long, List<Access>>> accesses, int methodCount)
        {
            var md = new StringBuilder();
            md.Append("# Layouts de clases\n\nGenerado por `tools/ReIV.Tools/ClassLayouts.cs` (estatico, sin ejecutar el juego) contra `GTAIV.exe` 1.0.7.0, SHA-256 `" + ExeSha + "`. Detalle completo en [layouts.csv](layouts.csv).\n\n");
            md.Append("## Estados\n\n- `confirmado_exe`: tamano visto en la asignacion, base segun RTTI, o acceso `[this+offset]` con el ancho declarado (campos compuestos: acceso al inicio). **Confirma posicion y ancho, no el nombre**, que es el del SDK.\n");
            md.Append("- `consistente`: compatible (cota de pool o de derivada, acceso de otro ancho, o cabe en el tamano confirmado) sin prueba directa.\n- `solo_sdk`: sin evidencia en el EXE.\n- `contradiccion`: el EXE o los SDK entre si discrepan. Cuando dos SDK dan offsets distintos al mismo nombre, el que no tiene acceso observado queda aqui.\n\n");
            md.Append("## Resumen\n\n| tipo | " + Confirmed + " | " + Consistent + " | " + SdkOnly + " | " + Contra + " | total |\n|---|---|---|---|---|---|\n");
            foreach (var kind in new[] { "size", "base", "field" })
            {
                var k = rows.Where(r => r.Kind == kind).ToList();
                md.Append("| " + (kind == "size" ? "tamano" : kind == "base" ? "base" : "campo") + " | " + k.Count(r => r.Status == Confirmed) + " | " + k.Count(r => r.Status == Consistent) + " | " + k.Count(r => r.Status == SdkOnly) + " | " + k.Count(r => r.Status == Contra) + " | " + k.Count + " |\n");
            }
            int n = rtti.Count;
            int withSize = exactSize.Keys.Count(rtti.ContainsKey);
            int withSdk = decls.Keys.Count(rtti.ContainsKey);
            int withField = rows.Where(r => r.Kind == "field" && r.Status == Confirmed && rtti.ContainsKey(r.Class)).Select(r => r.Class).Distinct().Count();
            md.Append("\n## Cobertura (sobre " + n + " tipos RTTI)\n\n- Con tamano exacto confirmado: " + withSize + ".\n- Con declaracion de layout en algun SDK: " + withSdk + ".\n- Con al menos un campo confirmado: " + withField + ".\n- Con base RTTI (jerarquia, no es layout): " + rtti.Values.Count(c => c.Bases.Length > 0) + ".\n");
            md.Append("- Clases/estructuras de los SDK sin RTTI (aparte de los " + n + "): " + decls.Keys.Count(k => !rtti.ContainsKey(k)) + ".\n- Funciones usadas como metodos de partida: " + methodCount + ".\n\n");
            md.Append("Limites: el flujo de datos solo sigue `this` en registros y huecos `[ebp]`, un nivel de llamadas directas; no ve accesos a traves de punteros desde otras clases. Por eso `solo_sdk` no significa falso. Los campos de relleno (`pad`, `field_*`, banderas numeradas) no se listan.\n\n");
            var notes = sdks.SelectMany(s => s.Classes.Values).Where(d => d.Note.Length > 0).OrderBy(d => d.Name, StringComparer.Ordinal).ToList();
            if (notes.Count > 0)
            {
                md.Append("## Declaraciones cuyo calculo no cuadra\n\nSus offsets posteriores al desajuste pueden estar mal calculados por esta herramienta o mal declarados.\n\n");
                foreach (var d in notes) md.Append("- `" + d.Name + "` (" + d.Sdk + "): " + d.Note + "\n");
                md.Append("\n");
            }
            md.Append("## Contradicciones de tamano y base\n\n| clase | tipo | SDK | valor SDK | EXE | evidencia |\n|---|---|---|---|---|---|\n");
            foreach (var r in rows.Where(r => r.Kind != "field" && r.Status == Contra))
                md.Append("| `" + r.Class + "` | " + r.Kind + " | " + r.Sdk + " | " + (r.Kind == "base" ? r.Member : r.Size) + " | " + r.Exe + " | " + r.Evidence + " |\n");
            md.Append("\n## Clases prioritarias\n");
            foreach (var name in Priority)
            {
                md.Append("\n### " + name + "\n\n");
                foreach (var r in rows.Where(r => r.Class == name && r.Kind != "field"))
                    md.Append("- " + (r.Kind == "size" ? "tamano " + (r.Size.Length > 0 ? r.Size : r.Exe) : "base " + r.Member) + ": `" + r.Status + "`" + (r.Sdk.Length > 0 ? " (" + r.Sdk + ")" : "") + (r.Evidence.Length > 0 ? "; " + r.Evidence : "") + "\n");
                var f = rows.Where(r => r.Class == name && r.Kind == "field").ToList();
                if (f.Count == 0) { md.Append("- Sin campos propios nombrados en los SDK.\n"); continue; }
                md.Append("\n| offset | campo | tipo | SDK | estado | evidencia |\n|---|---|---|---|---|---|\n");
                foreach (var r in f) md.Append("| " + r.Offset + " | `" + r.Member + "` | `" + r.Type + "` | " + r.Sdk + " | " + r.Status + " | " + r.Evidence + " |\n");
            }
            md.Append("\n## Otras clases con declaracion en los SDK\n\n| clase | RTTI | tamano | estado tamano | campos confirmados | consistentes | solo SDK | contradiccion |\n|---|---|---|---|---|---|---|---|\n");
            var byClass = rows.GroupBy(r => r.Class).ToDictionary(g => g.Key, g => g.ToList());
            foreach (var name in decls.Keys.Where(k => !Priority.Contains(k) && byClass.ContainsKey(k)))
            {
                var l = byClass[name]; var s = l.Where(r => r.Kind == "size").ToList(); var f = l.Where(r => r.Kind == "field").ToList();
                md.Append("| `" + name + "` | " + (rtti.ContainsKey(name) ? "si" : "no") + " | " + string.Join("/", s.Select(r => r.Size)) + " | " + string.Join("/", s.Select(r => r.Status)) + " | " + f.Count(r => r.Status == Confirmed) + " | " + f.Count(r => r.Status == Consistent) + " | " + f.Count(r => r.Status == SdkOnly) + " | " + f.Count(r => r.Status == Contra) + " |\n");
            }
            Repo.WriteText(Path.Combine(outDir, "Layouts.md"), md.ToString());
            Console.WriteLine(md.ToString().Substring(md.ToString().IndexOf("## Resumen"), 900));
        }

#if CLASSLAYOUTS_STANDALONE
        public static int Main(string[] a)
        {
            return Run(a[0], a[1], a[2], a.Length > 3 ? a[3] : Path.Combine(a[0], "docs", "MemoryMap"));
        }
#endif
    }
}
