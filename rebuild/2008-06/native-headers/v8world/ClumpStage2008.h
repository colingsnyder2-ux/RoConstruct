#pragma once
// 2008-06 native RBX::ClumpStage (inactive). Non-colliding path: the donor v8world/ClumpStage.h declares a much larger
// 2009-era class and is included by the donor v8world/World.h. A unit must not include both.
// Layout read from the 2008-06 binary:
//   size     0x30: JointStage(this, world) 00668470 news a ClumpStage with 0x30 bytes before calling 0064cfd0.
//   ctor     0064cfd0: downstream = new(0x78) TreeStage(this, world) 00669870, upstream +0x4, downstream +0x8,
//            world +0xc, vftable 0084b14c, then the std::set<T*> constructor 0064b2a0 at +0x10.
//   dtor     0064cf50: vftable store, std::set<T*> destructor 0064b230 at +0x10, then the IStage body deletes the
//            downstream stage through its slot 0.
//   onPrimitiveAdded 0064cae0 / onPrimitiveAddedAnchor 0064cc40 / onPrimitiveRemovedAnchor 0064ccf0: putInStage the
//            primitive, forward to TreeStage::onPrimitiveAdded 00668d30 (or look up the joint with getJoint 0064ca60
//            for Joint type 9 / 5), then build a 0x88-byte Joint subclass (Joint ctor 006455c0, vftables 0084b0cc /
//            0084b10c) and push it through the downstream's slot 4 (onEdgeAdded). Not built: needs those Joint
//            subclass declarations.
#include <set>
#include "v8world/IWorldStage.h"
#include "AppUnit658/Edge.h"
#include "AppUnit668/TreeStage.h"

namespace RBX
{
	class Primitive;
	class World;

	class ClumpStage : public IWorldStage
	{
	private:
		std::set<Edge*> set10;                       // +0x10 INFERRED: only the pointer-set shape is proven (constructor/destructor are the shared pointer-set bodies); the insert 005e8c40 / erase 005e9f60 calls in onEdgeAdded 0064cec0 / onEdgeRemoving 0064cf10 store the Edge* argument itself (mov [local], esi; lea arg, &local), so the value type is Edge* (or a derived pointer of identical bits)

	public:
		ClumpStage(IStage* upstream, World* world); // 0064cfd0
		~ClumpStage();                              // 0064cf50

		virtual StageType getStageType();           // slot 1 (CLUMP_STAGE, folded constant)
		virtual void onEdgeAdded(Edge* e);          // slot 4 (0064cec0)
		virtual void onEdgeRemoving(Edge* e);       // slot 5 (0064cf10)

		// 0064cc40 ?onPrimitiveAddedAnchor@ClumpStage@RBX@@QAEXPAVPrimitive@2@@Z / 0064ccf0
		// ?onPrimitiveRemovedAnchor@ClumpStage@RBX@@QAEXPAVPrimitive@2@@Z (registry; callers World 005e94a0 / 005e94e0).
		void onPrimitiveAddedAnchor(Primitive* p);
		void onPrimitiveRemovedAnchor(Primitive* p);
		// 0064cae0 (registry placeholder func_0064cae0; thiscall, `ret 4`, ebx = this): JointStage::onPrimitiveAdded
		// 006685e2 calls it with ecx = downstream (+0x8) and the primitive pushed. Body in ClumpStage2008.cpp.
		void onPrimitiveAdded(Primitive* p);         // 0064cae0
		// 0064cbf0 (registry placeholder func_0064cbf0; thiscall, `ret 4`, edi = this, ebx = the pushed primitive):
		// JointStage::onPrimitiveRemoving 00668850 calls it with ecx = downstream (+0x8). Body in ClumpStage2008.cpp.
		void onPrimitiveRemoving(Primitive* p);      // 0064cbf0
		// 0064ce40 (registry placeholder; thiscall, `ret 4`; only caller World::step 005ea137 on the stage of type 2):
		// walks set10 (+0x10) and calls Joint slot 14 stepUi (vtable +0x38) on each element. Donor name (2009-era
		// v8world/ClumpStage.h stepUi(int uiStepId)). Body in ClumpStage2008.cpp.
		void stepUi(int uiStepId);                   // 0064ce40
		// 0064cad0 (8 bytes, `mov ecx, [ecx + 8]; jmp 00669410`; only caller World::update 005e9520): the downstream
		// TreeStage::process. INFERRED name: donor World::update calls the stage's process.
		void process();                              // 0064cad0
		// 0064cda0 (`ret 4`; only caller World::onPrimitiveCanSleepChanged 005e9460): downstream process, then
		// the primitive's assembly canSleep is re-read around Assembly::onPrimitiveCanSleepChanged 005e6530; a change wakes the
		// assembly through the SleepStage (SleepStage::onWakeUpRequest 0064b890, recursive = false). INFERRED name:
		// donor World.cpp order (World::onPrimitiveCanSleepChanged).
		void onPrimitiveCanSleepChanged(Primitive* p);   // 0064cda0
	};
}
