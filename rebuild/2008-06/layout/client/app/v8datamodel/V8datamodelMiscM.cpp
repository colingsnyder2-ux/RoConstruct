// 0048ea00: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Hopper.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

template<>
template<>
boost::shared_ptr<LegacyHopperService> __cdecl Creatable<Instance>::create<LegacyHopperService>()
{
	return boost::shared_ptr<LegacyHopperService>(new LegacyHopperService(), Creatable<Instance>::Deleter());
}

}

// 0048e810 ?create@Creator@?$FactoryProduct@VHopperBin@RBX@@VBackpackItem@2@$1?sHopperBin@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@R: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::HopperBin, RBX::BackpackItem, RBX::sHopperBin>::Creator::create() const;

// 006cbb90: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"

template void RBX::Name::callDoDeclare<RBX::sJointInstance>();

// 006d4470: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)

template void RBX::Name::callDoDeclare<RBX::sJointInstance>();

// 005d8740: explicit instantiation of the class the body at 005d8740 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"

template class RBX::FilteredSelection<class RBX::PartInstance>;

// 005d88d0: explicit instantiation of the class the body at 005d88d0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FilteredSelection<class RBX::PartInstance>;

// 0045b820: ServiceProvider::callDoGetClassIndex<RBX::ControllerService>, a 5-byte jump to 0045b2b0. The functions that pass this thunk to call_once then declare the class name "ControllerService", the name of RBX::ControllerService (thunk_lane.py, no model)
#include "../../../../native-classes/ServiceProvider.cpp"
#include "v8datamodel/UserController.h"

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::ControllerService>();
