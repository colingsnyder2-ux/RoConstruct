// 004ac350: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "v8datamodel/JointInstance.h"

// INFERRED: sRotate is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sRotate[] = "Rotate"; }
template void RBX::Name::callDoDeclare<RBX::sRotate>();

// 00590020: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/AppUnit57C_2008ModelInstance.cpp"

// INFERRED: 00590020 is a 5-byte jump to RBX::ModelInstance::~ModelInstance: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00590020 : RBX::ModelInstance { ~Thunk_00590020(); };
Thunk_00590020::~Thunk_00590020() {}

// 00409140 ??$create@VTeam@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VTeam@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Team.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();

// 0058b020: explicit instantiation of the class the body at 0058b020 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/ChangeHistoryService.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,void __cdecl(void),0>;

// 0058b0f0: explicit instantiation of the class the body at 0058b0f0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,struct RBX::Reflection::Tuple __cdecl(void),0>;

// 004b2df0 ?create@Creator@?$FactoryProduct@VRotateP@RBX@@VJointInstance@2@$1?sRotateP@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@: explicit template instantiation (template_instances.py, byte-proved standalone)

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateP, RBX::JointInstance, RBX::sRotateP>::Creator::create() const;
