// 004ac320: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "v8datamodel/JointInstance.h"

// INFERRED: sSnap is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sSnap[] = "Snap"; }
template void RBX::Name::callDoDeclare<RBX::sSnap>();

// 00590020: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/AppUnit57C_2008ModelInstance.cpp"

// INFERRED: 00590020 is a 5-byte jump to RBX::ModelInstance::~ModelInstance: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00590020 : RBX::ModelInstance { ~Thunk_00590020(); };
Thunk_00590020::~Thunk_00590020() {}

// 0058b0f0: explicit instantiation of the class the body at 0058b0f0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/ChangeHistoryService.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::ChangeHistoryService,struct RBX::Reflection::Tuple __cdecl(void),0>;

// 005c0be0 ?create@Creator@?$FactoryProduct@VClickDetector@RBX@@VInstance@2@$1?sClickDetector@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObje: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/ClickDetector.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance, RBX::sClickDetector>::Creator::create() const;
