// INFERRED: sub_00639fd0 (placeholder name for 00639fd0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00639fd0()
{
	return Creatable<Instance>::create<Skin>();
}

}

// INFERRED: sub_0063a080 (placeholder name for 0063a080 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<RBX::Object> __stdcall sub_0063a080()
{
	return RBX::Creatable<RBX::Instance>::create<RBX::Teams>();
}

}

// INFERRED: sub_0063a130 (placeholder name for 0063a130 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DebrisService.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a130()
{
	return Creatable<Instance>::create<DebrisService>();
}

}

// INFERRED: sub_0063a1e0 (placeholder name for 0063a1e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Team.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a1e0()
{
	return Creatable<Instance>::create<Team>();
}

}

// INFERRED: sub_0063a290 (placeholder name for 0063a290 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a290()
{
	return Creatable<Instance>::create<Script>();
}

}
