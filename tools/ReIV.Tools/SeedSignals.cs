// Senales independientes del flujo de this, combinadas y calibradas con clases ocultas: vecindad de
// direcciones (unidad de compilacion), llamadores, llamados, datos globales y cadenas compartidos.
// Cada combinacion de senales recibe el nivel que mide en datos que no la generan. Lo usa SeedAnalysis.
// Los llamadores de clases hermanas (H) solo anaden altas, en pareja con otra senal.
using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Text;

namespace ReIV.Tools
{
    public static partial class SeedAnalysis
    {
        const int MaxShared = 16;   // un dato usado por mas funciones no distingue clases
        const int MaxPopular = 40;  // un llamado tan comun es una utilidad, no un metodo propio

        sealed class Pred { public string Owner, Key, Evidence; public int Conf; }

        sealed class Signals
        {
            readonly Dictionary<long, Func> funcs; readonly Flow flow; readonly Dictionary<string, long> sizes;
            readonly Dictionary<long, List<long>> callers = new Dictionary<long, List<long>>();
            readonly Dictionary<long, List<long>> users = new Dictionary<long, List<long>>();

            public Signals(Dictionary<long, Func> funcs, Flow flow, Dictionary<string, long> sizes)
            {
                this.funcs = funcs; this.flow = flow; this.sizes = sizes;
                foreach (var f in funcs.Values.OrderBy(f => f.Va))
                {
                    foreach (var t in f.Direct.Concat(f.Taken).Distinct()) if (t != f.Va && funcs.ContainsKey(t)) Push(callers, t, f.Va);
                    foreach (var d in f.Data) Push(users, d, f.Va);
                }
            }
            static void Push(Dictionary<long, List<long>> d, long k, long v) { List<long> l; if (!d.TryGetValue(k, out l)) d[k] = l = new List<long>(); l.Add(v); }

            static bool Related(string a, string b) { return IsA(a, b) || IsA(b, a); }

            /// <summary>Clase propuesta para cada objetivo a partir de las anclas (nunca del propio objetivo).</summary>
            public Dictionary<long, Pred> Predict(Dictionary<long, string> anchors, Result typed, IEnumerable<long> targets, bool extra = false)
            {
                var known = anchors.Keys.Where(funcs.ContainsKey).OrderBy(v => v).ToArray();
                var result = new Dictionary<long, Pred>();
                // campos de this que usan los metodos conocidos de cada clase
                var fields = new Dictionary<string, Dictionary<int, int>>();
                foreach (var f in known)
                {
                    Dictionary<int, int> d; if (!fields.TryGetValue(anchors[f], out d)) fields[anchors[f]] = d = new Dictionary<int, int>();
                    foreach (var o in funcs[f].Offsets) { int n; d.TryGetValue(o, out n); d[o] = n + 1; }
                }
                foreach (var f in targets)
                {
                    var votes = new List<Tuple<char, string, string, long>>(); // senal, fuerza, clase, testigo
                    // 1. vecindad: anclas anterior y siguiente en direccion
                    int at = Array.BinarySearch(known, f); int lo = at >= 0 ? at - 1 : ~at - 1, hi = at >= 0 ? at + 1 : ~at;
                    string prev = lo >= 0 && f - known[lo] <= 0x400 ? anchors[known[lo]] : null;
                    string next = hi < known.Length && known[hi] - f <= 0x400 ? anchors[known[hi]] : null;
                    if (prev != null && prev == next)
                    {
                        bool wide = lo >= 1 && hi + 1 < known.Length && anchors[known[lo - 1]] == prev && anchors[known[hi + 1]] == prev;
                        votes.Add(Tuple.Create('V', wide ? "4" : "2", prev, known[lo]));
                    }
                    else
                    {
                        if (prev != null && f - known[lo] <= 0x100) votes.Add(Tuple.Create('V', "1", prev, known[lo]));
                        if (next != null && known[hi] - f <= 0x100) votes.Add(Tuple.Create('V', "1", next, known[hi]));
                    }
                    // 2. llamadores (y funciones que toman su direccion)
                    List<long> l;
                    if (callers.TryGetValue(f, out l)) Agree(votes, 'L', l.Where(anchors.ContainsKey).ToList(), anchors, l.Count);
                    // 3. metodos de clase conocida a los que llama
                    var callees = funcs[f].Direct.Distinct().Where(t => t != f && anchors.ContainsKey(t) && callers.ContainsKey(t) && callers[t].Count <= MaxPopular).ToList();
                    Agree(votes, 'C', callees, anchors, callees.Count);
                    // 4. datos globales y cadenas que solo comparte con una clase
                    var data = new Dictionary<string, HashSet<long>>();
                    foreach (var d in funcs[f].Data)
                    {
                        var u = users[d]; if (u.Count > MaxShared) continue;
                        var cl = u.Where(g => g != f && anchors.ContainsKey(g)).Select(g => anchors[g]).Distinct().ToList();
                        if (cl.Count != 1) continue;
                        HashSet<long> s; if (!data.TryGetValue(cl[0], out s)) data[cl[0]] = s = new HashSet<long>(); s.Add(d);
                    }
                    foreach (var d in data) votes.Add(Tuple.Create('D', d.Value.Count >= 2 ? "2" : "1", d.Key, d.Value.Min()));
                    if (extra)
                    {
                        // H: llamadores de clases hermanas, base comun
                        if (callers.TryGetValue(f, out l))
                        {
                            var w = l.Where(x => x != f && anchors.ContainsKey(x)).ToList();
                            var cl = w.Select(x => anchors[x]).Distinct().ToList();
                            if (cl.Count >= 2 && !cl.Any(x => cl.All(y => IsA(x, y))))
                            {
                                var top = Anc(cl[0]).Where(x => cl.All(y => IsA(y, x))).OrderByDescending(x => Anc(x).Count).FirstOrDefault();
                                if (top != null) votes.Add(Tuple.Create('H', cl.Count >= 3 ? "2" : "1", top, w[0]));
                            }
                        }
                    }
                    if (votes.Count == 0) continue;
                    // 5. disposicion: los campos que toca f ya los usan los metodos de la clase propuesta (solo corrobora)
                    var mine = funcs[f].Offsets.Where(o => o > 0).ToList();
                    if (mine.Count >= 2)
                        foreach (var c in votes.Select(v => v.Item3).Distinct().ToList())
                        {
                            var line0 = new[] { c }.Concat(Anc(c)).Where(fields.ContainsKey).Select(x => fields[x]).ToList();
                            if (mine.All(o => line0.Any(d => d.ContainsKey(o)))) votes.Add(Tuple.Create('O', mine.Count >= 4 ? "2" : "1", c, f));
                        }

                    Found t0; typed.Found.TryGetValue(f, out t0);
                    // la regla constructor no cuenta: es la misma prueba que produce parte de la verdad
                    string line = t0 == null || t0.Key.StartsWith("constructor") ? null : t0.Owner;
                    var ranked = votes.Select(v => v.Item3).Distinct().Where(c => Fits(f, c)).Select(c =>
                    {
                        var own = votes.Where(v => v.Item3 == c).GroupBy(v => v.Item1).OrderBy(g => "VLCDHO".IndexOf(g.Key)).ToList();
                        string key = string.Join("", own.Select(g => g.Key + g.Max(v => v.Item2)));
                        int score = own.Count * 10 + own.Sum(g => int.Parse(g.Max(v => v.Item2), CultureInfo.InvariantCulture));
                        if (line != null && line == c) { key += "F"; score += 12; }
                        else if (line != null && IsA(c, line)) { key += "f"; score += 8; }
                        else if (line != null && !Related(c, line)) score -= 5;
                        return new { c, key, score, own };
                    }).OrderByDescending(x => x.score).ThenBy(x => x.c, StringComparer.Ordinal).ToList();
                    if (ranked.Count == 0 || (ranked.Count > 1 && ranked[0].score == ranked[1].score)) continue;
                    var best = ranked[0];
                    if (votes.Any(v => !Related(v.Item3, best.c)) || (line != null && !Related(line, best.c))) best = new { best.c, key = best.key + "_conflicto", best.score, best.own };
                    string shape = (funcs[f].Live & 2) != 0 ? "" : "_sin_this";
                    result[f] = new Pred
                    {
                        Owner = best.c, Key = best.key + shape,
                        Evidence = string.Join(" ", best.own.Select(g => g.Key + ":" + H(g.First().Item4)))
                    };
                }
                return result;
            }

            // todos los testigos conocidos de la misma clase; "2" si son dos o mas y no hay otros sin clase en mayoria
            static void Agree(List<Tuple<char, string, string, long>> votes, char signal, List<long> witnesses, Dictionary<long, string> anchors, int total)
            {
                if (witnesses.Count == 0) return;
                var classes = witnesses.Select(w => anchors[w]).Distinct().ToList();
                var top = classes.FirstOrDefault(x => classes.All(y => IsA(x, y)));
                if (top == null) return;
                votes.Add(Tuple.Create(signal, witnesses.Count >= 2 && witnesses.Count * 2 >= total ? "2" : "1", top, witnesses[0]));
            }

            bool Fits(long f, string c)
            {
                long size; Body b;
                return (funcs[f].Live & 2) == 0 || !sizes.TryGetValue(c, out size) || !flow.bodies.TryGetValue(f, out b) || b.MaxOff[1] < size;
            }
        }

        sealed class Tally
        {
            public int N, Exact, Line;
            public void Add(string got, string want) { N++; if (got == want) Exact++; if (IsA(got, want) || IsA(want, got)) Line++; }
            public string PExact { get { return Pct(Exact, N); } }
            public string PLine { get { return Pct(Line, N); } }
            static string Pct(int a, int t) { return t == 0 ? "-" : (100.0 * a / t).ToString("0", CultureInfo.InvariantCulture) + " %"; }
        }

        sealed class SignalRun { public Dictionary<long, Pred> Predictions; public string Report; }

        /// <summary>Calibra las combinaciones en los pliegues 0-2, las mide en 3-4 y predice las funciones sin clase.</summary>
        static SignalRun RunSignals(Signals signals, Dictionary<long, string> truth, Dictionary<long, string> anchorsAll, HashSet<long> virtuals,
            Func<HashSet<long>, Result> typed, Result typedAll, IEnumerable<long> pending)
        {
            var folds = Enumerable.Range(0, 5).Select(i => new HashSet<long>(truth.Keys.Where(v => (int)((v >> 4) * 2654435761L % 997 % 5) == i))).ToList();
            var held = new List<Tuple<int, long, Pred>>(); var wide = new List<Tuple<int, long, Pred>>(); var flowAlta = new Dictionary<long, Found>();
            for (int i = 0; i < 5; i++)
            {
                var anchors = anchorsAll.Where(k => !folds[i].Contains(k.Key)).ToDictionary(k => k.Key, k => k.Value);
                var flowResult = typed(folds[i]);
                foreach (var p in signals.Predict(anchors, flowResult, folds[i])) held.Add(Tuple.Create(i, p.Key, p.Value));
                foreach (var p in signals.Predict(anchors, flowResult, folds[i], true)) wide.Add(Tuple.Create(i, p.Key, p.Value));
                if (i >= 3) foreach (var p in flowResult.Found) if (folds[i].Contains(p.Key) && p.Value.Conf == 3) flowAlta[p.Key] = p.Value;
            }
            var calibrator = new Calibrator(held.Where(h => h.Item1 < 3).Select(h => Tuple.Create(h.Item2, h.Item3)),
                wide.Where(h => h.Item1 < 3).Select(h => Tuple.Create(h.Item2, h.Item3)), truth, virtuals);
            var all = calibrator.all; var nonVirtual = calibrator.nonVirtual; var groupAll = calibrator.groupAll; var groupNv = calibrator.groupNv;
            Func<string, int> level = calibrator.Level;
            // altas del grupo de medicion, por pliegue
            var testBase = held.Where(h => h.Item1 >= 3).ToDictionary(h => h.Item2, h => h.Item3);
            var testHigh = calibrator.High(testBase, wide.Where(h => h.Item1 >= 3).ToDictionary(h => h.Item2, h => h.Item3));

            var md = new StringBuilder();
            md.Append("## Senales combinadas\n\nVecindad de direcciones (`V`), llamadores (`L`), llamados (`C`), datos y cadenas compartidos (`D`), campos de this que la clase ya usa (`O`, solo corrobora) y coincidencia con el flujo de this (`F` misma clase, `f` derivada de ella). El numero es la fuerza de la senal. Verdad conocida: ranuras de vtable, constructores/destructores y reconstruidas (" + truth.Count + "). Cinco pliegues por funcion; se calibra en 0-2 y se mide en 3-4. Alta: dos senales como minimo, exacta >= 90 % en calibracion, tambien solo en no virtuales (20 y 10 casos como minimo), sin conflicto. Una combinacion con `O` tambien alcanza alta si la alcanzan las demas senales.\n\n");
            md.Append("| Medicion (pliegues 3-4) | Nivel | Deducidas | Exacta | Linea |\n| --- | --- | ---: | ---: | ---: |\n");
            var names = new[] { "", "baja", "media", "alta" };
            int hidden = folds[3].Count + folds[4].Count, hiddenNv = folds[3].Concat(folds[4]).Count(v => !virtuals.Contains(v));
            foreach (var part in new[] { Tuple.Create("todas (" + hidden + ")", false), Tuple.Create("no virtuales (" + hiddenNv + ")", true) })
            {
                var test = held.Where(h => h.Item1 >= 3 && (!part.Item2 || !virtuals.Contains(h.Item2))).ToList();
                var sibling = testHigh.Where(h => h.Value.Item2 && (!part.Item2 || !virtuals.Contains(h.Key))).ToList();
                foreach (var l in new[] { 3, 2, 1 })
                {
                    var t = new Tally(); foreach (var h in test.Where(h => level(h.Item3.Key) == l && (l == 3 || !testHigh.ContainsKey(h.Item2)))) t.Add(h.Item3.Owner, truth[h.Item2]);
                    md.Append("| " + part.Item1 + " | " + names[l] + " | " + t.N + " | " + t.PExact + " | " + t.PLine + " |\n");
                    Console.WriteLine("senales " + part.Item1 + " " + names[l] + " " + t.N + " " + t.PExact + " " + t.PLine);
                }
                var brothers = new Tally(); foreach (var h in sibling) brothers.Add(h.Value.Item1, truth[h.Key]);
                md.Append("| " + part.Item1 + " | alta anadida por `H` | " + brothers.N + " | " + brothers.PExact + " | " + brothers.PLine + " |\n");
                Console.WriteLine("hermanas " + part.Item1 + " " + brothers.N + " " + brothers.PExact);
                var before = new Tally(); var union = new Tally();
                var best = flowAlta.Where(p => !part.Item2 || !virtuals.Contains(p.Key)).Where(p => !p.Value.Key.StartsWith("constructor")).ToDictionary(p => p.Key, p => p.Value.Owner);
                foreach (var p in best) before.Add(p.Value, truth[p.Key]);
                foreach (var h in testHigh.Where(h => !part.Item2 || !virtuals.Contains(h.Key))) best[h.Key] = h.Value.Item1;
                foreach (var p in best) union.Add(p.Value, truth[p.Key]);
                md.Append("| " + part.Item1 + " | alta solo flujo, sin `constructor` | " + before.N + " | " + before.PExact + " | " + before.PLine + " |\n");
                md.Append("| " + part.Item1 + " | alta flujo + senales | " + union.N + " | " + union.PExact + " | " + union.PLine + " |\n");
                Console.WriteLine("alta antes " + before.N + " " + before.PExact + "; despues " + union.N + " " + union.PExact);
            }
            // prueba dura: se ocultan a la vez todas las no virtuales, quedan como anclas solo las de vtable
            var direct = new HashSet<long>(truth.Keys.Where(v => !virtuals.Contains(v)));
            var hardAnchors = anchorsAll.Where(k => !direct.Contains(k.Key)).ToDictionary(k => k.Key, k => k.Value); var hardFlow = typed(direct);
            var hardTally = new Tally();
            foreach (var p in calibrator.High(signals.Predict(hardAnchors, hardFlow, direct), signals.Predict(hardAnchors, hardFlow, direct, true))) hardTally.Add(p.Value.Item1, truth[p.Key]);
            md.Append("\nPrueba dura: ocultando a la vez las " + direct.Count + " no virtuales conocidas (anclas solo de vtable), las reglas de nivel alta deducen " + hardTally.N + " con exacta " + hardTally.PExact + " y linea " + hardTally.PLine + ".\n");
            Console.WriteLine("prueba dura alta " + hardTally.N + " " + hardTally.PExact + " " + hardTally.PLine);
            md.Append("\n| Combinacion | Calibracion | Exacta | No virtuales | Exacta | Medicion | Exacta | Nivel |\n| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |\n");
            foreach (var k in all.OrderByDescending(k => k.Value.N).ThenBy(k => k.Key, StringComparer.Ordinal).Where(k => k.Value.N >= 20))
            {
                Tally nv; if (!nonVirtual.TryGetValue(k.Key, out nv)) nv = new Tally();
                var t = new Tally(); foreach (var h in held.Where(h => h.Item1 >= 3 && h.Item3.Key == k.Key)) t.Add(h.Item3.Owner, truth[h.Item2]);
                md.Append("| `" + k.Key + "` | " + k.Value.N + " | " + k.Value.PExact + " | " + nv.N + " | " + nv.PExact + " | " + t.N + " | " + t.PExact + " | " + names[level(k.Key)] + " |\n");
                Console.WriteLine(k.Key + " cal " + k.Value.N + " " + k.Value.PExact + " nv " + nv.N + " " + nv.PExact + " med " + t.N + " " + t.PExact + " " + names[level(k.Key)]);
            }
            md.Append("\nGrupos (mismas senales sin mirar la fuerza), usados cuando la combinacion tiene menos de 20 casos o de 10 no virtuales:\n\n| Grupo | Calibracion | Exacta | No virtuales | Exacta |\n| --- | ---: | ---: | ---: | ---: |\n");
            foreach (var k in groupAll.OrderByDescending(k => k.Value.N).ThenBy(k => k.Key, StringComparer.Ordinal).Where(k => k.Value.N >= 8))
            {
                Tally nv; if (!groupNv.TryGetValue(k.Key, out nv)) nv = new Tally();
                md.Append("| `" + k.Key + "` | " + k.Value.N + " | " + k.Value.PExact + " | " + nv.N + " | " + nv.PExact + " |\n");
                Console.WriteLine("grupo " + k.Key + " " + k.Value.N + " " + k.Value.PExact + " nv " + nv.N + " " + nv.PExact);
            }
            var predictions = signals.Predict(anchorsAll, typedAll, pending);
            foreach (var p in predictions.Values) p.Conf = level(p.Key);
            var widePending = signals.Predict(anchorsAll, typedAll, pending, true);
            foreach (var h in calibrator.High(predictions, widePending).Where(h => h.Value.Item2))
            {
                var p = widePending[h.Key]; p.Conf = 3; p.Key = "hermanas:" + calibrator.PairFor(p.Key); predictions[h.Key] = p;
            }
            md.Append("\n`H` (llamadores de clases hermanas: se propone su base comun) solo anade altas: pareja `H` + otra senal de acuerdo, exacta >= 95 % en calibracion (20 casos, 10 no virtuales). Parejas que lo cumplen: " + calibrator.Passing() + ".\n\nProbadas y descartadas (1 de enero de 2027, elegidas sin mirar los pliegues 3-4 salvo la ultima): objeto compartido entre llamadas, llamados poco comunes compartidos, tablas estaticas de punteros a funciones y acuerdo con la derivada que da el flujo, porque no anadian altas por encima del umbral; segunda pasada con las altas nuevas como ancla: 5 de 5 correctas en validacion cruzada de los pliegues 0-2, pero 2 de 3 en los pliegues 3-4.\n");
            return new SignalRun { Predictions = predictions, Report = md.ToString() };
        }

        // Calibracion: niveles de las combinaciones y alta adicional por parejas de senales concordantes
        sealed class Calibrator
        {
            public readonly Dictionary<string, Tally> all = new Dictionary<string, Tally>(), nonVirtual = new Dictionary<string, Tally>(), groupAll = new Dictionary<string, Tally>(),
                groupNv = new Dictionary<string, Tally>(), plainAll = new Dictionary<string, Tally>(), plainNv = new Dictionary<string, Tally>(),
                pairAll = new Dictionary<string, Tally>(), pairNv = new Dictionary<string, Tally>();
            readonly Dictionary<string, int> cache = new Dictionary<string, int>();
            const double PairExact = 0.95;

            public Calibrator(IEnumerable<Tuple<long, Pred>> basic, IEnumerable<Tuple<long, Pred>> extended, Dictionary<long, string> truth, HashSet<long> virtuals)
            {
                foreach (var h in basic)
                {
                    var key = h.Item2.Key; var plain = Group(key).Replace("O", ""); bool nv = !virtuals.Contains(h.Item1);
                    Count(all, key, h.Item2.Owner, truth[h.Item1]); Count(groupAll, Group(key), h.Item2.Owner, truth[h.Item1]); Count(plainAll, plain, h.Item2.Owner, truth[h.Item1]);
                    if (!nv) continue;
                    Count(nonVirtual, key, h.Item2.Owner, truth[h.Item1]); Count(groupNv, Group(key), h.Item2.Owner, truth[h.Item1]); Count(plainNv, plain, h.Item2.Owner, truth[h.Item1]);
                }
                foreach (var h in extended)
                    foreach (var pair in Pairs(h.Item2.Key))
                    {
                        Count(pairAll, pair, h.Item2.Owner, truth[h.Item1]);
                        if (!virtuals.Contains(h.Item1)) Count(pairNv, pair, h.Item2.Owner, truth[h.Item1]);
                    }
            }

            // parejas de senales distintas (con y sin fuerza) en las que una es H
            IEnumerable<string> Pairs(string key)
            {
                if (key.Contains("conflicto")) yield break;
                int cut = key.IndexOf('_'); string body = cut < 0 ? key : key.Substring(0, cut), shape = cut < 0 ? "" : key.Substring(cut);
                var tokens = new List<string>();
                for (int i = 0; i < body.Length; i++) if (char.IsLetter(body[i])) tokens.Add(i + 1 < body.Length && char.IsDigit(body[i + 1]) ? body.Substring(i, 2) : body.Substring(i, 1));
                tokens.RemoveAll(t => t[0] == 'O');
                for (int i = 0; i < tokens.Count; i++)
                    for (int j = i + 1; j < tokens.Count; j++)
                    {
                        if (tokens[i][0] != 'H' && tokens[j][0] != 'H') continue;
                        foreach (var a in new[] { tokens[i], tokens[i].Substring(0, 1) }.Distinct())
                            foreach (var b in new[] { tokens[j], tokens[j].Substring(0, 1) }.Distinct()) yield return a + "+" + b + shape;
                    }
            }

            static bool Passes(Tally t, Tally nv, double min) { return t != null && t.N >= 20 && t.Exact >= min * t.N && nv != null && nv.N >= 10 && nv.Exact >= min * nv.N; }

            public string Passing()
            {
                var l = pairAll.Keys.Where(k => { Tally nv; return pairNv.TryGetValue(k, out nv) && Passes(pairAll[k], nv, PairExact); }).OrderBy(k => k, StringComparer.Ordinal).ToList();
                return l.Count == 0 ? "ninguna" : string.Join(", ", l.Select(k => "`" + k + "` (" + pairAll[k].N + ", " + pairAll[k].PExact + ")"));
            }

            public int Level(string key)
            {
                int v; if (cache.TryGetValue(key, out v)) return v;
                Tally t, nv; all.TryGetValue(key, out t); nonVirtual.TryGetValue(key, out nv);
                if (t == null || t.N < 20 || nv == null || nv.N < 10) { groupAll.TryGetValue(Group(key), out t); groupNv.TryGetValue(Group(key), out nv); }
                // alta exige dos senales independientes; una sola, por precisa que salga, queda como candidata
                bool high = Group(key).Split('_')[0].Length >= 2 && !key.Contains("conflicto") && Passes(t, nv, 0.90);
                var plain = Group(key).Replace("O", "");
                if (!high && plain.Split('_')[0].Length >= 2 && !key.Contains("conflicto"))
                {
                    Tally pa, pn; plainAll.TryGetValue(plain, out pa); plainNv.TryGetValue(plain, out pn);
                    high = Passes(pa, pn, 0.90);
                }
                all.TryGetValue(key, out t);
                if (t == null || t.N < 8) groupAll.TryGetValue(Group(key), out t);
                return cache[key] = high ? 3 : t != null && t.N >= 8 && t.Line >= 0.75 * t.N ? 2 : 1;
            }

            public string PairFor(string key)
            {
                foreach (var pair in Pairs(key)) { Tally t, nv; pairAll.TryGetValue(pair, out t); pairNv.TryGetValue(pair, out nv); if (Passes(t, nv, PairExact)) return pair; }
                return null;
            }

            /// <summary>Predicciones de nivel alta: (clase, true si solo la alcanzan las senales nuevas).</summary>
            public Dictionary<long, Tuple<string, bool>> High(Dictionary<long, Pred> basic, Dictionary<long, Pred> extended)
            {
                var result = basic.Where(k => Level(k.Value.Key) == 3).ToDictionary(k => k.Key, k => Tuple.Create(k.Value.Owner, false));
                foreach (var k in extended) if (!result.ContainsKey(k.Key) && PairFor(k.Value.Key) != null) result[k.Key] = Tuple.Create(k.Value.Owner, true);
                return result;
            }
        }

        static string Group(string key) { return new string(key.Where(c => !char.IsDigit(c)).ToArray()); }

        static void Count(Dictionary<string, Tally> d, string key, string got, string want)
        {
            Tally t; if (!d.TryGetValue(key, out t)) d[key] = t = new Tally();
            t.Add(got, want);
        }
    }
}
