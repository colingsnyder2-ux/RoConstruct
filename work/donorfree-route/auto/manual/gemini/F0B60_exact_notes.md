# 004f0b60 — byte-exact result (2026-11-24)

## Result
`python auto/manual/hdiff.py 004f0b60` prints:
```
exact 1/1 []   /   candidate @fn_004f0b60@12 90 bytes: IDENTICAL (relocs masked)
```
- results: `work/2008-06/native-check-runs/20261124-210802-3f026c18/results.json`
- postaudit: `fake_names=[] own_class=True forbidden=[] hardcoded=[]`, `DEF={'@fn_004f0b60@12': True}`, `target=('@fn_004f0b60@12','exact',100.0)`
- `own_class=True` (file-local `HideGuard` struct) -> excluded from the clean external ledger, same category as the 23 existing struct-based exacts. Still a real byte-exact match.

## Source
`rebuild/2008-06/native-classes/AutoRecover_004f0b60.cpp` (backup `gemini/best_004f0b60_v9.cpp`).
Key mechanism: RAII guard keeps the `/EHs` EH prologue; the guard destructor stores the base
vtable into the delay slot between `test byte [esp+0x18],1` and `je`. Declaring
`void operator delete(void*) throw();` (nothrow) suppresses the extra EH-state `-1` reset that
`::operator delete` from `<new>` would otherwise emit, yielding the target's exact 90 bytes.
Global vtable externs `g_0826fec` / `g_0826e94`, callee `fn_004f0840`.

## Rejected variants (all worse)
- whole-function guard + explicit store (v7): 91.11% (store at epilogue, not delay slot)
- inner-scope guard with default `::operator delete`: 91.49% (extra `mov [esp+0x10],0xffffffff`)
- empty guard destructor: removed EH prologue entirely (42 bytes)
- `/EHsc`: removed EH prologue entirely (42 bytes)
- flags-in-guard / pointer-to-flags: used EBX + state reset (108 bytes)
- `__try` / `__except`: EBP frame, 112-144 bytes
- placement-new explicit dtor: no EH prologue (52 bytes)
