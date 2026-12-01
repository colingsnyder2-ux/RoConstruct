// 00490260 ?create@Creator@?$FactoryProduct@VSkin@RBX@@VCharacterAppearance@2@$1?sSkin@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance, RBX::sSkin>::Creator::create() const;

// INFERRED: sub_0041e720 (placeholder name for 0041e720 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/Decal.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0041e720()
{
	return Creatable<Instance>::create<Decal>();
}

}

// 0057ffc0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Feature.h"

namespace RBX {

template boost::shared_ptr<Hole> Creatable<Instance>::create<Hole>();

}

// 0041ec30 ??$create@VSpecialShape@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VSpecialShape@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/SpecialShape.h"

template boost::shared_ptr<RBX::SpecialShape> RBX::Creatable<RBX::Instance>::create<RBX::SpecialShape>();

// 0057ffc0 ??$create@VHole@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VHole@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();

// 0057f310: explicit instantiation of the class the body at 0057f310 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/Selection.h"
#include "v8datamodel/ModelInstance.h"

template class RBX::FilteredSelection<class RBX::ModelInstance>;

#include "v8datamodel/Sky.h"

// INFERRED: Static initialization generates the target atexit destructor.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt",
    "Appearance",
    &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD
);
