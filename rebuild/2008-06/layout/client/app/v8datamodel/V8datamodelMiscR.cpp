// 004969f0: ServiceProvider::callDoGetClassIndex<RBX::Teams>, a 5-byte jump to 004962f0. The functions that pass this thunk to call_once then declare the class name "Teams", the name of RBX::Teams (thunk_lane.py, no model)
#include "../../../../native-classes/ServiceProvider.cpp"
#include "v8datamodel/Teams.h"

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::Teams>();

// 004b32d0 ?create@Creator@?$FactoryProduct@VMotor@RBX@@VJointInstance@2@$1?sMotor@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@bo: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Motor, RBX::JointInstance, RBX::sMotor>::Creator::create() const;

// 005e3e60: explicit instantiation of the class the body at 005e3e60 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"

template class RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>::DescribedCreatable(Joint*); }

// 005e3f10: explicit instantiation of the class the body at 005e3f10 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>::DescribedCreatable(Joint*); }

// 005e4010: explicit instantiation of the class the body at 005e4010 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>::DescribedCreatable(Joint*); }

// 005e4100: explicit instantiation of the class the body at 005e4100 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>::DescribedCreatable(Joint*); }

// 005e41d0: explicit instantiation of the class the body at 005e41d0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>;
namespace RBX { template RBX::DescribedCreatable<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>::DescribedCreatable(Joint*); }

// 005e42b0: explicit instantiation of the class the body at 005e42b0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>;
namespace RBX { template RBX::DescribedCreatable<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>::DescribedCreatable(Joint*); }

// 005e43a0: explicit instantiation of the class the body at 005e43a0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>::DescribedCreatable(Joint*); }

// 005e4710: explicit instantiation of the class the body at 005e4710 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8world/WeldJoint.h"

namespace RBX {
Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint) { setName(sWeld); }
}
namespace RBX {
Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint()) { setName(sWeld); }
}
