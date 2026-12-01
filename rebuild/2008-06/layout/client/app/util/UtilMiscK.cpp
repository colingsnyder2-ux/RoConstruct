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
#include "util/Object.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00415150()
{
	return Creatable<Instance>::create<ChangeHistoryService>();
}

}

// INFERRED: sub_0041ea40 (placeholder name for 0041ea40 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/PartInstance.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0041ea40()
{
	return Creatable<Instance>::create<PartInstance>();
}

}

// INFERRED: sub_0048ecf0 (placeholder name for 0048ecf0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Mouse.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0048ecf0()
{
	return Creatable<Instance>::create<Mouse>();
}

}

// INFERRED: sub_0048eda0 (placeholder name for 0048eda0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0048eda0()
{
	return Creatable<Instance>::create<BodyVelocity>();
}

}

// INFERRED: sub_0049a260 (placeholder name for 0049a260 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Feature.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0049a260()
{
	return Creatable<Instance>::create<Hole>();
}

}

// INFERRED: sub_0049a4d0 (placeholder name for 0049a4d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0049a4d0()
{
	return Creatable<Instance>::create<Script>();
}

}
