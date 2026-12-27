#pragma once
// 2008-06 native RBX::SimJob / AssemblySimJob (inactive). No donor class exists (the donor tree has neither); the name
// v8world/SimJob2008.h follows the other 2008 engine headers.
// Every field, slot and size below is read from the 2008-06 binary:
//   RTTI     SimJob 0083f72c -> boost::noncopyable_::noncopyable (mdisp 4: the empty base after the vptr);
//            AssemblySimJob 0083f73c -> SimJob -> noncopyable (mdisp 4).
//   slots    3: 0 scalar deleting dtor (SimJob ??_G 005e5190, inherited unchanged by AssemblySimJob: both vtables hold
//            005e5190), 1 / 2 pure in SimJob (_purecall 006a16be); AssemblySimJob 0074eed0 for both (`mov eax,
//            [ecx+0x24]; ret`). Slot 2's result is the assembly whose +0x40 the SimJobStage insert 0064d0f0 points back
//            at the job. Analog names: getAssemblyConst (slot 1) / getAssembly (slot 2).
//   sizes    SimJob 0x24 (AssemblySimJob() 005e51e0 writes +0x24 after the SimJob() call); AssemblySimJob 0x28
//            (SimJobStage 0064d200 news 0x28 and calls AssemblySimJob(assembly) 005e51e0).
//   ctor     SimJob() 005e50f0: vtable, the std::vector at +0x4 (VS2008 RTM _SECURE_SCL: aux owner object new(4) at
//            +0x4, first/last/end +0x10/+0x14/+0x18), +0x1c / +0x20 = 0.
//   dtor     ~SimJob 005e5150: vtable, the vector destructor (delete first, clear, delete the aux object). Inline
//            (0066ee10 inlines it); 005e5150 is the COMDAT copy.
//   fields   mechanisms +0x4: the MechanismTrackers (v8world/MechanismTracker.h) that follow this job. stageIterator
//            +0x1c / +0x20: the std::list<SimJob*> iterator (container, node) the SimJobStage insert 0064d0f0 stores after
//            inserting the job into its list (+0x10 of SimJobStage).
// Same layout as native-headers/v8world/SimJob2008.h, which still names the tracker RBX::Mechanism.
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
