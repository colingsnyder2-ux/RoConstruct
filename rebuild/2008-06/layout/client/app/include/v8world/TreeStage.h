// TreeStage.h
// Declares TreeStage.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <set>
#include "v8world/IWorldStage.h"

struct NativeAppUnit668Layout;

namespace RBX
{
	class Assembly;
	class Edge;
	class Joint;
	class Primitive;
	class World;

	class TreeStage : public IWorldStage
	{
		friend struct ::NativeAppUnit668Layout; // tests/record_native_app_unit668.py offset probes

	private:
		int maxTreeDepth;                       // +0x10
		bool dirty;                             // +0x14
		std::set<Primitive*> set18;             // +0x18 (only the pointer-set shape is proven)
		std::set<Assembly*> assemblies;         // +0x38
		std::set<Edge*> edges;                  // +0x58

		void dirtyAssembly(Assembly* a)         // inline: the insert argument is the helper's own parameter copy,
		{                                       // stored only after the NULL test in 00669240 / 006691e0
			assemblies.insert(a);
			dirty = true;
		}
		void dirtyAssemblies(Joint* j);         // 00669240

	public:
		TreeStage(IStage* upstream, World* world);          // 00669870 (needs a 2008 AssemblyStage: not built)
		~TreeStage();                                       // 00669390

		virtual StageType getStageType();                   // slot 1 (005e2790; not built, see the recorder)
#ifdef NATIVE_KERNEL_STAGE_NUMBERING
		// slot 2 takes four arguments in 2008 (Kernel::stepWorld 005fb3f0 `ret 0x10`; kernel-stages v8kernel/IStage.h)
		virtual void stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest);   // slot 2 (00669780)
#else
		virtual void stepWorld(int worldStepId, int uiStepId, bool throttling);   // slot 2 (00669780)
#endif
		virtual void onEdgeAdded(Edge* e);                  // slot 4 (00669c00; not built)
		virtual void onEdgeRemoving(Edge* e);               // slot 5 (00669c70; not built)
		virtual int getMetric(MetricType metricType);       // slot 6 (00669030)

		void process();                                     // 00669410 (not built)
		void onPrimitiveAdded(Primitive* p);                // 00668d30 (ClumpStage::onPrimitiveAdded 0064cb0d)
		void onPrimitiveRemoving(Primitive* p);             // 00668d40 (ClumpStage 0064cc11)
		// Helpers read from the 2008 binary; names are INFERRED (registry has no names for them).
		Primitive* ascend(int side, Primitive* p, Joint*& lightest, int& lightestSide);   // INFERRED: 00668ea0 (follows p's top joint)
		void reconcile(Primitive* left, Primitive* right, int leftDepth, int rightDepth, Joint*& lightest, int& lightestSide);   // INFERRED: 00669090
		void ascendToCommonAncestor(Primitive* left, Primitive* right, int leftDepth, int rightDepth, void* context0, void* context1); // 00669090
		void collectTopJoints(Primitive* p, std::set<Primitive*>* out);   // INFERRED: 00669150
		static Primitive* getTopPrimitive(Joint* j);       // INFERRED: 005e7490 (cdecl, Joint*; picks prim0 or prim1 by their +0xa0 owner's +0x14)
		void addJointEdge(Joint* j);                        // INFERRED: 00669b60
		void replaceLightest(Joint* oldJoint, Joint* newJoint, Primitive* p);   // INFERRED: 00669940
		void addPendingEdge(Edge* e);                       // INFERRED: 00669340 (needs Edge::inEdgeList accessor, see proposals)
		void processEdge(Edge* e, Primitive* from);         // INFERRED: 00669560
		Assembly* createAssembly(Primitive* p);             // INFERRED: 00668cd0 (new(0x78) Clump(p) 005e6cf0; thiscall, `ret 4`, caller 00669560)
		void walkEdges(Edge* e, Primitive* from, int depth);   // INFERRED: 006697a0
		void dirtyAssemblyAndRemove(Assembly* a);           // INFERRED: 006691e0
		void eraseDirtyAssembly(Assembly* a);               // INFERRED: 00669290
		void eraseDirtyAssemblyAndDelete(Assembly* a);      // INFERRED: 006692e0
	private:
		void cleanAssembly(RBX::Assembly *);   // INFERRED: ?cleanAssembly@TreeStage@RBX@@AAEXPAVAssembly@2@@Z (header gap, header_gap_fill.py)
		void cleanEdge(RBX::Edge *);   // INFERRED: ?cleanEdge@TreeStage@RBX@@AAEXPAVEdge@2@@Z (header gap, header_gap_fill.py)
		RBX::Joint * findLightestDownstream(RBX::Primitive *,RBX::Primitive * &);   // INFERRED: ?findLightestDownstream@TreeStage@RBX@@AAEPAVJoint@2@PAVPrimitive@2@AAPAV42@@Z (header gap, header_gap_fill.py)
		void onEdgeRemovingNonJoint(Edge* e);   // INFERRED: 00669710 (cleanup for non-JOINT or jointType < ANCHOR_JOINT)
	public:
		Primitive* ascend(bool side, Primitive* edge, void* context0, void* context1);
		void sub_00669090(Primitive* left, Primitive* right, int leftDepth, int rightDepth, void* context0, void* context1);   // INFERRED: 00669090, placeholder name (identity tier), body byte-proved (Inferred_00669090.cpp)
};
}
