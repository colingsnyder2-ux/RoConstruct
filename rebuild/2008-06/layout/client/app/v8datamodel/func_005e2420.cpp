#include "v8tree/Instance.h"
#include "util/RunStateOwner.h"
#include "reflection/reflection.h"
#include "v8datamodel/JointInstance.h"
extern "C" char g_0097a88c[];
extern "C" char g_0097a980[];
// INFERRED: no native class header available; file-local layout mirrors the verified analog.
struct Local_005e2420_Instance {
    char padding[0x288];
    float value;
};

extern "C" int fn_004651c0(int a1);
extern "C" void* __fastcall fn_0056b620(void* self, int unusedEdx, void* source);
extern "C" void __fastcall fn_005e1f00(void* self, int unusedEdx, const float* value, int flags);

extern "C" void __fastcall fn_005e2420(Local_005e2420_Instance* self, int unusedEdx, float v)
{
    if (v != self->value) {
        self->value = v;
        ((RBX::Instance*)self)->raisePropertyChanged(*(const RBX::Reflection::PropertyDescriptor*)((void*)(unsigned)g_0097a980));
        void* entry = fn_0056b620((void*)(unsigned)g_0097a88c, 0, self->padding + 0x14);
        if (entry)
            fn_005e1f00((char*)entry + 0x10, 0, &v, 0);
        int provider = fn_004651c0((int)self);
        if (provider)
            ((RBX::RunService*)provider)->invalidateRunViews();
    }
}

// 005e3e60: explicit instantiation of the class the body at 005e3e60 stores the vftable of (RTTI identity, twin_lane.py, no model)

namespace RBX { template RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>::DescribedCreatable(Joint*); }

template class RBX::DescribedCreatable<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>;
