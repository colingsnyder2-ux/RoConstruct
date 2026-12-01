extern "C" char g_0084616c[];
extern "C" char g_0084617c[];
extern "C" char g_0084618c[];
extern "C" char g_0084619c[];
extern "C" char g_008461ac[];
extern "C" char g_008461bc[];
extern "C" char g_008461cc[];
extern "C" char g_008461d4[];
extern "C" char g_008461dc[];
extern "C" char g_008461ec[];

// INFERRED: 1-arg __thiscall helpers take ecx only (no edx use).
extern "C" void __fastcall fn_00682b40(void* list);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_0062ba70(void* self);

extern "C" void __fastcall fn_0062c1c0(char* self, int unusedEdx)
{
    void* list = self + 0x130;

    *(unsigned int*)(self + 0x000) = (unsigned int)g_008461ec;
    *(unsigned int*)(self + 0x010) = (unsigned int)g_008461dc;
    *(unsigned int*)(self + 0x014) = (unsigned int)g_008461d4;
    *(unsigned int*)(self + 0x020) = (unsigned int)g_008461cc;
    *(unsigned int*)(self + 0x024) = (unsigned int)g_008461bc;
    *(unsigned int*)(self + 0x044) = (unsigned int)g_008461ac;
    *(unsigned int*)(self + 0x064) = (unsigned int)g_0084619c;
    *(unsigned int*)(self + 0x084) = (unsigned int)g_0084618c;
    *(unsigned int*)(self + 0x0a4) = (unsigned int)g_0084617c;
    *(unsigned int*)(self + 0x0c4) = (unsigned int)g_0084616c;

    fn_00682b40(list);
    fn_006a067a(*(void**)list);
    fn_0062ba70(self);
}

extern "C" char g_0084616c[];   // INFERRED: unnamed global at 0x0084616c in the original
extern "C" char g_0084617c[];   // INFERRED: unnamed global at 0x0084617c in the original
extern "C" char g_0084618c[];   // INFERRED: unnamed global at 0x0084618c in the original
extern "C" char g_0084619c[];   // INFERRED: unnamed global at 0x0084619c in the original
extern "C" char g_008461ac[];   // INFERRED: unnamed global at 0x008461ac in the original
extern "C" char g_008461bc[];   // INFERRED: unnamed global at 0x008461bc in the original
extern "C" char g_008461cc[];   // INFERRED: unnamed global at 0x008461cc in the original
extern "C" char g_008461d4[];   // INFERRED: unnamed global at 0x008461d4 in the original
extern "C" char g_008461dc[];   // INFERRED: unnamed global at 0x008461dc in the original
extern "C" char g_008461ec[];   // INFERRED: unnamed global at 0x008461ec in the original
#include <string>
#include <new>

extern "C" void __fastcall fn_0062c820(void* self, int unusedEdx);
extern "C" void __fastcall fn_0061a200(void* self, int unusedEdx);
extern "C" void __fastcall fn_0055af90(void* self, int unusedEdx, const std::string& value);
// INFERRED: destructors of the base and list members, only run on the EH unwind path.
extern "C" void __fastcall fn_0062c800(void* self, int unusedEdx);
extern "C" void __fastcall fn_0061a1f0(void* self, int unusedEdx);

struct Local_0062ccd0_Base {
    unsigned char data[0x12f];
    __forceinline Local_0062ccd0_Base() { fn_0062c820(this, 0); }
    __forceinline ~Local_0062ccd0_Base() { fn_0062c800(this, 0); }
    __forceinline void setName(const std::string& s) { fn_0055af90(this, 0, s); }
};

struct Local_0062ccd0_Tool {
    unsigned char data[4];
    __forceinline Local_0062ccd0_Tool() { fn_0061a200(this, 0); }
    __forceinline ~Local_0062ccd0_Tool() { fn_0061a1f0(this, 0); }
};

struct Local_0062ccd0_Setup {
    __forceinline Local_0062ccd0_Setup(void* p) {
        unsigned char* b = static_cast<unsigned char*>(p);
        *reinterpret_cast<unsigned long*>(b) = (unsigned long)&g_008461ec;
        *reinterpret_cast<unsigned long*>(b + 0x10) = (unsigned long)&g_008461dc;
        *reinterpret_cast<unsigned long*>(b + 0x14) = (unsigned long)&g_008461d4;
        *reinterpret_cast<unsigned long*>(b + 0x20) = (unsigned long)&g_008461cc;
        *reinterpret_cast<unsigned long*>(b + 0x24) = (unsigned long)&g_008461bc;
        *reinterpret_cast<unsigned long*>(b + 0x44) = (unsigned long)&g_008461ac;
        *reinterpret_cast<unsigned long*>(b + 0x64) = (unsigned long)&g_0084619c;
        *reinterpret_cast<unsigned long*>(b + 0x84) = (unsigned long)&g_0084618c;
        *reinterpret_cast<unsigned long*>(b + 0xa4) = (unsigned long)&g_0084617c;
        *reinterpret_cast<unsigned long*>(b + 0xc4) = (unsigned long)&g_0084616c;
    }
};

// INFERRED: the service object at 0x973e8c; vtable slot 3 registers the stand.
struct Local_0062ccd0_Service {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void registerStand(void* p, const bool* flag) = 0;
};

extern Local_0062ccd0_Service* g_00973e8c;

struct Local_0062ccd0_Stand : Local_0062ccd0_Base {
    Local_0062ccd0_Setup setup;
    Local_0062ccd0_Tool tool;
    __forceinline Local_0062ccd0_Stand() : Local_0062ccd0_Base(), setup(this), tool() {
        {
            std::string name("FlagStandService");
            setName(name);
        }
        bool enabled = false;
        g_00973e8c->registerStand(reinterpret_cast<unsigned char*>(this) + 0x14, &enabled);
    }
};

extern "C" Local_0062ccd0_Stand* __fastcall fn_0062ccd0(Local_0062ccd0_Stand* self, int unusedEdx)
{
    return new (self) Local_0062ccd0_Stand();
}

#include <typeinfo>

// INFERRED: 0x009329e0 is the type_info object of the stored functor type
// (boost::function-style functor manager for a trivially copyable 8-byte functor).
extern "C" const std::type_info g_typeinfo_009329e0;

// INFERRED: arguments are (in, out, op) with op: 0 = clone, 1 = move/no-op,
// 2 = check type (in holds a type_info*), 3 = get type.
extern "C" void fn_0045c410(void** in, void** out, int op)
{
    if (op == 3)
    {
        *(const std::type_info**)out = &g_typeinfo_009329e0;
        return;
    }
    if (op == 0)
    {
        if (out)
        {
            out[0] = in[0];
            out[1] = in[1];
        }
        return;
    }
    if (op == 1)
        return;

    const std::type_info* t = (const std::type_info*)in[0];
    if (*t == g_typeinfo_009329e0)
        in[0] = out;
    else
        in[0] = 0;
}

extern "C" char g_00838578[];   // INFERRED: unnamed global at 0x00838578 in the original
extern "C" char g_00838588[];   // INFERRED: unnamed global at 0x00838588 in the original
extern "C" char g_00838598[];   // INFERRED: unnamed global at 0x00838598 in the original
extern "C" char g_008385a8[];   // INFERRED: unnamed global at 0x008385a8 in the original
extern "C" char g_008385b8[];   // INFERRED: unnamed global at 0x008385b8 in the original
extern "C" char g_008385c8[];   // INFERRED: unnamed global at 0x008385c8 in the original
extern "C" char g_008385d8[];   // INFERRED: unnamed global at 0x008385d8 in the original
extern "C" char g_008385e0[];   // INFERRED: unnamed global at 0x008385e0 in the original
extern "C" char g_008385e8[];   // INFERRED: unnamed global at 0x008385e8 in the original
extern "C" char g_008385f4[];   // INFERRED: unnamed global at 0x008385f4 in the original
// INFERRED: object is a multi-vtable class (vtables at 0x00,0x10,0x14,0x20,0x24,0x44,0x64,0x84,0xa4,0xc4); this is a destructor-style vtable reset followed by a tail call to the base-class routine.
extern "C" void fn_005bf0d0(void* self);

struct Local_005bf1f0
{
    unsigned long data[0x31];
};

extern "C" unsigned long g_0096dd10;

extern "C" void fn_005bf1f0(Local_005bf1f0* self)
{
    self->data[0] = ((int)&g_008385f4);
    self->data[4] = ((int)&g_008385e8);
    self->data[5] = ((int)&g_008385e0);
    self->data[8] = ((int)&g_008385d8);
    self->data[9] = ((int)&g_008385c8);
    self->data[17] = ((int)&g_008385b8);
    self->data[25] = ((int)&g_008385a8);
    self->data[33] = ((int)&g_00838598);
    self->data[41] = ((int)&g_00838588);
    self->data[49] = ((int)&g_00838578);
    g_0096dd10 = 0;
    fn_005bf0d0(self);
}

// INFERRED: target is a bare tail-jump thunk to 0x0051b6b0; signature unknown, cdecl passthrough.
extern "C" void fn_0051b6b0();

extern "C" void fn_0051e380()
{
    fn_0051b6b0();
}
