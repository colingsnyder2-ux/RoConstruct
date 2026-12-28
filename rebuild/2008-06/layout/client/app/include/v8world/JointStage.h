// JointStage.h
// Stage that passes a joint on once both its primitives are in the world.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <set>
#include <map>
#include "v8world/IWorldStage.h"

struct NativeKernelStagesLayout;

namespace RBX
{
	class Joint;
	class Primitive;
	class Edge;
	class World;

	class JointStage : public IWorldStage
	{
		friend struct ::NativeKernelStagesLayout; // tests/NativeKernelStagesLayout.cpp offset asserts

		// INFERRED: the byte-exact analog src/2008-06/00668280.cpp declares the map as a subclass with a
		// noinline lower_bound wrapper; the binary call at 006682a1 reaches the tree's lower_bound (see
		// AppUnit664JointMapTemplates.cpp). The wrapper adds no data members, so the +0x30 offset and 0x20
		// size are unchanged; it only changes removeFromMap's register allocation (prologue esi push).
		struct JointMap : public std::multimap<Primitive*, Joint*>
		{
			typedef std::multimap<Primitive*, Joint*> Base;
			__declspec(noinline) iterator lower_bound(Primitive* const& p) { return Base::lower_bound(p); }
		};

	private:
		std::set<Joint*> incompleteJoints;                // +0x10
		JointMap jointMap;                               // +0x30

	private:
		bool edgeHasPrimitivesDownstream(Edge* e);        // 00667f70
		void insertToListAndMap(Edge* e);                 // 00668340 (analog name: set insert + one map insert per
		                                                  // non-NULL primitive)
		void removeFromMap(Joint* j, Primitive* p);       // 00668280

	public:
		JointStage(IStage* upstream, World* world);       // 00668470 (needs a ClumpStage declaration: PENDING)
		~JointStage();                                    // 00668520

		virtual StageType getStageType();                 // slot 1 (007286a0; opt-in kernel-stages IStage)
		virtual void onEdgeAdded(Edge* e);                // slot 4 (006683b0)
		virtual void onEdgeRemoving(Edge* e);             // slot 5 (006683f0)
		void onPrimitiveAdded(Primitive* p);              // 006685b0 (not built)
		void onPrimitiveRemoving(Primitive* p);           // 00668850 (not built)
	public:
		void sub_00668d30(Edge* e);   // INFERRED: 00668d30, placeholder name (identity tier), body byte-proved (Inferred_00668d30.cpp)
	public:
		void sub_00668d40(RBX::Primitive* primitive);   // INFERRED: 00668d40, placeholder name (identity tier), body byte-proved (Inferred_00668d40.cpp)
	};
}
