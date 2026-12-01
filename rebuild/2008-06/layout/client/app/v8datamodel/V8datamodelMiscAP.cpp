// 004149e0 ?create@Creator@?$FactoryProduct@VModelInstance@RBX@@VPVInstance@2@$1?sModel@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PVInstance.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance, RBX::sModel>::Creator::create() const;

// 0063d0d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Seat.h"
#include "util/Name.h"

#define SurfacesNeedAdorn SurfacesNeedAdorn; char exePartPad[0x230]

#undef SurfacesNeedAdorn



namespace RBX {

void Seat::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (oldProvider)
	{
		seatTouched.disconnect();
	}

	if (newProvider)
	{
		seatTouched = PartInstance::event_Touched.connect(this, boost::bind(&Seat::onEvent_seatTouched, this, _1), 10);
	}
}

}

// 00567f10: explicit instantiation of the class the body at 00567f10 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include <vector>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Selection.h"
#include "v8tree/Instance.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Selection,class boost::shared_ptr<class std::vector<class boost::shared_ptr<class RBX::Instance>,class std::allocator<class boost::shared_ptr<class RBX::Instance> > > const > __cdecl(void),0>;
