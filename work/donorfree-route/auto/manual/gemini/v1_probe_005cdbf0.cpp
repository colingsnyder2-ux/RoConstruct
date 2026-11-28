// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" int __fastcall fn_005107a0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005cc120(void* self, int unusedEdx);

struct Local_005cdbf0_Control {
    virtual void unused();
    virtual void dispose();
    virtual void destroy();
    volatile long strong;
    volatile long weak;
};

struct Local_005cdbf0_Shared {
    void* object;
    Local_005cdbf0_Control* volatile control;
    __forceinline ~Local_005cdbf0_Shared()
    {
        Local_005cdbf0_Control* p = control;
        if (p) {
            if (_InterlockedDecrement(&p->strong) == 0) {
                p->dispose();
                if (_InterlockedDecrement(&p->weak) == 0)
                    p->destroy();
            }
        }
    }
};

struct Local_005cdbf0_Member {
    char pad[0xac];
    ~Local_005cdbf0_Member();
};

struct Local_005cdbf0_Base {
    volatile unsigned long table0;
    char pad04[0x0c];
    volatile unsigned long table10;
    volatile unsigned long table14;
    char pad18[8];
    volatile unsigned long table20;
    volatile unsigned long table24;
    char pad28[0x1c];
    volatile unsigned long table44;
    char pad48[0x1c];
    volatile unsigned long table64;
    char pad68[0x1c];
    volatile unsigned long table84;
    char pad88[0x1c];
    volatile unsigned long tableA4;
    char padA8[0x1c];
    volatile unsigned long tableC4;
    char padC8[0x68];
    ~Local_005cdbf0_Base();
};

struct Local_005cdbf0_S : Local_005cdbf0_Base {
    Local_005cdbf0_Member member;
    char pad134[0xa8];
    Local_005cdbf0_Shared shared;
    __forceinline ~Local_005cdbf0_S()
    {
        table0 = 0x83a654;
        table10 = 0x83a648;
        table14 = 0x83a640;
        table20 = 0x83a638;
        table24 = 0x83a628;
        table44 = 0x83a618;
        table64 = 0x83a608;
        table84 = 0x83a5f8;
        tableA4 = 0x83a5e8;
        tableC4 = 0x83a5d8;
    }
};

__forceinline void Local_005cdbf0_body(Local_005cdbf0_S* self)
{
    self->table0 = 0x83a654;
    self->table10 = 0x83a648;
    self->table14 = 0x83a640;
    self->table20 = 0x83a638;
    self->table24 = 0x83a628;
    self->table44 = 0x83a618;
    self->table64 = 0x83a608;
    self->table84 = 0x83a5f8;
    self->tableA4 = 0x83a5e8;
    self->tableC4 = 0x83a5d8;
    Local_005cdbf0_Control* p = self->shared.control;
    if (p) {
        if (_InterlockedDecrement(&p->strong) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weak) == 0)
                p->destroy();
        }
    }
    self->member.~Local_005cdbf0_Member();
    self->Local_005cdbf0_Base::~Local_005cdbf0_Base();
}

extern "C" void __fastcall fn_005cdbf0(Local_005cdbf0_S* self, int unusedEdx)
{
    self->~Local_005cdbf0_S();
}

extern "C" void __fastcall candInline(Local_005cdbf0_S* self, int unusedEdx)
{
    Local_005cdbf0_body(self);
}

extern "C" void __fastcall candTry(Local_005cdbf0_S* self, int unusedEdx)
{
    __try {
        __leave;
    } __finally {
        Local_005cdbf0_body(self);
    }
}

extern "C" void __fastcall candGuard(Local_005cdbf0_S* self, int unusedEdx)
{
    struct Local_005cdbf0_Guard {
        Local_005cdbf0_S* p;
        Local_005cdbf0_Guard(Local_005cdbf0_S* q) : p(q) {}
        __forceinline ~Local_005cdbf0_Guard() { Local_005cdbf0_body(p); }
    };
    Local_005cdbf0_Guard guard(self);
}
