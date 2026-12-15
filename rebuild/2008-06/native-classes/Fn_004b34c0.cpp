// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/boost-noinline-shared-destructor
// 004b34c0 ServiceProvider::find<JointsService> as its own unit (hand-written: local template definitions as AppUnit450ServiceFind.cpp)
// PARKED: 67.34; original has an EH frame (fs:[0], unwind for the by-value shared_ptr resize arg) that ours drops, no test/jne on the cast; tried dropping boost-noinline-shared-destructor, explicit null-check form
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/JointsService.h"
#include "util/Object.h"

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	// INFERRED (004b34c0): unlike the other find<C> rows there is no findServiceByClassName fallback: resize + NULL, else the cached slot.
	template<> JointsService* ServiceProvider::find<JointsService>() const
	{
		size_t index = getClassIndex<JointsService>();
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			return NULL;
		}
		JointsService* service = static_cast<JointsService*>(serviceArray[index].get());
		if (service != NULL)
			return service;
		return NULL;
	}
}
