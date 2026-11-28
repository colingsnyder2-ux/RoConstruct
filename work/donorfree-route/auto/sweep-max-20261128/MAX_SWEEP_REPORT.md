# Direct-clone max variants — 2026-11-28

## Safe variant (preferred for runtime verification)

Variant: `work/donorfree-route/run/RobloxQTSweepMax2.exe`
SHA-256: `5cd29fe1632d3e32084876eaafcc4148f3366a8c4e6bd181742ead4a16dbe9cd`
Source: `RobloxQTSweep.exe` with 302 additional direct calls retargeted.

`clone-safety.json` checked each byte-identical clone target for relative transfers.
Seven of eight groups only transfer inside their own cloned span. The group
`004789e0` has a relative transfer to `0060ab40` (outside its 25-byte span) and was
excluded. Exact groups are in `../direct-clone-sweep-safe-manifest.json`;
`../sweep-max2-20261128/byte-verification.json` confirms all 302 sites.

## Unsafe superset (static only, do not ship)

Variant: `run/RobloxQTSweepMax.exe`, SHA-256
`a29214e46cf21070783060c7d00d1495f690fd3d7d341878f231fc35ace1a886`.
It patches all 303 clone sites including the `004789e0` group. It scores one point
better statically, but the external relative transfer makes that one site unsafe.

## Static results

| Measure | Baseline | 33-site sweep | Unsafe max | Safe max |
|---|---:|---:|---:|---:|
| Direct-call candidate matches | 41,946 | 41,955 | 42,258 | **42,257** |
| Direct-call candidate differences | 677 | 668 | 365 | **366** |
| Direct groups with different target | 677 | 668 | 365 | **366** |
| Direct groups where target bytes match | 303 | 304 | 1 | **2** |
| Import call sites same | 17,914 | 17,937 | 17,937 | 17,937 |
| Import call differences | 24 | 1 | 1 | 1 |
| Import data refs same | 1,895 | 1,896 | 1,896 | 1,896 |
| Import data differences | 1 | 0 | 0 | 0 |
| Calls to address zero | 3 | 3 | 3 | 3 |

Safe max relative to baseline: **+311 direct matches / -311 direct differences**.
Safe max relative to the 33-site sweep: **+302 / -302**.

Caveat: candidate identities and function extents are still inferred. Runtime verification
is required before either max variant can replace the main build.
