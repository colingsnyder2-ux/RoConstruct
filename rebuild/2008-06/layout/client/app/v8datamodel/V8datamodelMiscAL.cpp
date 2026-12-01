// 005d7c70: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/FlagStandService.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

// 005c15a0 ?create@Creator@?$FactoryProduct@VForceField@RBX@@VInstance@2@$1?sForceField@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/ForceField.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ForceField, RBX::Instance, RBX::sForceField>::Creator::create() const;

#include "v8datamodel/Selection.h"

namespace RBX {

// INFERRED: the vendor code is the header template Creatable<Instance>::create<T>(),
// which builds boost::shared_ptr<T>(new T(), Deleter()). The previous attempt
// failed because the explicit specialization syntax didn't match the declaration,
// so this uses an explicit instantiation instead. That emits the function from
// the header definition.
template boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>();

}

#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/PartInstance.h"

// INFERRED: SimBody::update is private; declared as an extern "C" fastcall helper (0x00658d20).
extern "C" void __fastcall fn_00658d20(void* self);

namespace RBX {

// INFERRED: the 2008 layout differs from the header, so members are accessed at the raw offsets seen in the disassembly.
// The adjusted 'this' of this override sits 0x130 bytes into the object, so 'force' is at +0x18 and the
// weak_ptr is at +0x10 relative to it. Both are therefore derived from &force.
void BodyForce::computeForce(const float dt, bool throttling)
{
	boost::weak_ptr<Instance>* wp = (boost::weak_ptr<Instance>*)((char*)&force - 8);

	// INFERRED: Instance(+0x2c8) -> primitive, (+0x10) -> world/owner node
	char* node = *(char**)(*(char**)((char*)wp->lock().get() + 0x2c8) + 0x10);

	char* simBody = *(char**)(*(char**)(node + 0x10) + 0x2c);
	if (simBody)
	{
		if (*(char*)(simBody + 8))
			fn_00658d20(simBody);

		float* acc = (float*)(simBody + 0x84);
		acc[0] = force.x + acc[0];
		acc[1] = force.y + acc[1];
		acc[2] = force.z + acc[2];
	}
}

}

// 0048ea00: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Hopper.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

template<>
template<>
boost::shared_ptr<LegacyHopperService> __cdecl Creatable<Instance>::create<LegacyHopperService>()
{
	return boost::shared_ptr<LegacyHopperService>(new LegacyHopperService(), Creatable<Instance>::Deleter());
}

}

// 004ac600: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"

template void RBX::Name::callDoDeclare<RBX::sAutoJoint>();
