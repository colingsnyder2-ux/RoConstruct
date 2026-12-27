# Layout cleanup: where to resume (2026-12-27)

Last clean gate: n12490c.

1. Dead stand-in variables: `python deaddata.py OUT FILE...` (paths without `.cpp`). First run on
   GlobalsNameConstantsAndStatics drops 252 names (425 to 85 lines); GlobalsRegistryAndCaches becomes empty and can be
   deleted. Not gated yet. FactoryProductCreatorsNames is reported BAD: leave it alone.
   Then assemble, precheck and gate as in GRIND.md.
2. `app/humanoid/FallingDown.cpp` looks redundant: MovingNoPhysicsBase.cpp already emits `??_GDead`. Run precheck first.
3. Parked near misses, with instruction differences left: Balancing::onComputeForce 8, applyFloorImpulse 6,
   PartByLocalCharacter::filterResult 6 (transparent head gives IGNORE_PRIM, otherwise STOP_TEST),
   MouseCommand::getDecal 32, BrickMap::insert 102, ExtentsExpress 6.
4. ChatOutputOnEvent into ChatOutput is exact without the std-noinline-string-iterators folder, except
   `_String_const_iterator::operator+=` (0046cf40); the gate rejected it for one differing function.
5. After each clean gate: addrmap.py, targets.py, globals.py with the new tag.

`unitneed.py` lists what the link takes from each file; `whouses.py REGEX` lists who refers to a symbol.
