# Whole-sweep candidate report — 2026-11-28

Candidate: `work/donorfree-route/run/RobloxQTSweep.exe`
SHA-256: `a68c187322bb31068f983acb6ea05695942bf87c4047e62a5a128a9113939abd`
Baseline: `work/donorfree-route/run/RobloxQT.exe`
SHA-256: `2f52de7b6f9e3e13d3237b40f7d94257a90eab2f16b5da55f2b139d0809e3fa4`
Original: `work/donorfree-route/run/RobloxOrig.exe`
SHA-256: `2fbbfdf8577b5b28ea198c14747613ba8fd83d094363b2b23fe2f9e587343764`

The candidate is the frozen baseline with the three existing audit patch steps applied:
23 import-call IAT slots, 9 MFC error-handler direct calls, and 1 tokenizer data reference.
Exact hashes are in `../sweep-candidate-manifest.json`. No leased shared input was edited.
The main build `run/RobloxQT.exe` and the reference dashboard were left unchanged.

## Static audit deltas

From `static-deltas.json`; audits were rerun in the isolated `auto/sweep-20261128`
folder against the candidate PE, using the frozen `report.json`, `analysis.jsonl`
and `reccmp_precise.json` inputs.

| Measure | Baseline | Candidate | Delta |
|---|---:|---:|---:|
| Direct-call candidate matches | 41,946 / 69,753 | 41,955 / 69,753 | +9 |
| Direct-call candidate differences | 677 | 668 | -9 |
| Direct groups with different target | 677 | 668 | -9 |
| Direct groups where target bytes match | 303 | 304 | +1 |
| Import call sites with same target | 17,914 / 18,098 | 17,937 / 18,098 | +23 |
| Import call-site differences | 24 | 1 | -23 |
| Import data refs with same target | 1,895 / 1,911 | 1,896 / 1,911 | +1 |
| Import data-reference differences | 1 | 0 | -1 |
| Calls to address zero | 3 | 3 | unchanged |
| Code normalized candidates | 11,249 | 11,249 | unchanged* |
| Imports present | 2,960 / 3,011 | 2,960 / 3,011 | unchanged |
| RTTI name candidates present | 2,905 / 2,926 | 2,905 / 2,926 | unchanged |
| ASCII string candidates present | 9,133 / 9,281 | 9,133 / 9,281 | unchanged |
| Resource leaves identical | 379 / 379 | 379 / 379 | unchanged |

\* The function-normalized comparison reuses the frozen `reccmp_precise.json`, so it cannot
reflect byte changes in the candidate. The import-call, import-data and direct-call audits
re-disassemble the candidate PE and do reflect them. The remaining import-call difference is
`0x6ba6b0+0x9`, which expected `gdi32.dll/RectVisible` but the rebuild only offers
`user32.dll/GetMenuItemID`; it was deliberately skipped. These are inferred candidate
comparisons, not proof of literal byte equality.

## Exact patch verification

`verify_sweep_bytes.py` checked the candidate at each audited operand address and wrote
`byte-verification.json`:

- 23 import-call operands point at the expected IAT slots (the one unavailable
  `gdi32.dll/RectVisible` slot was left unchanged).
- 9 direct calls point at `00401680` instead of the former handler target.
- 1 tokenizer operand points at `msvcr90.dll/_mbstok_s` instead of `strtok_s`.
- Total: **33/33 verified patches**. Raw differing bytes are only 74 because several
  4-byte displacements share leading bytes, not because sites were missed.

## Extended direct-clone sweep

A second isolated variant, `run/RobloxQTSweepMax2.exe`
(`5cd29fe1632d3e32084876eaafcc4148f3366a8c4e6bd181742ead4a16dbe9cd`),
adds 302 direct calls to byte-identical clones with no external relative transfer.
It reaches **42,257 / 69,753** direct-call candidate matches (baseline 41,946;
33-site sweep 41,955) and **366** direct differences (baseline 677; 33-site sweep 668)
with no change to the import, string, RTTI or resource metrics. The one excluded
clone group (`004789e0`) has a relative transfer outside its own function span.
Details: `../sweep-max-20261128/MAX_SWEEP_REPORT.md` and
`../sweep-max2-20261128/static-comparison.json`. Runtime verification for this
variant is still pending.

## Runtime and feature sweeps

| Sweep | Baseline | Candidate | Result |
|---|---|---|---|
| `featladder.py` repeats (3 each) | 9/9, 8/9, 8/9 | 8/9, 8/9, 8/9 | No crash; failures are listview timing or status-bar reads |
| `insertsweep.py` | 41 classes, ours ok 25, orig ok 25, broken `{}` | 41 classes, ours ok 25, orig ok 25, broken `{}` | Identical |
| `propsweep.py` | 199 cases, crashing 0, also crash orig none | 199 cases, crashing 0, also crash orig none | Identical |
| `sweep_case_exe.py` (9 milestone cases) | 9/9 ok | 9/9 ok | Identical |
| `classsweep.py` | 1 class, harness debug-map fault | 1 class, harness debug-map fault | Harness-limited identically; no client regression |
| `codex_feature_scorecard.py --skip-api` | 136/146 (93.2%) | 137/146 (93.8%) | +1; all non-keybind rows at 100% for candidate |
| API parity | pending | running in background | see `api-parity-candidate.log` when complete |

The scorecard’s one point difference comes from `featladder`, which is timing-sensitive;
three direct repeats showed both executables scoring 8/9 or 9/9. The keyboard-shortcut row
is 0/9 for both because the harness cannot obtain foreground focus. All other candidate
rows are 100%: featladder when stable, insertsweep 25/25, interactive edit/save 16/16,
Studio tools 16/16, `feature_test.lua` 55/55, Play Solo 7/7, full features 7/7, and
server/client survival 2/2.

## Camera-control verification

- File→New screenshots: `../camera_gui_orig.png` and `../camera_gui_ours.png` have identical
  size 976x638; bottom-right crop diff bbox `(3,376,183,398)` only, consistent with status text.
- Run/Play Solo screenshots: `../camera_run_orig.png` and `../camera_run_ours.png` have
  identical size 976x638; bottom-right crop diff bbox `(0,346,189,388)` only, again status text.
- Candidate class-sweep log loads `CameraTiltUp.png`, `CameraTiltDown.png`,
  `CameraZoomIn.png` and `CameraZoomOut.png`, so the camera palette construction path runs.
- Conclusion: the user-reported missing bottom-right camera controls were not reproduced
  in File→New or Run on this build. No native GUI source was changed.

## Decision

Keep the candidate as a separate non-leased artifact. It improves static reference
agreement by 33 candidate sites with no new crash or feature regression in the completed
sweeps. Do not replace `run/RobloxQT.exe` or push until the owner authorizes integration.
