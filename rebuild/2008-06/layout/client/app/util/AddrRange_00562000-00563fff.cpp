// INFERRED: RBX::ContentProvider::sub_00562530 (placeholder name for 00562530 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/NativeContentProvider.h"

void RBX::ContentProvider::sub_00562530(const ContentId& id, boost::function<void(::RBX::RequestResult, std::istream&)> callback)
{
	CachedContent* content = loadContent(id, 1, &callback);
	if (content)
	{
		if (content->data)
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::istringstream(*content->data, std::ios_base::in)));
		}
		else
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::ifstream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary, _SH_DENYNO)));
		}
	}
}

// INFERRED: sub_0063a130 (placeholder name for 0063a130 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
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
