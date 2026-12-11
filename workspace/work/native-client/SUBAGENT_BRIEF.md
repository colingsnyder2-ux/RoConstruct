# Native-recovery subagent brief (read once; keep your tool output small)

Repo `C:\Users\colin\RoConstruct` (Windows; Bash tool = Unix syntax). Task = recover exe functions natively for the 2008-06 client,
byte-exact if possible. Rules: no commit/push, no `__emit`, mark inferred items `// INFERRED: <evidence>`, never edit existing files or
read-only core headers (`rebuild/2008-06/native-headers/**`): copy the header to `rebuild/2008-06/native-headers/_scratch_<yourtag>/<same relative path>`
and put `/I{headers}/_scratch_<yourtag>` FIRST among the `/I` flags of your source's first line `// native-flags:`. Write ONLY new files in
`rebuild/2008-06/native-classes/`. Never run `compile_native_sources.py`, never use `--register`/`--census`, never touch
`one-build-native-sources.txt` (the owner does). CPU: 20 cores, up to 3 compiles at a time (batch many -c per check).

## Speed: add `--fast` to every `rc.py check|variants` call (resident daemon, ~1.5 s saved per call, verified identical status/bytes; falls back by itself). Never use `--pch` (preview only, can show phantom `different`).

## Fast loop (3 commands)
1. `python work/native-client/fn_dossier.py ADDR [ADDR..]` -> names, size, existing native sources, mined analog, donor files, condensed asm (bounded;
   `--asm-lines N`). Do this FIRST; usually the body already exists as a guarded/unregistered draft or a donor function.
2. `python work/native-client/rc.py check SRC -c ADDR 'MANGLED' [-c ADDR2 'MANGLED2']` : compile + compare. Prints `exact|different|missing|failed`;
   `failed` lists compile errors; `missing` = the symbol is not DEFINED in the object (wrong spelling, guarded body, or only referenced): the
   object's actual symbols are in `work/2008-06/native-check-runs/<run>/unit-000/candidate.obj`. Add `--no-diff` when you only need the status line.
3. `python work/native-client/rc.py variants SRC -c ADDR 'MANGLED' v.json` : v.json = `[{"name":"a","replace":[["old text","new text"]]}, ...]`, tries
   all spellings against ONE shared compile (cheap: batch 4-8 ideas per call; `replace` may also edit the native-flags line).

## Extra tools (use them, they save tool calls)
- `python work/native-client/autovariants.py SRC -c ADDR 'SYM' [--pairs]` : mechanical spelling sweep (flags /Ob0|/Ob1, min/max swap, `!= NULL`, ++i/i++, `+=` vs `x = x + y`, `&&` swap, decl swap) against one compile; prints exact hits and writes SRC.auto.cpp. Run it BEFORE hand-trying variants.
- `python work/native-client/donor_draft.py Class::method ADDR 'SYM'` : extracts the 2007 donor body, drafts `DonorDraft_<ADDR>.cpp`, compiles, prints status + first errors (then add scratch-header decls).
- `python work/native-client/families.py [N]` (owner): reached real functions grouped into agent-sized batches. The dossier prints a difficulty tag (EASY/MEDIUM/HARD) so the owner can pick the model.

## BIGGEST SHORTCUT: server-exact mined units
If the dossier prints `SERVER-EXACT UNIT: tools/rbxgs/...cpp`, that unit is a byte-exact (server-verified) compile of this function with unit-local class stubs. Copy it to a new native-classes file with first line
`// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App` (use the unit's own `roc-flags`/`roc-cl` line if different; for `GLG3Dcpp/...` units use the matching tools/rbxgs dir), put the word STOPGAP in its header comment, then `rc.py check COPY --fast -c ADDR 'SYMBOL'`. The compiled symbol uses the UNIT's local class names (e.g. `??0WorkspaceStatsNative@RBX@@QAE@...` for the exe's WorkspaceStatsItem ctor): list the object's defined symbols (`python work/native-client/coffsyms.py <run>/unit-000/candidate.obj def`) and try the one that matches the function; same address/ABI is enough, the owner adds an alias. This turned a 2431 B function into a one-compile exact (WorkspaceStatsItem ctor).

## Codegen levers that worked here (try before inventing)
named locals / argument order; `std::min(b,a)` order; component-wise `.x +=` vs vector `+=`; single `bool result` merge; `__declspec(noinline|noalias|novtable)`;
`/Ob0` + never-called function to force an out-of-line template-member instance; a switch instead of `!=`; open-coding an inline helper; `throw()` on a
callee declaration (removes EH-state stores); extra call sites bias /Ob2 inlining; for `Class::member` null tests `this ? x : NULL`. If the diff
is only register allocation or a 1-3 byte EH store after ~8 variants, STOP: mark the file `// NOT BYTE-EXACT <size>` and report.

## Pitfalls
- ICF: one exe address has several names (ctor spellings QAE/AAE, Class A vs B): check the name list in the dossier; any one spelling is fine, say which you compiled.
- Member-template ctors (PropDescriptor/RefPropDescriptor) never appear from explicit class instantiation: construct one in a never-called function with `/Ob0`.
- `#ifdef *_PENDING` bodies in old drafts usually just need a scratch-header declaration.
- A concurrent-edit compile error ("inputs changed during compile") is transient: rerun.

## Sidecar rows file (REQUIRED, makes registration automatic)
For every source you create, write `<same name>.rows` next to it (rebuild/2008-06/native-classes/): one line per verified row (APPEND with >>, never overwrite; other workers write the same files) `ADDR=MANGLED` (exact) or
`ADDR=MANGLED NEAR <size>` (near miss). The owner's `harvest_rows.py` registers/censuses from these; rows you do not list are ignored.

## Queue protocol (when given a queue file `out/queue-N.txt`, lines `ADDR full-mangled-name`)
Triage all rows with the dossier (`--asm-lines 0`): skip library (MFC/ATL/CRT/std/boost internals); FIRST `rc.py check` rows that already have a native
source (batch per source, multi `-c`) and write their `.rows` sidecar; then EASY rows (<=120 B, no EH, batch many per file); then MEDIUM ascending.
Run `autovariants.py` on every near miss before hand-trying. Keep going through the whole queue within ~300k tokens; do not stop at the first success.

## Report format (<= 10 lines, plain text)
per function: `ADDR name: exact | near miss (size X vs Y, first divergence ..) | blocked (why)`, then created file paths and the compiled symbol spellings.

## 1:1 limits (12-07)
- Never stub vendor/library classes (boost, STL, MFC, XTP, G3D, Ogre) with an inferred layout: include the real headers (tools/rbxgs/Client/boost_1_34_1, tools/libs/...). A byte-exact result built on stub vendor classes is not shipped.
- No `volatile`, dummy locals or other constructs added only to steer codegen. Report "not exact" instead.

## Before writing a missing function (12-07 audit)
- Check `rounds/rootcall.tsv` (python link/rootcall.py): if its caller is "not in ours", an exact obj links NOTHING
  (/OPT:REF). Work on the caller (or report its bounds) instead. 12-07: 7 exacts written for unlinked callers.
- Check `rounds/shadow.tsv` (python link/shadow.py): a native .rows exact that is "linked but not exact" only needs the
  native obj ahead of the winning obj (link/shadowins.py, link/shadowtry.sh), no new source.
- Missing-placeholder sizes in missroots.tsv are instruction counts of a registry bounds fragment, not bytes.
- Report <= 15 lines: addr, symbol, file, exact/near, integration action. No narrative.

## Proof and layout units (12-07b audit)
- Final exactness check = `python link/exactof.py GATE ADDR=SYMBOL` (on a linked exe). rc.py --fast masks relocations:
  a jump-table/case-order difference passed it (Surfaces 005eca30).
- Run `python link/bodyfind.py` before assigning low-similarity rows: 18 of 46 rows <=0.6 were label/fold cases, not code.
- Layout units (rebuild/2008-06/layout) are a pinned export: never edit them or layout-overlay. Edit the native-classes
  source the unit is exported from; the owner rebuilds via `link/layoutobj.sh TAG FILTER`.

## 12-07c audit rules
- Every obj in a swaps/objs/inserts file must be built from a source file that stays in the repo. Never link a throwaway obj whose source you delete (12-07 dsfix2 isEnabled shim: rejected).
- If the fix needs a layout unit re-export or a read-only core header edit, stop: report "owner: <header/unit> <exact change>" in one line. Do not work around it.
- Data scan: `python link/datascan.py` (~40 s) then `python link/dsgroup.py` groups reloc rows by target. datascan.tsv columns: our sym, our obj, ORIG va, size, status, OUR va.
- layoutobj.sh FILTER is app/... or win/... (a client/ prefix is stripped now).
- Scan objs for symbol bytes with a filter in the script itself (print only matches you need). Never print a per-obj listing.

## 12-07d audit rules
- Never overwrite shared tables (rounds/bodyfind.tsv, rounds/shadow.tsv, rounds/datascan.tsv): write your runs to rounds/<tag>-*.tsv (SHADOW_OUT etc.).
- Report <= 8 lines: EXACT addrs, proposal file, quick line, owner one-liners, parked as `reason: addr addr ...` on one line per reason.
- Do not leave background jobs running when you report.
- Candidate obj stem must equal its native-classes source stem (gatesrc.sh commits sources by stem).

## 12-07e audit rules (3 rejected proposals this hour)
- quick.sh "rows new" (flappers already filtered) must be EMPTY. Any new row = proposal rejected; find which COMDAT your obj now wins (12-07 mro: XTPImageManager_fr broke 4 CDllIsolationWrapper rows).
- Never copy a tools/rbxgs server-exact unit that has stub/stand-in classes or a `volatile` steer (12-07 OnReceive rejected).
- Never add a helper function/use whose only job is forcing an instantiation or inline under other flags (12-07 GetModuleHandle /Ob0 shim rejected).
- Before reporting a fix, run `bash link/bdcmp.sh <canon-gate> <your-quick-tag>`: it prints rows gone/new excluding flappers.

## 12-07f audit rules
- Header/native fix loop: `bash link/nativeswap.sh TAG SRC.cpp` (or `link/layoutobj.sh TAG win/X.cpp`, no `app/` for win units), then `bash link/qd.sh TAG` (quick + data scan + non-exact delta). Data scan output for a candidate is rounds/datascan-TAG.tsv.
- Layout units read native-headers directly (work/layout-stage/overlay is empty): a header-only RTTI/base fix needs no re-export, only the layout unit rebuild. Source (.cpp) edits reach a layout unit only when it is single-source (evidence "source"); merged units keep the snapshot text = owner re-export.
- Chain gates in ONE run_in_background call (`bash try.sh a ...; bash try.sh b ...`); no pgrep in Git Bash, no hand-made waiters.
- 12-07g: layoutobj.sh prints a defined-symbol diff vs canonical (link/coffsyms.py); any only-new symbol from a merged unit is a stand-in piece canonical never had: cut it before quick. Never grep -r under work/ or out/.
- 12-07g: link/dupclass.py GATE classifies link duplicates (same/diff/lib) -> rounds/dupclass-GATE.tsv; b2: 939 same, 387 diff, 192 lib.

## 12-07h unresolved triage (script, seconds)
`python work/native-client/link/refby.py GATE [OBJ..]` -> rounds/unrtriage-GATE.tsv: kind sym obj callee_orig caller_orig callers.
Y = registry name, A = placeholder of a real original address (fn_/sub_/Local_ADDR), N = absent.
caller N: donor-only caller, cut it (1:1-safe). caller Y/A: caller body is wrong (signature/inlining), recover the caller exactly. Run this BEFORE any name search.
- 12-07 s4d: dropping a donor stage obj (e.g. 004ad8b0) does NOT remove its bad callers: the same donor member comes back from
  pre5961_pre5871_unplaced.lib to satisfy shared std/IPipelined/RTTI symbols. Fix = native units for every symbol that pulls the
  member (find the pull chain first), not a dropline. 005e92b0/004908a0 overlap existing native units
  (AppUnit564_2008Selection, AppUnit614BoxSelect, AppUnit54C_2008RunService): check link order/winner before new code.
- 12-07: never `find .` over the repo (s4b left one running 10+ min). Locate an obj via canonical.rsp grep; a .cpp via rebuild/2008-06/native-classes/NAME.cpp or src/2008-06/ADDR.cpp.
- 12-07: generic bodydiff lanes (bd0/bd2/bd3, 57 rows) fixed 0: the p4 tail is parked x87/regalloc/EH-state near misses.
  Spawn only lanes with a concrete lead (header shape, registry/bounds error, flag evidence). Leads found: G3D kProd zero-init,
  Http::~Http noinline, fake split 0060285d, 0048dba0 wrong registry name (body releases a shared_ptr), hidden-return-ptr load
  order in 00427310 + 00430bf0 (same pattern, flag/shape lead?).
  More leads (bd4): 006ba1c0/006ba410 CComCtlWrapper _ImageList_* need /GS SEH4 but live in /GS- XTPDockingPaneManager TU (split TU?); nativeswap refuses stem mismatch R2_RunServiceDescriptor vs canonical _HB obj (hand swap in rounds-bd4-swaps.txt).
- 12-07: refresh_one.sh now rebuilds when its cached prove obj is older than the source or any native header (bd1 linked stale code after a header edit).
- 12-07 audit: before reporting, kill your background jobs (bd1 re-sent its report 4x). Delete rc.py `_tmp_rc_*.cpp` leftovers in native-classes
  (they pollute includer greps). Header edits: rebuild EVERY includer (grep -l in native-classes), never hand-copy objs.
  Behaviour check for any header/semantic change: `SMOKE=1 bash work/native-client/link/qd.sh TAG` (crossroads play solo, 12 s).
- 12-07 g3d lane: global empty `Vector3::Vector3() {}` REJECTED (breaks exact 00617ff0/00618160 + PartInstance/RunDragger/ArrowToolBase).
  The original's Matrix3*Vector3 builds an uninitialised temp; next try is a Matrix3-only no-init path, unproven. Gyro rows stay parked.
- 12-07 donor freshness: tools/rbxgs pinned 42406f1 (11-07); upstream origin/master ad6ca5c (11-24) has 6 newer commits (Replicator
  readInstanceDelete/removeFromPending*/sendPhysicsData/onDescendentRemoving, Running::updateGoals, Constants/Extents, Lua bridge, KernelInput).
  Fetched (not checked out): read with `git -C tools/rbxgs show origin/master:Client/<path>` as recovery reference; never move tools/ by hand.
  openrbx upstream rewrote history (C++23, no boost, Qt): useless as a 2008 donor; keep pinned 4083cfd3.
- 12-07 audit: layoutbatch.sh = one parallel compile_layout --filter 'a|b|c' (was serial layoutobj per unit).

## 12-07 late: fresh/ and __LINE__ hazards
- canonical.rsp links ~136 objs straight from out/one-build/fresh/. refresh_one.sh now writes out/one-build/fresh/next/STEM.obj for those (nativeswap picks it up); never copy objs into fresh/ by hand.
- Cutting/adding lines in a unit with asserts shifts __LINE__ immediates in later functions (G3DRenderDevice: 4 rows). nativededup.py pads cuts with blank lines; do the same in hand cuts. If the loser is the original's home file (asserts match its line numbers), cut the OTHER copy instead.
- 12-07 audit: edit files containing backslashes/CRLF via a small .py script file (or the Edit tool), never inline heredoc python (escapes get mangled). Merge lane rounds with `bash work/native-client/link/mergeround.sh OUT lane1 lane2 ...`.
- 12-07: cutting a duplicate out-of-line def the loser TU INLINES (e.g. ChildAdded ctor in Notifier::raise) changes the loser's code; quick 'rows new' catches it - revert that unit. Gates do not block bdiff growth: always compare rows new before gating.

## 12-07 hourly audit notes
- Dup count = `grep -c LNK4006 out/one-build/link/TAG.link.log` (no LNK2005 under /FORCE). Rows are in rounds/dupclass-GATE-strict.tsv.
- Known flappers live in link/rounds/flappers.txt (quick.sh filters them; 006a16be added 12-07). Don't spend calls on a row listed there.
- Never overwrite objs that canonical.rsp links in place: write to out/one-build/native-sources/cand/TAG/ and list swaps in rounds-TAG-swaps.txt, so the gate decides.
- A lead that fails 2 proof attempts: stop, record why in the report (<=12 lines), don't keep probing.
- Gate (lead only): `bash link/gaterun.sh TAG "msg"` = try.sh + verdict + gatesrc. Never name a script gate.sh (try.sh runs link/gate.sh).
- 12-07 audit 2: no `grep -P` (Git Bash locale error -> unfiltered dumps); no sed with Windows paths in the replacement (`\U` uppercases) - use python. Round files: absolute TO paths (gate precheck rejects `out/...`). Data status diff: `python link/datadiff.py GATE TAG`.
- Don't run links/lld/compiles while a gate runs (probe is timing-sensitive).
