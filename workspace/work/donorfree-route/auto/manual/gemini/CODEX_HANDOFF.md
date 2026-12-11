# AutoRecover proof handoff

Five isolated MSVC 2008 probes matched the 2008-06 target bodies after relocation masking. The recorded checks include source hashes, COFF definitions and source audits in [CODEX_MATCH_PROOFS.json](CODEX_MATCH_PROOFS.json). The checker selected each native symbol explicitly. The address-named `hdiff.py` workflow cannot recognize those symbols with the current address map. These probes establish masked body equality. Provider selection, call and relocation identity, and runtime behavior need separate verification.

| Address | Result | Source or next check |
| --- | --- | --- |
| `004f0b60` | Existing exact, 90/90 bytes | The on-disk source hash matches `20261124-210804-a319d09b/results.json`. Post-audit confirmed `DEF=True`, `fake_names=[]`, and `own_class=True`. Add it to the report's helper-struct category during owner review. |
| `00540240` | Exact, 189/189 bytes | [Member draft](best_00540240_codex_member.cpp). The address-named variant reached 89.238845%. Its remaining instruction was the dummy EDX spill. A member entry and genuine thiscall-shaped calls reproduce the full body. `own_class=True`. |
| `005c3ab0` | Exact, 202/202 bytes | `RBX::ObjectValue::ObjectValue()`. The constructor body is already in `AppUnit634_2008Value.cpp`. The isolated probe compiles against `v8datamodel/Value.h`. Check the existing provider before proposing another definition. |
| `0061f730` | Exact, 172/172 bytes | Explicit `boost::any_cast<boost::shared_ptr<RBX::Instance> >(const boost::any&)` instantiation with the native type identity. Returning the output pointer from the address-named approximation regressed to 66.666667%. |
| `005e0c20` | Exact, 1244/1244 bytes | Explicit `boost::date_time::str_from_delimited_time_duration` instantiation for `boost::posix_time::time_duration` and `char` with `/fp:fast`. Check the existing `Lighting2008.cpp` provider before proposing another definition. |
| `00595840` | Exact, 482/482 bytes | `boost::signals::detail::slot_base::create_connection()` from the existing `Boostslot.cpp`. Its real slot and connection types provide the missing cleanup states. The packet's inferred 8 allocator arguments and 3 reset arguments conflict with the pushes and stack correction in its own target disassembly. |
| `0049d480` | Analog matches after masking, strict check failed | The cached analog was 418/418 bytes with two missing object relocations. Its two hardcoded executable pointers are visible in the cached source. Replace them with symbolic references and recheck the authentic member ABI before counting it. |
| `0053fa50` | Isolated address-named variant at 53.061224% | Replacing dummy-EDX callee calls improved on 40.648379%. The target also needs the tail's RAII handle and by-value argument stated in the packet. |
| `0057ad70` | Verification pending | The cached donor unit fails on duplicate `IDataState`. The standalone draft uses the native DataModel and RunService headers. Its short compile timed out. |
| `005d8540` | Verification pending | The cached donor unit fails on access checks. [Draft](visit_descendents_005d8540.cpp) instantiates the native `Instance::visitDescendents` member for the Boost.Bind type identified by the humanoid recorder. |

The existing ledger already contains `004ab7f0`, `0050f2e0`, `005b23f0`, and `005b2bb0`. The first two were re-audited as exact with external definitions. The shared sources, report, and ledger were preserved. The lease endpoint refused this session's connection, so all variants and backups are isolated here.

The parked Render member proofs, Render frame-size family, `005cdbf0` EH COMDAT and `007a8290` register ABI remain as documented in the existing batch notes.

The full diagnostic manifest is [CODEX_NATIVE_CHECKS.json](CODEX_NATIVE_CHECKS.json). Wake-run could not create its job record in `~/.codex/wake-runs`, so the full diagnostic run did not start. The isolated proof results recorded above were produced by short single-file MSVC probes.
