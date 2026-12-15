# Negative results, 2026-12-12 (post n55 gate, bdiff=5)

Rows left: processSelectionQueue 00426900, sparkle 00674790, OnGetExternal 0040fff0,
render3dAdorn 00641040, label2d 00573360.

## Toolchain / STL

- 2008-06 client is VS2008 RTM (cl 15.00.21022) per clients/clients.json; the build
  already selects tools/vc2008rtm with its own VC include (STL). SP1 was only tried
  as a compiler variant.
- `/D_SECURE_SCL=0` does not compile against the native headers
  (RbxEntity2008.h C2118). `/D_HAS_ITERATOR_DEBUGGING=0` compiles but sparkle stays 99.

## sparkle (best 99: spark_si/spark_sh14/spark_min/sp1_spark)

- A `/FAcs` listing maps the residual hunks: the `mov eax, sym` vs `mov eax, 4` pairs
  are relocation-display artifacts (source lines 196/204, masked equal by
  exact_match); the real residue is push scheduling around line 212
  (`visualEngine->sceneManager->getName() + "rbxsparkle"`), where the target
  interleaves `push lit` between `mov eax,[X]` and `add eax,4`.
- Permutations: `std::string(...) + "rbxsparkle"` 87, `.c_str() + std::string(...)` 47,
  named temporary does not compile. None beat 99.

## label2d (best 99)

- Nine new forms in the tracked TU (explicit float temporaries xy/yx, ctor-argument
  evaluation, assignment order, size-after-center, half-then-add, x re-derive):
  77-87, none above base 99. The x87 commutative mirror of center().x is
  compiler-canonicalized.

## render3dAdorn (93 from the tracked TU, 94 delivered)

- The delivered obj's hunk is a by-value CoordinateFrame temporary. A
  `G3D/GCamera.h` shadow returning `const CoordinateFrame&` is falsified: 65
  (sub esp 0x60 vs target 0x90). `camref` 85, `transfirst` 81, `camptr` 80.
- `/FAcs` mapping of the tracked-source build shows the remaining diff in the
  `Extents` default ctor (`low(inf), high(-inf)`) x87 load/store order.
  Init-list variants: body assignment 80, swapped init list 91 (= base),
  `inf() * -1.0f` 81, double-negation 81. None better.

## processSelectionQueue (best 64)

- Target frame 0x2c vs source 0x34: boost shared_ptr copy-assignment is not
  optimized to the pi-known-null path. `/FAcs` mapping confirms the residual is
  the shared_count assignment + lock bookkeeping.
- The `[esp+0x44]` slot identified in the target is the EH state variable
  (values 0/1/0/-1), not a source temporary; the 8-byte delta is EH frame
  bookkeeping from destructible temporaries. Target is 371 B; our variants are
  490-571 B (the optimized assignment path never appears).
- Shapes tried: copy-ctor then assign 52 (frame 0x3c), `instance = *begin();
  erase(begin());` without a named iterator 64 (best; frame 0x24), direct-init
  then assign 56 (0x34), swap 62 (0x34), queue reference 57 (0x2c), size()==0 53
  (0x2c). `reset(*it)` does not compile (VC9 reset takes no argument).
- Boost include-order: 1.34.1 64, 1.36.0 53 - no gain over the default 1.35.0.
- Full target disassembly shows the shape: `instance` is a loop-local shared_ptr
  assigned once; target emits `test pn / add_ref / store pn` with no
  compare/release because it proves the old pn is 0. Our builds always reload pn
  from the stack slot and emit the compare/release. The target's [esp+0x2c] is
  the cached `selectionQueue.end()` node, and [esp+0x14] is the loop counter.
  The proof is lost in our source even though the slot is not address-taken
  before the assignment; findNode's later by-reference use is the only escape.
  No source shape tried recovers the proof.
- Isolating the pop into a `__forceinline` helper (lock + begin/end check + copy-ctor + erase,
  returning the shared_ptr by value) scores 49, worse than noiter's 64 - inlining
  the helper does not preserve the target's structure.
- Placement-new reconstruction (`new (&instance) shared_ptr(*begin())`) 63,
  swap from a fresh copy 62, reference binding 57, copy/erase/assign/reset 56.
- EH-frame-slot experiments: frames measured across variants (target 0x2c):
  emptysize 0x2c/53, forloop 0x2c/57, copythenerase 0x2c/56, placement 0x2c/63
  (441 B, closest to the target's 371 B), swapfresh 0x2c/62, helper_ret 0x2c/49,
  refbind 0x34/57, noiter 0x24/64. The frame is therefore not the discriminator -
  many shapes reach 0x2c - while the fully optimized shared_count assignment
  (target 371 B) remains out of reach; the closest is 441 B.
- Explicit-unlock shapes (lock first, instance declared after it, `lock.unlock()`
  before findNode): 45-58, worse than noiter's 64.
- Donor binaries: the same function exists in analyzed donors but with no names,
  so it was located by body sweep. 2009-06 00421530 (473 B, 60) and 2007-08
  00423d00 (357 B, 66) both compile the SHORT shared_count path
  (`mov pn / test / add_ref / store pn`) - 2007-08 with VS2005 and 2009-06 with
  VS2008 SP1. Compiling our best source with the SP1 toolchain gives the same
  64/57 as RTM, so the compiler is not the discriminator; the donor source
  differs from ours in a way the disassembly alone does not reveal.
  2009-12's exe is not present locally so it cannot be swept.

## OnGetExternal (93 from the tracked TU)

- Diff is register allocation around
  `object->isIDE = dynamic_cast<CIDEBrowserView*>(this) ? VARIANT_TRUE : VARIANT_FALSE; external = object;`
  (target keeps `object` in eax and uses `lea edi,[eax+0x14]`; ours reloads it twice).
  Statement permutations: swap 62, if/else 85, `!= 0` bool cast 92 - all below 93.

## sparkle donor alignment (2009-06 00701330)

- The donor's string-concat sequence shows push <literal>; add eax, 4; push eax,
  i.e. the target's order, while our RTM compiles emit dd eax, 4 before the
  push. The donor is VS2008 SP1. Compiling the best source (spark_min) with the
  SP1 toolchain scores 77, worse than RTM's 99 - so the target's order is a
  source-shape effect on RTM, not a toolchain effect, and no shape found
  reproduces it.

## Lock-scope restructuring (final axis)

Every arrangement that keeps instance live across do_lock was compiled: instance
before an inner lock scope (current source, 57), explicit unlock before findNode
(45-58), lock first then instance (45), helper pop (49). The best remains noiter
at 64. The compiler never keeps pn in a callee-saved register across do_lock, so
the target's short shared_count path is not reachable from source on this
compiler.
