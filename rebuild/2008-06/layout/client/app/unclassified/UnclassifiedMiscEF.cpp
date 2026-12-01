// INFERRED: no headers were available, so the layout is a local analog. Bases are
// polymorphic subobjects at the offsets that the vtable stores in the disassembly write to.
namespace RBX {
extern char* sScript;
class Script;
class Instance;

namespace Stats {
class Item {
public:
    Item();
    virtual ~Item();
    char pad[0x0c];
};
}

struct B10 { virtual void f10(); };
struct B14 { virtual void f14(); };
struct B20 { virtual void f20(); };
struct B24 { virtual void f24(); char p[0x1c]; };
struct B44 { virtual void f44(); char p[0x1c]; };
struct B64 { virtual void f64(); char p[0x1c]; };
struct B84 { virtual void f84(); char p[0x1c]; };
struct BA4 { virtual void fa4(); char p[0x1c]; };
struct BC4 { virtual void fc4(); char p[0x1c]; };

template<class T, class Base, char*& Name>
class FactoryProduct : public Stats::Item {
protected:
    FactoryProduct();
    B10 b10; B14 b14; B20 b20; B24 b24; B44 b44; B64 b64; B84 b84; BA4 ba4; BC4 bc4;
};

template<class T, class Base, char*& Name>
FactoryProduct<T, Base, Name>::FactoryProduct() : Stats::Item() {}

template class FactoryProduct<Script, Instance, sScript>;
}

// 0044ce20 (registry placeholder func_0044ce20, 69 B): identified in batch 49, no body here.
// The earlier stub (an empty CRobloxModule::f(CTarget*) with a "MATCH" banner) never compiled and was not this
// function, so it was removed.
// Identity evidence:
//   * CRobloxApp's message map holds AFX_MSGMAP_ENTRY {0x111 WM_COMMAND, 0xffffffff CN_UPDATE_COMMAND_UI, 0x80f1,
//     0x80f1, 0x41 AfxSigCmdUI, 0044ce20} at 00816d48 (pfn at 00816d5c), and the next entry {0x111, 0 CN_COMMAND,
//     0x8101, 0x8101, 0x39 AfxSigCmd_v, 0044ce70} (pfn at 00816d74).
//   * OpenRBX Client/win/Roblox.cpp has the same pair: ON_UPDATE_COMMAND_UI(0x80f1, FUN_004510b0) and
//     ON_COMMAND(0x8101, FUN_00451100), both CRobloxApp afx_msg members.
//   * The bytes follow FUN_004510b0: switch (DebugSettings::singleton() [00407be0] .errorReporting [+0x134]) {
//     case Prompt (1): if (CApp::hasErrorFiles() [004061e0]) pCmdUI->Enable(TRUE); break;
//     case Report (2): pCmdUI->Enable(TRUE); break; }  (Enable is CCmdUI vtable slot 0, tail-called with 1).
//   * 0044ce70 is FUN_00451100: if (CApp::hasErrorFiles()) switch (errorReporting) { Prompt: CRobloxDHtmlDialog
//     (0x7c, base url + "/Error/ReportDialog.aspx" [00816c24]).DoModal(); Report: CApp::uploadErrorFiles(base url +
//     "/Error/Dmp.ashx" [00816c40]) [00406a80] }.
// Both are CRobloxApp members. CRobloxApp is maintainer-owned and its header does not declare them (their real
// names are unknown), so no body is landed here; see the batch 49 proposals.

extern "C" char g_008232b4[];
extern "C" char g_008232c0[];
extern "C" char g_008232f0[];
extern "C" char g_00823300[];
extern "C" char g_00823310[];
extern "C" char g_00823320[];
extern "C" char g_00823330[];
extern "C" char g_00823340[];
extern "C" char g_00823350[];
extern "C" char g_00823358[];
extern "C" char g_00823360[];
extern "C" char g_0082336c[];
// INFERRED: the object is a multiple-inheritance class whose vtable pointers are reset
// before tail-jumping into the shared base cleanup (fn_004ac830).
// INFERRED: the original takes the object in ecx (thiscall-like), but the ABI check
// classifies it as __cdecl because it has no ret, so it is declared plain cdecl here.
struct Local_004a1580 {
    unsigned int data[78];
};

extern "C" void fn_004ac830(Local_004a1580* self);

extern "C" void fn_004a1580(Local_004a1580* self)
{
    self->data[0]  = (unsigned)g_0082336c;
    self->data[4]  = (unsigned)g_00823360;
    self->data[5]  = (unsigned)g_00823358;
    self->data[8]  = (unsigned)g_00823350;
    self->data[9]  = (unsigned)g_00823340;
    self->data[17] = (unsigned)g_00823330;
    self->data[25] = (unsigned)g_00823320;
    self->data[33] = (unsigned)g_00823310;
    self->data[41] = (unsigned)g_00823300;
    self->data[49] = (unsigned)g_008232f0;
    self->data[76] = (unsigned)g_008232c0;
    self->data[77] = (unsigned)g_008232b4;
    fn_004ac830(self);
}

struct S {
    char pad0[0x10];
    char pad10[0x10];
    char pad20[0x10];
    char pad30[0x14];
    char pad44[0x20];
    char pad64[0x20];
    char pad84[0x20];
    char padA4[0x20];
    char padC4[4];
};

// INFERRED: Instance::Instance(const char*) is thiscall; modeled as stdcall with ecx (this) passed through.
extern "C" void __stdcall fn_0055b960(const char*);

// INFERRED: the unknown vtable-like globals are declared as opaque symbols.
extern "C" char g_008197fc[];
extern "C" char g_008197f0[];
extern "C" char g_008197e8[];
extern "C" char g_008197e0[];
extern "C" char g_008197d0[];
extern "C" char g_008197c0[];
extern "C" char g_008197b0[];
extern "C" char g_008197a0[];
extern "C" char g_00819790[];
extern "C" char g_00819780[];

extern "C" S* __fastcall fn_005a8dd0(S* self, int unusedEdx, const char* name) {
    fn_0055b960(name);
    *(void**)((char*)self + 0x00) = g_008197fc;
    *(void**)((char*)self + 0x10) = g_008197f0;
    *(void**)((char*)self + 0x14) = g_008197e8;
    *(void**)((char*)self + 0x20) = g_008197e0;
    *(void**)((char*)self + 0x24) = g_008197d0;
    *(void**)((char*)self + 0x44) = g_008197c0;
    *(void**)((char*)self + 0x64) = g_008197b0;
    *(void**)((char*)self + 0x84) = g_008197a0;
    *(void**)((char*)self + 0xa4) = g_00819790;
    *(void**)((char*)self + 0xc4) = g_00819780;
    return self;
}

#include <string>
#include <new>
#include <stdlib.h>

// INFERRED: global std::string at 0x97da68 holding "q0adorn"; storage defined elsewhere
extern std::string g_0097dad4;

// INFERRED: atexit destructor stub for g_0097dad4 at 0x801470
extern "C" void __cdecl fn_00801450(void);

extern "C" void __cdecl fn_007f8fb0(void)
{
    new (&g_0097dad4) std::string("q0adorn");
    atexit(fn_00801450);
}

#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)

// INFERRED: minimal local stand-ins for boost::shared_ptr<RBX::Instance> and function_buffer.
// vtable slot 1 (+4) is dispose and slot 2 (+8) is destroy, so slot 0 is a destructor.
struct sp_counted_base2 {
    virtual ~sp_counted_base2() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count_;
    long weak_count_;
};

struct Instance;

struct InstancePtr {
    Instance* px;
    sp_counted_base2* pn;

    InstancePtr(const InstancePtr& o) : px(o.px), pn(o.pn) {
        if (pn) _InterlockedIncrement(&pn->use_count_);
    }
    ~InstancePtr() {
        if (pn) {
            if (_InterlockedDecrement(&pn->use_count_) == 0) {
                pn->dispose();
                if (_InterlockedDecrement(&pn->weak_count_) == 0)
                    pn->destroy();
            }
        }
    }
};

// INFERRED: the bound FlagStand* is at offset 0x10 of the function buffer.
struct function_buffer {
    char pad[0x10];
    int obj;
};

// INFERRED: thiscall on the bind_t's mf1 (ecx), args (FlagStand*, shared_ptr<Instance> by value).
extern "C" int __fastcall fn_005d2180(void* self, int unusedEdx, int a1, InstancePtr a2);

// INFERRED: destroys the by-value shared_ptr parameter on exit (callee-destroyed arg).
struct ParamGuard {
    InstancePtr* p;
    ~ParamGuard() { p->~InstancePtr(); }
};

// INFERRED: real signature is cdecl invoke(function_buffer&, shared_ptr<Instance>);
// declared per the required ABI and the stack arguments are read relative to the return address.
extern "C" void __fastcall fn_0063cc30(void* self, int unusedEdx)
{
    char* ra = (char*)_AddressOfReturnAddress();
    function_buffer& buf = **(function_buffer**)(ra + 4);
    InstancePtr* a0 = (InstancePtr*)(ra + 8);
    ParamGuard guard = { a0 };
    fn_005d2180(&buf, 0, buf.obj, *a0);
}

// INFERRED: file-local layout; offsets taken from the disassembly (multiple-inheritance vptrs at 0, 0x20, 0x10c).
struct Local_0043d6c0 {
    char pad[0x130];
    int field130;
    int field134;
    int field138;
};

extern "C" void __fastcall fn_0043c020(Local_0043d6c0* self, int unusedEdx, int a, int b);

extern "C" Local_0043d6c0* __fastcall fn_0043d6c0(Local_0043d6c0* self, int unusedEdx, int a, int b) {
    // edx passed through untouched: the original callee is plain __thiscall, so no edx setup is emitted.
    fn_0043c020(self, unusedEdx, a, b);
    self->field138 = 0;
    self->field134 = 0;
    self->field130 = 0;
    *(int*)self = 0x81497c;
    *(int*)((char*)self + 0x20) = 0x81491c;
    *(int*)((char*)self + 0x10c) = 0x814914;
    return self;
}
