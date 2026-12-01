#include "util/RunStateOwner.h"

namespace RBX
{
	void RunService::addRunView(IRunView* runView)
	{
		boost::mutex::scoped_lock lock(viewMutex);
		views[runView] = true;
	}
}

// INFERRED: RBX::RunService::sub_00554460 (placeholder name for 00554460 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::RunService::sub_00554460()
{
    if (runThread)
        runThread->join();
}

// 00556a30 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "reflection/function.h"
#include "util/Object.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// 0055a0c0 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// 0058b020 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// INFERRED: sub_00657c40 (placeholder name for 00657c40 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

namespace RBX {
namespace LDraw2Lua {
std::string resolveMapPath(const char* path);
}

static __declspec(noinline) std::string sub_00657c40()
{
    return LDraw2Lua::resolveMapPath("Fonts\\safechat.xml");
}

void use(const char* path);

void loadSafeChat()
{
    std::string path = sub_00657c40();
    use(path.c_str());
}
}

// INFERRED: sub_00414c50 (placeholder name for 00414c50 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00414c50()
{
	return Creatable<Instance>::create<Script>();
}

}

// INFERRED: sub_00414ec0 (placeholder name for 00414ec0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00414ec0()
{
    return Creatable<Instance>::create<Script>();
}

}

// INFERRED: sub_00415150 (placeholder name for 00415150 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00415150()
{
	return Creatable<Instance>::create<ChangeHistoryService>();
}

}
