// STOPGAP: typed ServiceProvider lookups replacing folded ?get@S@@QAEPAXXZ and stale AutoRecover_0045de20
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "v8datamodel/UserController.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/GeometryService.h"
#include "util/RunStateOwner.h"

extern "C" RBX::ControllerService* __fastcall fn_0045de20(const RBX::ServiceProvider* self, int)
{
    return self->create<RBX::ControllerService>();
}

extern "C" RBX::Lighting* __fastcall fn_004b3380(const RBX::ServiceProvider* self, int)
{
    return self->find<RBX::Lighting>();
}

extern "C" RBX::RunService* __fastcall fn_00452c80(const RBX::ServiceProvider* self)
{
    return self->find<RBX::RunService>();
}

extern "C" RBX::GeometryService* __fastcall fn_006447b0(const RBX::ServiceProvider* self)
{
    return self->find<RBX::GeometryService>();
}

extern "C" RBX::ControllerService* fn_005a3330(const RBX::Instance* context)
{
    return RBX::ServiceProvider::create<RBX::ControllerService>(context);
}
