// 2008-06 native RBX::Sky (inactive); evidence in native-headers/v8datamodel/Sky.h.
// Verified by tests/record_native_effects.py.
#include "v8datamodel/Sky.h"

namespace RBX
{
	char sSky[] = "Sky"; // 00955bd4 (classDescriptor 005eb290)

	// Template members the shared headers only declare (same definitions as Team.cpp / DecalBases.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// Dynamic initializers 007f6e80..007f6fd0 (in this order).
// removed: prop_SkyUp is initialized by its gated unit.
// removed: prop_SkyLf is initialized by its gated unit.
// removed: prop_SkyRt is initialized by its gated unit.
// removed: prop_SkyBk is initialized by its gated unit.
// removed: prop_SkyFt is initialized by its gated unit.
// removed: prop_SkyDn is initialized by its gated unit.
// removed: prop_StarCount is initialized by its gated unit.
// removed: prop_CelestialBodiesShown is initialized by its gated unit.

#ifdef NATIVE_SKY_PENDING
	// Needs ContentId::fromAssets(const char*) (proposal for util/ContentProvider.h).
	Sky::Sky()
		: drawCelestialBodies(true),
		  numStars(3000)
	{
		setName("Sky");

		skyUp = ContentId::fromAssets("Sky\\null_plainsky512_up.jpg");
		skyLf = ContentId::fromAssets("Sky\\null_plainsky512_lf.jpg");
		skyRt = ContentId::fromAssets("Sky\\null_plainsky512_rt.jpg");
		skyBk = ContentId::fromAssets("Sky\\null_plainsky512_bk.jpg");
		skyFt = ContentId::fromAssets("Sky\\null_plainsky512_ft.jpg");
		skyDn = ContentId::fromAssets("Sky\\null_plainsky512_dn.jpg");
	}
#endif
}
