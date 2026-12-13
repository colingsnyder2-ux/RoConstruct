// INFERRED: RBX::HUMAN::Dead::sub_00666da0 (placeholder name for 00666da0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "humanoid/HumanoidState.h"
#define NATIVE_SIMJOB_PENDING
#include "humanoid/HumanoidStates3.h"

void* RBX::HUMAN::Dead::sub_00666da0(unsigned int flags)
{
    this->Dead::~Dead();
    if (flags & 1)
        operator delete(this);
    return this;
}

#include <new>

// INFERRED: scalar deleting destructor of a class derived from HUMAN::HumanoidState
// with two vtable pointers (offsets 0 and 4); operator delete is ??3@YAXPAX@Z.
// The base destructor takes only ecx (this), so it is declared with a single
// __fastcall parameter. This keeps the compiler from zeroing edx before the call.

// INFERRED: unknown vtable globals, referenced by address only
extern "C" char g_0084cce0[];
extern "C" char g_0084ccd8[];

struct Obj666da0
{
    const void* table0;
    const void* table1;
};

extern "C" Obj666da0* __fastcall fn_00666da0(Obj666da0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = g_0084cce0;
    self->table1 = g_0084ccd8;
    ((RBX::HUMAN::HumanoidState*)self)->RBX::HUMAN::HumanoidState::~HumanoidState();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
