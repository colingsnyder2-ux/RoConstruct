// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native ServiceProvider::find<JointsService>() const 004b34c0 (174 B): like find<C>() but with NO
// findServiceByClassName fallback (a missing service stays NULL; JointsService is created by the Workspace only).
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/JointsService.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<> JointsService* ServiceProvider::find<JointsService>() const
	{
		size_t index = getClassIndex<JointsService>();
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			return NULL;
		}
		return static_cast<JointsService*>(serviceArray[index].get());
	}
}
