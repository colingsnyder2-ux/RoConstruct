import html, json
from pathlib import Path

P = Path(__file__).resolve().parent
a = json.loads((P / "full-audit.json").read_text())
v = json.loads((P / "vtable-audit.json").read_text())
c = a["direct_calls"]["counts"]
ic = json.loads((P / 'import-call-audit.json').read_text())['counts']
dg = json.loads((P / 'direct-groups.json').read_text())['counts']
dat = json.loads((P / 'import-data-reference-audit.json').read_text())['counts']
g = a["function_groups"]
def pct(n, d):
    return f"{n:,} / {d:,} ({n / d * 100:.2f}%)" if d else "N/A"
def row(name, value, detail):
    return "<tr>" + "".join(f"<td>{html.escape(str(x))}</td>" for x in (name, value, detail)) + "</tr>"
def table(rows):
    return "<table><tr><th>Measure</th><th>Result</th><th>Limits</th></tr>" + "".join(row(*r) for r in rows) + "</table>"
def section(title, rows):
    return f"<section><h2>{html.escape(title)}</h2>{table(rows)}</section>"
parts = []
functions = []
for name in ("code", "gen", "adjustor", "thunk", "eh"):
    x = g[name]; cat = x["catalog"]; norm = x["target_aware"]
    functions.append((name + " normalized candidates", pct(norm.get("normalized_match", 0), cat["functions"]), f"Compared {norm.get('compared', 0):,}; function identities and boundaries inferred."))
functions.append(("Code literal span matches", pct(g["code"]["catalog"]["raw_equal"], g["code"]["catalog"]["functions"]), "Mapped candidates only; unmapped functions are unknown, not failed."))
parts.append(section("1. Functions", functions))
parts.append(section("2. References", [("Direct calls: target candidate matches", pct(c["direct_match_candidate"], c["direct_total"]), f"{c['direct_different_candidate']:,} candidate differences; {c['direct_unknown']:,} unknown; inferred identities."), ("Direct target differences: identical candidate bodies", pct(dg.get('same_target_bytes', 0), dg['different']), "Both linked target byte spans match. Same bytes do not prove same global state or address-sensitive behavior."), ("Indirect calls", f"{c['indirect_unknown']:,} observed, targets unknown", "Static scan cannot determine runtime targets."), ("Calls to address zero", c.get("direct_zero", 0), "Static sites in this snapshot; runtime execution not established."), ("Original imports present", pct(a['imports']['present_in_rebuilt'], a['imports']['original']), "Corrected parser limit; presence only, not proof of call use."), ("Import call sites: same target", pct(ic['same_import'], ic['observed_original_import_sites']), f"{ic.get('different_import', 0)} candidate mismatches; {ic['unpaired']} unpaired. Matched function identities and offsets inferred."), ("Import data references: same target", pct(dat['same'], dat['observed']), f"{dat.get('different', 0)} candidate mismatch; {dat['unpaired']} unpaired. Inferred identities and offsets."), ("Experimental patches", "373 candidate sites applied in this copy", "33 audited sites, 302 safe direct clones, 1 late safe clone, 2 safe vtable clone slots, a standalone gdi32!RectVisible import descriptor, one retargeted caller, 21 accepted masked-equality call retargets, 3 zero-call repairs, one behavior-preserving wrapper redirect, and 9 unmapped masked-equivalent call retargets. Runtime verification is separate.")]))
s = v['slots']
parts.append(section("3. Object layout and RTTI", [("Vtable addresses mapped", pct(v['mapped_unique_original_addresses'], v['original_unique_table_addresses']), "Mappings inferred; includes primary and secondary tables."), ("Vtable slot candidates matching", pct(s['matching_expected'], s['mapped_slots']), f"{s['different_expected']:,} candidate differences; {s['unknown_expected']:,} unknown. Mapped slots can include duplicates."), ("Secondary/local tables compared", v['secondary_mapped_tables'], "Does not prove every secondary table was found."), ("RTTI type-name candidates present", pct(a['rtti_type_names']['present_in_rebuilt'], a['rtti_type_names']['original_candidates']), "Name presence only; hierarchy and offsets unverified."), ("Sizes, member offsets, inheritance", "Unknown", "No complete trusted layout inventory.")]))
parts.append(section("4. Data", [("Unique ASCII string candidates present", pct(a['strings']['present_in_rebuilt'], a['strings']['original_ascii_candidates']), "Null-terminated printable strings of at least six bytes; presence is not reference verification."), ("Globals, constants, defaults, initialization", "Unknown", "Unicode, dynamic strings, references and initialization order not comprehensively checked.")]))
r=a['resources']; pe=a['pe_structure']
parts.append(section("5. Executable structure", [("Resource leaves with identical payloads", pct(r['same_key_and_bytes'], r['original_entries']), "IDs, language and payload hashes; resource directory layout and external assets not checked."), ("Whole file literal equality", str(pe['literal_file_equal']), f"Original {pe['original_bytes']:,} bytes; rebuilt {pe['rebuilt_bytes']:,} bytes."), ("PE headers, sections, relocations and exports", "Partially assessed", "Selected headers and section names recorded in full-audit.json; complete layout not verified.")]))
parts.append(section("6. Build inputs", [("Source, compiler, flags, libraries, link order", "Unknown", "Current snapshots do not prove what inputs produced either executable."), ("Clean reproducible rebuild", "Unknown", "No clean rebuild compared against this snapshot."), ("Input snapshot hashes", "Recorded", "Snapshots freeze audited inputs; provenance and source-to-binary correspondence remain unverified.")]))
head = """<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>2008 client audit</title><style>body{font:16px system-ui;max-width:1150px;margin:2rem auto;padding:0 1rem;color:#172130}h1{margin-bottom:.3rem}section{margin:2rem 0}table{border-collapse:collapse;width:100%}th,td{border-bottom:1px solid #d8dfe8;text-align:left;padding:.65rem;vertical-align:top}th{background:#eef2f7}td:nth-child(2){font-weight:600;white-space:nowrap}.note{background:#fff3d6;padding:1rem;border-radius:.4rem}code{overflow-wrap:anywhere}</style><h1>2008 client static audit</h1><p>Frozen snapshot ? 2026-11-28</p><p class="note"><strong>No overall byte-exact percentage is established.</strong> Import counts corrected after finding a parser limit; earlier import warnings were inaccurate. Percentages have different denominators. Most are inferred candidate comparisons, not proof of correctness. Unchecked items remain unknown; normalized matches are not literal byte matches. Function catalog and disassembly may be incomplete.</p>"""
hashes = "".join("<li>" + html.escape(k) + ": <code>" + html.escape(a['inputs'][k]['sha256']) + "</code></li>" for k in ('original','rebuilt','map'))
footer = "<h2>Snapshot SHA-256</h2><ul>" + hashes + "</ul><p>Details: full-audit.json, vtable-audit.json, report.json and reccmp_precise.json in this folder. This is a fixed snapshot, not live monitoring. Vtable expected targets depend on inferred relocations and names; matching slots do not prove bindings.</p></html>"
(P / 'dashboard.html').write_text(head + ''.join(parts) + footer, encoding='utf-8')
print(P / 'dashboard.html')
