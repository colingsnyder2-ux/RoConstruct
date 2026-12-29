// CleanStage.h
// First stage of the 2008 pipeline.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8world/IWorldStage.h"


namespace RBX
{
	class Primitive;
	class Joint;
	class Edge;
	class World;
	class JointStage;

	class CleanStage : public IWorldStage
	{

	private:
		JointStage* getJointStage()
		{
			// STOPGAP: the constructor installs JointStage as downstream; 0064a3e0 reads that pointer directly.
			return reinterpret_cast<JointStage*>(getDownstream());
		}

	public:
		CleanStage(IStage* upstream, World* world);                  // 0064a310
		virtual ~CleanStage()                                        // slot 0 (??_G 0064a3a0 keeps the vtable store)
		{
		}
		virtual StageType getStageType();                            // slot 1 (00416690; opt-in kernel-stages IStage)
		virtual void onEdgeAdded(Edge* e);                           // slot 4 (0064a4d0)
		virtual void onEdgeRemoving(Edge* e);                        // slot 5 (0064a510)
		void onPrimitiveAdded(Primitive* p);                         // 0064a3e0
		void onPrimitiveRemoving(Primitive* p);                      // 0064a400
		void onJointPrimitiveNulling(Joint* j, Primitive* nulling);  // 0064a420
		void onJointPrimitiveSet(Joint* j, Primitive* p);            // 0064a460
	public:
	public:
	public:
	};
}
