// SimJob.h
// A group of assemblies simulated together.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <vector>
#include <list>
#include <boost/noncopyable.hpp>

struct NativeKernelStagesLayout;

namespace RBX
{
	class MechanismTracker;
	class Assembly;
	class Primitive;

	class SimJob : public boost::noncopyable
	{
		friend struct ::NativeKernelStagesLayout; // tests/NativeKernelStagesLayout.cpp offset asserts
		friend class MechanismTracker;            // stopTracking 005e5320 edits mechanisms

	private:
		std::vector<MechanismTracker*> mechanisms;                    // +0x4
	public:
		std::list<SimJob*>::iterator stageIterator;            // +0x1c

	public:
		SimJob();                                              // 005e50f0
		// 005e5150 (slot 0 ??_G 005e5190). Inline in the class: the MovingNoPhysicsBase destructor 0066ee10 writes the
		// SimJob vptr 0083f72c and frees the vector (+0xb0 / +0xa4 from its SimJob base at +0xa0) inline, so the original
		// declaration had the body here; 005e5150 is its COMDAT copy.
		virtual ~SimJob()
		{
		}
		virtual Assembly* getAssemblyConst() = 0;              // slot 1 (analog name)
		virtual Assembly* getAssembly() = 0;                   // slot 2 (analog name)

		// 005e50c0. INFERRED name: ?getMechanismFromPrimitive@Mechanism@RBX@@SAPAV12@PBVPrimitive@2@@Z, whose Mechanism is
		// the SimJob in 2008.
		static SimJob* getSimJobFromPrimitive(const Primitive* primitive);

		// 005e53a0 (cdecl; analog name): hands every tracker of `from` to `to` (NULL: just detaches them).
		static void transferMechanisms(SimJob* from, SimJob* to);
	};

	class AssemblySimJob : public SimJob
	{
		friend struct ::NativeKernelStagesLayout;

	private:
		Assembly* assembly;                                    // +0x24

	public:
		AssemblySimJob(Assembly* assembly);                    // 005e51e0
		virtual Assembly* getAssemblyConst()                   // slot 1 (0074eed0)
		{
			return assembly;
		}
		virtual Assembly* getAssembly()                        // slot 2 (0074eed0)
		{
			return assembly;
		}
	};
}
