// IPipelined2008.h
// An object that moves through the simulation stages.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#ifdef NATIVE_IPIPELINED2008_DONOR
#include "v8world/IPipelined.h"
#else
#include <stddef.h>
#include "v8kernel/IStage.h"
#ifdef NATIVE_KERNEL_STAGE_NUMBERING
#include "v8world/IWorldStage.h"   // donor IWorldStage (includes only v8kernel/IStage.h): world +0xc for getWorld
#endif

struct NativeBodyPrimitive2008Layout;

namespace RBX
{
	class Kernel;
#ifdef NATIVE_KERNEL_STAGE_NUMBERING
	class World;
#endif

	class __declspec(novtable) IPipelined
	{
		friend struct ::NativeBodyPrimitive2008Layout; // tests/NativeBodyPrimitive2008Layout.cpp offset asserts

	private:
		IStage* currentStage;                          // +0x4

		IStage* getStage(IStage::StageType stageType) const;   // 006457e0

	public:
		IPipelined() : currentStage(NULL) {}
		virtual ~IPipelined() {}                       // slot 0

		void removeFromPipeline(IStage* stage);        // 00645820
		void removeFromStage(IStage* stage);           // 00645840
		bool inPipeline() const
		{
			return currentStage != NULL;
		}
		// Donor v8world/IPipelined.h inline (no code of its own): AssemblyStage::onEdgeRemoving 0066f6e0 `cmp [contact + 4], this`.
		bool inStage(IStage* stage) const
		{
			return currentStage == stage;
		}
		// Donor v8world/IPipelined.h inline (no code of its own): read by BallBallContact::stepContact 00606f93 and
		// BallBlockContact::stepContact 00607150 (currentStage +0x4, IStage slot 1 getStageType, `cmp eax, 7`).
		bool inStage(IStage::StageType stageType) const
		{
			return currentStage->getStageType() == stageType;
		}
		// Donor v8world/IPipelined.h inlines (no code of their own): SleepStage 0064ae90 / 0064b5e0 / 0064b6d0 compare
		// currentStage->getStageType() (slot 1) with the stage's own. Opt-in StageType numbering only (see getWorld below).
		bool inOrDownstreamOfStage(IStage* stage) const
		{
			return (int)currentStage->getStageType() >= (int)stage->getStageType();
		}
		// INFERRED: SleepStage 0064b5e0 / 0064b6d0 call currentStage->getStageType() before the stage's own.
		bool reachedStage(IStage* stage) const
		{
			int mine = (int)currentStage->getStageType();
			return mine >= (int)stage->getStageType();
		}
		bool downstreamOfStage(IStage* stage) const
		{
			return (int)currentStage->getStageType() > (int)stage->getStageType();
		}
		Kernel* getKernel() const;                     // 00645850
		virtual void putInKernel(Kernel* kernel);      // slot 1 (00645830)
		virtual void removeFromKernel();               // slot 2 (00645860)
#ifdef NATIVE_KERNEL_STAGE_NUMBERING
		// Donor v8world/IPipelined.h inlines (no code of their own). They compare stage types, so they are declared
		// only in units that opt in to the 2008 StageType (native-headers/variants/kernel-stages v8kernel/IStage.h, KERNEL_STAGE 7).
		// inKernel: BlockBlockContact::updateConnectors 006087a0 (currentStage +0x4, slot 1, `cmp eax, 7`, no assert).
		bool inKernel() const
		{
			return inStage(IStage::KERNEL_STAGE);
		}
		// getWorld: Joint::setPrimitive 006456e0 / MotorJoint::setCurrentAngle 005e5da0 (NULL currentStage -> NULL;
		// slot 1 == 7 -> upstream +0x4; IWorldStage world +0xc). static_cast: the 2008 bodies have no
		// rbx_static_cast dynamic_cast assertion.
		World* getWorld()
		{
			if (!currentStage)
				return NULL;

			IStage* upstream;
			if (currentStage->getStageType() != IStage::KERNEL_STAGE)
				upstream = currentStage;
			else
				upstream = currentStage->getUpstream();

			return static_cast<IWorldStage*>(upstream)->getWorld();
		}
#endif
	public:
		void putInPipeline(IStage* stage);          // folds into 00645830 (upstream IPipelined.cpp body)
		void putInStage(RBX::IStage *);   // INFERRED: ?putInStage@IPipelined@RBX@@QAEXPAVIStage@2@@Z (header gap, header_gap_fill.py)
	};
}
#endif
