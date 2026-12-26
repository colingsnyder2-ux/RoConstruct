// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8world/SimJob2008.h"
#include "v8world/MechanismTracker.h"
#include <algorithm>
#include "util/StlExtra.h"
#include "v8world/Primitive.h"
#include "v8world/Assembly.h"

namespace RBX
{
	Mechanism* Mechanism::getMechanismFromPrimitive(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return assembly->getMechanism();
		return NULL;
	}

	bool MechanismTracker::tracking()
	{
		if (this->simJob)
			return true;
		return false;
	}

	SimJob* getMechanismFromPrimitive_005e50c0(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return *(SimJob**)((char*)assembly + 0x40);
		return 0;
	}
}

// ---- merged from SimJob.cpp ----
namespace RBX
{
	SimJob::SimJob() {}

	AssemblySimJob::AssemblySimJob(Assembly* assembly) : assembly(assembly) {}

	void Mechanism::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, this);
			simJob = NULL;
		}
	}

	void Mechanism::setSimJob(SimJob* job)
	{
		stopTracking();
		if (job)
		{
			job->mechanisms.push_back(this);
			simJob = job;
		}
	}

	void SimJob::transferMechanisms(SimJob* from, SimJob* to)
	{
		while (!from->mechanisms.empty())
		{
			from->mechanisms.back()->setSimJob(to);
		}
	}
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Mechanism*> >;
template class std::list<RBX::SimJob*, std::allocator<RBX::SimJob*> >;
template class std::vector<RBX::Mechanism*, std::allocator<RBX::Mechanism*> >;

namespace RBX
{
	void MechanismTracker::stopTracking()
	{
		if (simJob)
		{
			fastRemoveShort(simJob->mechanisms, reinterpret_cast<Mechanism*>(this));
			simJob = NULL;
		}
	}
}
