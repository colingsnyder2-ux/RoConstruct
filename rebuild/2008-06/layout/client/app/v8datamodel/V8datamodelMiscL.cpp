// 006cbb90: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"
#include "util/Name.h"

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

// 004969f0: ServiceProvider::callDoGetClassIndex<RBX::Teams>, a 5-byte jump to 004962f0. The functions that pass this thunk to call_once then declare the class name "Teams", the name of RBX::Teams (thunk_lane.py, no model)
#include "v8datamodel/Teams.h"

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::Teams>();

// 004b2910 ?create@Creator@?$FactoryProduct@VGlue@RBX@@VJointInstance@2@$1?sGlue@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boos: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Glue, RBX::JointInstance, RBX::sGlue>::Creator::create() const;

// 005e3e60: explicit instantiation of the class the body at 005e3e60 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"

template class RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>::DescribedCreatable(Joint*); }

// 005e3f10: explicit instantiation of the class the body at 005e3f10 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>::DescribedCreatable(Joint*); }
