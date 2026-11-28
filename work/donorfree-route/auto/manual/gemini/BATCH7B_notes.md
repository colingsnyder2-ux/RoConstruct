# Batch 7B notes — 2008-06 second-pass recovery (member-function __thiscall)

All numbers produced locally with `python auto/manual/hdiff.py <addr>` from
`work/donorfree-route`. No `roc submit`, commit, push, or ledger edits.

## Summary table

| addr | best score | exact? | results.json path | own class/struct? | blocker |
|---|---:|---|---|---|---|
| `0054b520` | ~ (frame 0x64 vs 0x60) | No | `work/2008-06/native-check-runs/20261124-205209-39f00aa0/results.json` | Yes — file-local `Local_0054b520` | Member `this` home spill sits at `[ebp-0x68]` vs target `[ebp-0x64]`: MSVC member functions allocate an extra 4-byte `this`-copy slot, so frame is 0x64 not 0x60. Helper calls converted to `__thiscall` casts (no `xor edx,edx`) but frame offset remains. |
| `00543670` | ~ (frame 0x64 vs 0x60) | No | `work/2008-06/native-check-runs/20261124-205130-2979a88b/results.json` | Yes — `Local_00543670` | Same family frame/`this`-slot mismatch. |
| `00544780` | ~ (frame 0x64 vs 0x60) | No | `work/2008-06/native-check-runs/20261124-205137-980d4be6/results.json` | Yes — `Local_00544780` | Same family frame/`this`-slot mismatch. |
| `005500a0` | ~ (frame 0x64 vs 0x60) | No | `work/2008-06/native-check-runs/20261124-205142-872dd90d/results.json` | Yes — `Local_005500a0` | Same family frame/`this`-slot mismatch. |
| `0054e6b0` | 100% (IDENTICAL) | Yes | `work/2008-06/native-check-runs/20261124-205158-917003b5/results.json` | Yes — `Local_0054e6b0` | None. Entry converted to member `__thiscall`; 0-stack-arg helpers dropped dummy EDX; 1+-stack helpers called via `__thiscall` function-pointer casts. Frame 0x50 matches. |
| `0054f3f0` | 100% (IDENTICAL) | Yes | `work/2008-06/native-check-runs/20261124-205204-de2a9482/results.json` | Yes — `Local_0054f3f0` | None. Remapped from `0054e6b0` member version. |

## What worked

- **Member-function `__thiscall` entry**: converting `extern "C" __fastcall fn_<addr>(self, int unusedEdx, ...)` to a member `Local_<addr>::_Insert(...)`/`erase(...)` removes the dummy-EDX home spill and `xor edx,edx` at the entry, and (for `0054e6b0`) produces a byte-identical match including the `/GS` cookie EH prologue.
- **`__thiscall` casts for stack-arg helpers**: helpers declared `__fastcall` with a dummy EDX param were called through `((ret(__thiscall*)(...))fn_...)(...)`, eliminating the `xor edx,edx` before calls to `_Buynode`/`_Lrotate`/`_Rrotate`/`_Make_iter`.
- **0-stack-arg helpers**: dropped the dummy EDX parameter entirely (1-arg `__fastcall`), matching `__thiscall` 0-arg callees.
- **Propagation**: `0054f3f0` remapped 1:1 from the winning `0054e6b0` member version.

## Remaining blocker (4-way family)

The `0054b520` family still shows a single systematic difference: the `this` pointer home spill lands at `[ebp-0x68]` instead of the target's `[ebp-0x64]`, making the frame `0x64` vs `0x60`. MSVC member functions allocate an extra 4-byte slot for the implicit `this` (a copy distinct from the home spill), and `/Od` (via `#pragma optimize("", off)`) does not eliminate it. Free-`__fastcall` entries avoid the this-copy but reintroduce the `unusedEdx` home spill (also +4 bytes) plus `xor edx,edx` on helper calls. No allowed C++ form tested produced both the correct frame (`0x60`) and no EDX involvement. Specific instruction difference: `sub esp,0x60` vs `sub esp,0x64` and `mov [ebp-0x64],ecx` vs `mov [ebp-0x68],ecx` at the prologue, cascading all self-reloads.

## Notes

- Backups created: `bk_b7b_<addr>.cpp` for the five addresses whose prior backups were stale.
- Only the six assigned `AutoRecover_<addr>.cpp` files and new files under `gemini/` were touched.
- `005cdbf0` was not touched.