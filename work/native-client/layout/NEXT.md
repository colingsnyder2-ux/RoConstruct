# Layout cleanup: where to resume (2026-12-27)

Last clean gate: see the newest `n125xx` commit on layout/2008-06.

1. Dead code finders: `deaddata.py` (variables), `deadown.py` (functions), `unusedalias.py BATCH.json` (aliases nobody
   refers to, or whose name is now defined). Run unusedalias after assemble and before precheck.
2. A near miss on real classes with raw fields is often an inlining difference. Read fields through inline accessors:
   RenderScene::render went from 96 differing lines to 0 that way. Also check whether the shipped program calls an
   imported constructor that the stock header inlines (`native-headers/OgreRbxEntityImports`); a header in that folder must
   include the stock ones with angle brackets, because quotes find the neighbouring variants first.
   A fake `extern "C"` callee makes the compiler drop catch paths under /EHsc.
3. Parked near misses, with instruction differences left: Balancing::onComputeForce 8, applyFloorImpulse 6,
   PartByLocalCharacter::filterResult 6 (transparent head gives IGNORE_PRIM, otherwise STOP_TEST),
   MouseCommand::getDecal 32, BrickMap::insert 82, ExtentsExpress 6, RocketTurn 10, BodyGyroComputeBalance 36,
   CObjectBrowserOnSize 12, JointStageOnPrimitiveAdded 83, ICharacterSubjectStepGoalAndFocus 176, AdornRbxGfx::quad 42.
   RenderScene::render still uses a local `ref()` helper at seven reads whose real accessors are unknown.
4. ChatOutputOnEvent into ChatOutput is exact without the std-noinline-string-iterators folder, except
   `_String_const_iterator::operator+=` (0046cf40); the gate rejected it for one differing function.
5. After each clean gate: addrmap.py, targets.py, globals.py with the new tag.

`unitneed.py` lists what the link takes from each file; `whouses.py REGEX` lists who refers to a symbol.
