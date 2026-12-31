using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Web.Script.Serialization;

namespace ReIV.Tools
{
    /// <summary>
    /// Banco aislado de clases de dibujo: extrae los cuerpos originales del EXE canonico, compila y ejecuta
    /// check.cpp del banco (con /Od, como el ASI, y con /O2), guarda la evidencia y actualiza el catalogo de hooks.
    /// Despues hay que ejecutar reversing/HookRegistry/generate.py.
    /// </summary>
    public static class DrawListBank
    {
        const string Canonical = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        const string Dir = "source/game/renderer/DrawLists/";

        public sealed class Body
        {
            public string Owner, Name, Fixture; public uint Va; public int Size;
            public Body(string owner, string name, string fixture, uint va, int size) { Owner = owner; Name = name; Fixture = fixture; Va = va; Size = size; }
        }

        public sealed class Bank
        {
            public string Key;        // carpeta en build/ y prefijo de la fixture
            public string Folder;     // reversing/<Clase>
            public string SpecFile;   // archivo de tools/ReIV.Tools que define el banco
            public string[] Classes;  // .h y .cpp compilados
            public string[] Headers;  // cabeceras adicionales sin .cpp en el banco
            public string Scope;
            public Body[] Bodies;
        }

        static string Sha(string path)
        {
            using (var sha = SHA256.Create())
                return string.Concat(sha.ComputeHash(File.ReadAllBytes(path)).Select(b => b.ToString("x2")));
        }

        static string Run(string file, string arguments, string directory, IDictionary<string, string> environment)
        {
            var info = new ProcessStartInfo(file, arguments)
            {
                UseShellExecute = false, RedirectStandardOutput = true, RedirectStandardError = true, WorkingDirectory = directory
            };
            if (environment != null) foreach (var pair in environment) info.EnvironmentVariables[pair.Key] = pair.Value;
            using (var process = Process.Start(info))
            {
                var error = process.StandardError.ReadToEndAsync();
                var output = process.StandardOutput.ReadToEnd();
                process.WaitForExit();
                if (process.ExitCode != 0) throw new InvalidOperationException(Path.GetFileName(file) + " fallo (" + process.ExitCode + "): " + output + error.Result);
                return output.Trim();
            }
        }

        static byte[] Read(byte[] exe, uint va, int size)
        {
            int pe = BitConverter.ToInt32(exe, 60), count = BitConverter.ToUInt16(exe, pe + 6), optional = BitConverter.ToUInt16(exe, pe + 20);
            for (int i = 0; i < count; i++)
            {
                int o = pe + 24 + optional + i * 40;
                uint start = BitConverter.ToUInt32(exe, o + 12), raw = BitConverter.ToUInt32(exe, o + 16), pointer = BitConverter.ToUInt32(exe, o + 20), rva = va - (uint)Repo.ImageBase;
                if (rva >= start && rva + size <= start + raw) return exe.Skip((int)(pointer + rva - start)).Take(size).ToArray();
            }
            throw new InvalidOperationException("VA fuera de las secciones: " + va.ToString("x"));
        }

        public static int Write(string root, string exePath, Bank bank)
        {
            if (Sha(exePath) != Canonical) throw new InvalidOperationException("El EXE no es el canonico: " + exePath);
            var exe = File.ReadAllBytes(exePath);
            var build = Path.Combine(root, "build", bank.Key);
            var evidence = bank.Folder + "/native-summary.json";
            Directory.CreateDirectory(build);
            var header = new StringBuilder();
            var entries = new List<object>();
            var seen = new HashSet<string>();
            foreach (var b in bank.Bodies)
            {
                var bytes = Read(exe, b.Va, b.Size);
                if (seen.Add(b.Fixture))
                    header.Append("const unsigned char Fixture" + b.Fixture + "[]={" + string.Join(",", bytes.Select(x => "0x" + x.ToString("x2"))) + "};\n");
                entries.Add(new Dictionary<string, object>
                {
                    { "class", b.Owner }, { "name", b.Name }, { "va", "0x" + b.Va.ToString("x8") }, { "body_size", b.Size },
                    { "bytes", string.Join(" ", bytes.Select(x => x.ToString("x2"))) }
                });
            }
            File.WriteAllText(Path.Combine(root, "build", bank.Key + "-fixture.h"), header.ToString());

            var programs = Environment.GetEnvironmentVariable("ProgramFiles(x86)");
            var vs = Run(Path.Combine(programs, "Microsoft Visual Studio", "Installer", "vswhere.exe"),
                "-latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath", root, null);
            var tool = Directory.GetDirectories(Path.Combine(vs, "VC", "Tools", "MSVC")).OrderByDescending(d => d, StringComparer.Ordinal).First();
            var kits = Path.Combine(programs, "Windows Kits", "10");
            var sdk = Directory.GetDirectories(Path.Combine(kits, "Include")).OrderByDescending(d => d, StringComparer.Ordinal).First();
            var lib = Path.Combine(kits, "Lib", Path.GetFileName(sdk));
            var bin = Path.Combine(tool, "bin", "Hostx64", "x86");
            var environment = new Dictionary<string, string>
            {
                { "INCLUDE", string.Join(";", Path.Combine(tool, "include"), Path.Combine(sdk, "ucrt"), Path.Combine(sdk, "shared"), Path.Combine(sdk, "um")) },
                { "LIB", string.Join(";", Path.Combine(tool, "lib", "x86"), Path.Combine(lib, "ucrt", "x86"), Path.Combine(lib, "um", "x86")) },
                { "PATH", bin + ";" + Environment.GetEnvironmentVariable("PATH") }
            };

            var results = new List<object>();
            var binaries = new Dictionary<string, object>();
            foreach (var mode in new[] { "Od", "O2" })
            {
                var output = "build/" + bank.Key + "/check-" + mode + ".exe";
                Run(Path.Combine(bin, "cl.exe"), "/nologo /std:c++17 /W3 /WX /EHsc /" + mode + " /I source " + bank.Folder + "/check.cpp " +
                    string.Join(" ", bank.Classes.Select(c => Dir + c + ".cpp")) + " /Fe" + output + " /Fobuild/" + bank.Key + "/", root, environment);
                var last = Run(Path.Combine(root, output), "", root, null).Split('\n').Last().Trim();
                var result = new JavaScriptSerializer().Deserialize<Dictionary<string, object>>(last);
                Console.WriteLine("/" + mode + " " + last);
                if (!(bool)result["passed"] || Convert.ToInt32(result["failures"]) != 0) throw new InvalidOperationException("La comparacion fallo.");
                result["optimization"] = "/" + mode;
                results.Add(result);
                binaries["/" + mode] = Sha(Path.Combine(root, output));
            }

            var sources = bank.Classes.SelectMany(c => new[] { Dir + c + ".h", Dir + c + ".cpp" }).Concat(bank.Headers.Select(h => Dir + h))
                .Concat(new[] { bank.Folder + "/check.cpp", "tools/ReIV.Tools/DrawListBank.cs", "tools/ReIV.Tools/" + bank.SpecFile }).ToArray();
            var hashes = sources.ToDictionary(s => s, s => (object)Sha(Path.Combine(root, s)));
            var scope = bank.Scope;
            var first = (Dictionary<string, object>)results[0];
            var record = new Dictionary<string, object>
            {
                { "date", DateTime.Now.ToString("o") }, { "passed", true }, { "failures", 0 },
                { "comparisons", results.Cast<Dictionary<string, object>>().Sum(r => Convert.ToInt32(r["comparisons"])) },
                { "comparisons_per_build", first["comparisons"] }, { "builds", results }, { "scope", scope }, { "in_game", false },
                { "exe_sha256", Canonical }, { "hashes", hashes }, { "additional_source_sha256", hashes }, { "comparison_exe_sha256", binaries },
                { "compiler", tool }, { "entries", entries }
            };
            Repo.WriteText(Path.Combine(root, evidence), new JavaScriptSerializer().Serialize(record) + "\n");
            Register(root, bank);
            return 0;
        }

        // Edicion textual para conservar el formato del catalogo (json.dump con indent=2 y CRLF).
        static void Register(string root, Bank bank)
        {
            var path = Path.Combine(root, "reversing", "HookRegistry", "catalog.json");
            var text = File.ReadAllText(path, Encoding.UTF8);
            var eol = text.Contains("\r\n") ? "\r\n" : "\n";
            var keys = new HashSet<string>(bank.Bodies.Select(b => b.Owner + "|" + (b.Va - (uint)Repo.ImageBase).ToString("x8")));
            var kept = Regex.Matches(text, @"^  \{\r?\n.*?^  \}", RegexOptions.Multiline | RegexOptions.Singleline).Cast<Match>().Select(m => m.Value)
                .Where(row => !keys.Contains(Regex.Match(row, "\"class\": \"([^\"]*)\"").Groups[1].Value + "|" +
                    Regex.Match(row, "\"rva\": \"0x([0-9a-fA-F]+)\"").Groups[1].Value.ToLowerInvariant().PadLeft(8, '0'))).ToList();
            foreach (var b in bank.Bodies)
            {
                var fields = new[]
                {
                    "\"class\": \"" + b.Owner + "\"", "\"fn_name\": \"" + b.Name + "\"", "\"rva\": \"0x" + (b.Va - (uint)Repo.ImageBase).ToString("X8") + "\"",
                    "\"reversed\": 1", "\"locked\": 0", "\"validated\": 1", "\"type\": \"S\"", "\"entry_kind\": \"isolated_reconstruction_comparison\"",
                    "\"address_checked\": 1", "\"runtime_checked\": 0", "\"reconstruction_validated\": 1", "\"standalone\": 1",
                    "\"source\": \"" + Dir + b.Owner + ".h\"", "\"evidence\": \"" + bank.Folder + "/native-summary.json\"", "\"scope\": \"" + bank.Scope + "\""
                };
                kept.Add("  {" + eol + string.Join("," + eol, fields.Select(f => "    " + f)) + eol + "  }");
            }
            File.WriteAllText(path, "[" + eol + string.Join("," + eol, kept) + eol + "]" + eol, new UTF8Encoding(false));
        }
    }
}
