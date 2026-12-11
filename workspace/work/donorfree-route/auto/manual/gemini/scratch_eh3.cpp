// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" void __fastcall fn_005107a0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005cc120(void* self, int unusedEdx);
extern "C" char g_0083a5d8[];
extern "C" char g_0083a5e8[];
extern "C" char g_0083a5f8[];
extern "C" char g_0083a608[];
extern "C" char g_0083a618[];
extern "C" char g_0083a628[];
extern "C" char g_0083a638[];
extern "C" char g_0083a640[];
extern "C" char g_0083a648[];
extern "C" char g_0083a654[];

struct Ctrl {
    virtual void unused() {}
    virtual void dispose() {}
    virtual void destroy() {}
    volatile long strong;
    volatile long weak;
};
struct Shared {
    void* object;
    Ctrl* volatile control;
};
struct Local {
    volatile unsigned long table0;
    char pad04[0x0c];
    volatile unsigned long table10, table14;
    char pad18[8];
    volatile unsigned long table20, table24;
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
    char member[0xac];       // 0x130
    char pad134[0xa8];
    Shared shared;           // control at 0x1e0
};

struct BaseGuard {
    Local* s;
    __forceinline ~BaseGuard() { fn_005cc120(s, 0); }
};
struct MemberGuard {
    Local* s;
    __forceinline ~MemberGuard() { fn_005107a0(&s->member, 0); }
};
struct SharedGuard {
    Local* s;
    __forceinline ~SharedGuard() {
        Ctrl* p = s->shared.control;
        if (p) {
            if (_InterlockedDecrement(&p->strong) == 0) {
                p->dispose();
                if (_InterlockedDecrement(&p->weak) == 0) p->destroy();
            }
        }
    }
};

extern "C" void __fastcall fn_005cdbf0(Local* self, int unusedEdx)
{
    BaseGuard bg = { self };       // destroyed last (state -1)
    MemberGuard mg = { self };     // destroyed second (state 0)
    self->table0 = (unsigned long)&g_0083a654;
    self->table10 = (unsigned long)&g_0083a648;
    self->table14 = (unsigned long)&g_0083a640;
    self->table20 = (unsigned long)&g_0083a638;
    self->table24 = (unsigned long)&g_0083a628;
    self->table44 = (unsigned long)&g_0083a618;
    self->table64 = (unsigned long)&g_0083a608;
    self->table84 = (unsigned long)&g_0083a5f8;
    self->tableA4 = (unsigned long)&g_0083a5e8;
    self->tableC4 = (unsigned long)&g_0083a5d8;
    SharedGuard sg = { self };     // destroyed first (state 1)
    (void)bg; (void)mg; (void)sg;
}
