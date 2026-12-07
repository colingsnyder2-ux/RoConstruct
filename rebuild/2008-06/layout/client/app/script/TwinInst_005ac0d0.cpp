// 005ac0d0: explicit instantiation of the class the body at 005ac0d0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/CoordinateFrame.h>
#include "lua/LuaBridge.h"
#include <g3d/coordinateframe.h>
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include <boost/any.hpp>

template class RBX::Lua::Bridge<G3D::CoordinateFrame, true>;
template bool RBX::Lua::Bridge<G3D::CoordinateFrame, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::Bridge<G3D::CoordinateFrame, true>::getValue<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::Bridge<G3D::CoordinateFrame, true>::getValue<G3D::CoordinateFrame>(lua_State*, size_t, G3D::CoordinateFrame&);

// 005ac1e0: explicit instantiation of the class the body at 005ac1e0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Color3.h>
#include <g3d/color3.h>

template class RBX::Lua::Bridge<G3D::Color3, true>;
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<G3D::Color3>(lua_State*, size_t, G3D::Color3&);

// 005ac560: explicit instantiation of the class the body at 005ac560 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<boost::shared_ptr<RBX::Reflection::DescribedBase>>(lua_State*, size_t, boost::shared_ptr<RBX::Reflection::DescribedBase>&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<boost::shared_ptr<RBX::Reflection::DescribedBase>>(lua_State*, size_t, boost::shared_ptr<RBX::Reflection::DescribedBase>&);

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

extern "C" int fn_006115b0(int a1, int a2, int a3);
extern "C" int fn_00612280(int a1, int a2);

// INFERRED: global at 0x95b1d4 holds a type-name pointer; string at 0x834370 is 'Enums'
extern int g_0095b1d4;
extern const char g_00834370[];

extern "C" int __cdecl fn_005a9e00(int state)
{
    fn_006115b0(state, 1, g_0095b1d4);
    fn_00612280(state, (int)g_00834370);
    return 1;
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_0092c2d0[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_005ab090(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_0092c2d0)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00935980[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

extern "C" void *__cdecl fn_005ab120(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00935980)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}
