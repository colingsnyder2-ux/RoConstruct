// 0048f780 ?create@Creator@?$FactoryProduct@VClothing@RBX@@VCharacterAppearance@2@$1?sClothing@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObj: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Clothing.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Clothing, RBX::CharacterAppearance, RBX::sClothing>::Creator::create() const;

// 004901e0 ??$create@VSkin@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VSkin@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::Skin> RBX::Creatable<RBX::Instance>::create<RBX::Skin>();

// INFERRED: sub_0041e720 (placeholder name for 0041e720 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/Decal.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0041e720()
{
	return Creatable<Instance>::create<Decal>();
}

}

// 0041ec30 ??$create@VSpecialShape@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VSpecialShape@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/SpecialShape.h"

template boost::shared_ptr<RBX::SpecialShape> RBX::Creatable<RBX::Instance>::create<RBX::SpecialShape>();
