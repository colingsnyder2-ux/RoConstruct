// INFERRED: sub_0063a080 (placeholder name for 0063a080 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Object.h"
#include "v8tree/Instance.h"
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<RBX::Object> __stdcall sub_0063a080()
{
	return RBX::Creatable<RBX::Instance>::create<RBX::Teams>();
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

// INFERRED: sub_005a1950 (placeholder name for 005a1950 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/PartInstance.h"

namespace RBX {

void sub_005a1950(Instance* instance)
{
    if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
        part->destroyJoints();
    else
        instance->for_eachChild(&sub_005a1950);
}

}

// 005a36d0 RBX::append (v8datamodel/Workspace.cpp helper): registry decorated name
// ?append@RBX@@YAXABV?$shared_ptr@VInstance@RBX@@@boost@@PAV?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@Z;
// donor Workspace.cpp (rbxgs line 434 / openrbx line 639) declares it 'static void append(item, values)'. Linkage is
// left external here because this unit has no caller to keep a static body alive; the target is a 15-byte
// forwarder to vector::push_back 00420110. Formerly the placeholder sub_005a36d0.
#include "v8datamodel/Workspace.h"

namespace RBX {

// 005a36d0
void append(const boost::shared_ptr<Instance>& item, std::vector<boost::shared_ptr<Instance> >* values)
{
	values->push_back(item);
}

}
