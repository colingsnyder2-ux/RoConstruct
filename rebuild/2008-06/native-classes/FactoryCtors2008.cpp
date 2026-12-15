// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 FactoryProduct / DescribedCreatable / NonFactoryProduct constructors for classes whose own unit is not recovered.
// Explicit instantiations only. The class each address belongs to comes from the RTTI COL of the vtables its body stores
// (s5-vtable-rows.json); the identity registry had merged these identical bodies into one instantiation.
#include "CRenderSettings.h"
#include "v8datamodel/Message.h"
#include "v8tree/Service.h"
#include "v8datamodel/JointInstance.h"
#include "Replicator.h"
#include "util/Object.h"

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
}

template RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item, sRenderSettings>::FactoryProduct();   // 004454d0
template RBX::FactoryProduct<RBX::Hint, RBX::Message, RBX::sHint>::FactoryProduct();                          // 004a3af0
template RBX::DescribedCreatable<RBX::Hint, RBX::Message, RBX::sHint>::DescribedCreatable();                  // 004a4a60
template RBX::NonFactoryProduct<RBX::Instance, RBX::sServiceProvider>::NonFactoryProduct();                   // 00568520
template RBX::NonFactoryProduct<RBX::Instance, RBX::sJointInstance>::NonFactoryProduct();                     // 005e27e0
template RBX::NonFactoryProduct<RBX::Network::IdSerializer, RBX::Network::sReplicator>::NonFactoryProduct();   // 004b9570
