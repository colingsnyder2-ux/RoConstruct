You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0061c2c0 at 0x0061c2c0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0061c2c0 mov eax, dword ptr fs:[0]
0061c2c6 push -1
0061c2c8 push 0x7d9478
0061c2cd push eax
0061c2ce mov dword ptr fs:[0], esp
0061c2d5 sub esp, 0xa4
0061c2db push ebx
0061c2dc push ebp
0061c2dd push esi
0061c2de mov esi, dword ptr [esp + 0xc0]
0061c2e5 cmp dword ptr [esi], 0
0061c2e8 push edi
0061c2e9 jne 0x61c322
0061c2eb push 0x8442c0 ; 'The object has been deleted'
0061c2f0 lea ecx, [esp + 0x30]
0061c2f4 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0061c2fa lea eax, [esp + 0x2c]
0061c2fe push eax
0061c2ff lea ecx, [esp + 0x4c]
0061c303 mov dword ptr [esp + 0xc0], 0
0061c30e call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
0061c313 push 0x8d1bc8
0061c318 lea ecx, [esp + 0x4c]
0061c31c push ecx
0061c31d call 0x6a158c ; __CxxThrowException@8
0061c322 mov edx, dword ptr [esp + 0xc8]
0061c329 push edx
0061c32a call 0x554290 ; ?lookup@Name@RBX@@SAABV12@PBD@Z
0061c32f mov edi, dword ptr [esi]
0061c331 add esp, 4
0061c334 mov ebx, eax
0061c336 mov eax, dword ptr [edi + 8]
0061c339 push ebx
0061c33a lea ecx, [esp + 0x20]
0061c33e push ecx
0061c33f lea ecx, [eax + 8]
0061c342 call 0x61ba10 ; ?findDescriptor@?$MemberDescriptorContainer@VPropertyDescriptor@Reflection@RBX@@@Reflectio
0061c347 mov ecx, dword ptr [eax]
0061c349 mov edx, dword ptr [eax + 4]
0061c34c mov eax, dword ptr [esi]
0061c34e mov dword ptr [esp + 0x10], edi
0061c352 mov edi, dword ptr [eax + 8]
0061c355 mov ebp, dword ptr [edi + 0x18]
0061c358 mov dword ptr [esp + 0x14], ecx
0061c35c mov dword ptr [esp + 0x18], edx
0061c360 cmp dword ptr [edi + 0x14], ebp
0061c363 jbe 0x61c36f
0061c365 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0061c36b mov ecx, dword ptr [esp + 0x14]
0061c36f mov edi, dword ptr [edi + 8]
0061c372 test ecx, ecx
0061c374 je 0x61c37a
0061c376 cmp ecx, edi
0061c378 je 0x61c380
0061c37a call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0061c380 cmp dword ptr [esp + 0x18], ebp
0061c384 je 0x61c3d4
0061c386 mov esi, dword ptr [esp + 0xcc]
0061c38d lea eax, [esp + 0x1c]
0061c391 push eax
0061c392 lea ecx, [esp + 0x14]
0061c396 call 0x4174b0 ; ??DIterator@?$MemberDescriptorContainer@VPropertyDescriptor@Reflection@RBX@@@Reflection@RB
0061c39b mov edx, dword ptr [eax]
0061c39d sub esp, 8
0061c3a0 mov ecx, esp
0061c3a2 mov dword ptr [ecx], edx
0061c3a4 mov eax, dword ptr [eax + 4]
0061c3a7 mov dword ptr [esp + 0x30], esp
0061c3ab mov dword ptr [ecx + 4], eax
0061c3ae call 0x61abe0 ; func_0061abe0
0061c3b3 add esp, 8
0061c3b6 mov eax, 1
0061c3bb mov ecx, dword ptr [esp + 0xb4]
0061c3c2 pop edi
0061c3c3 pop esi
0061c3c4 pop ebp
0061c3c5 mov dword ptr fs:[0], ecx
0061c3cc pop ebx
0061c3cd add esp, 0xb0
0061c3d3 ret
0061c3d4 mov edi, dword ptr [esi]
0061c3d6 mov eax, dword ptr [edi + 8]
0061c3d9 push ebx
0061c3da lea ecx, [esp + 0x20]
0061c3de push ecx
0061c3df lea ecx, [eax + 0x70]
0061c3e2 call 0x61ba10 ; ?findDescriptor@?$MemberDescriptorContainer@VPropertyDescriptor@Reflection@RBX@@@Reflectio
0061c3e7 mov ecx, dword ptr [eax]
0061c3e9 mov edx, dword ptr [eax + 4]
0061c3ec mov eax, dword ptr [esi]
0061c3ee mov dword ptr [esp + 0x10], edi
0061c3f2 mov edi, dword ptr [eax + 8]
0061c3f5 mov ebp, dword ptr [edi + 0x80]
0061c3fb mov dword ptr [esp + 0x14], ecx
0061c3ff mov dword ptr [esp + 0x18], edx
0061c403 cmp dword ptr [edi + 0x7c], ebp
0061c406 jbe 0x61c412
0061c408 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0061c40e mov ecx, dword ptr [esp + 0x14]
0061c412 mov edi, dword ptr [edi + 0x70]
0061c415 test ecx, ecx
0061c417 je 0x61c41d
0061c419 cmp ecx, edi
0061c41b je 0x61c423
0061c41d call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0061c423 cmp dword ptr [esp + 0x18], ebp
0061c427 je 0x61c4a3
0061c429 lea eax, [esp + 0x1c]
0061c42d push eax
0061c42e lea ecx, [esp + 0x14]
0061c432 call 0x4174b0 ; ??DIterator@?$MemberDescriptorContainer@VPropertyDescriptor@Reflection@RBX@@@Reflection@RB
0061c437 mov edi, dword ptr [eax]
0061c439 mov esi, dword ptr [esp + 0xcc]
0061c440 push edi
0061c441 push esi
0061c442 call 0x612410 ; ?lua_pushlightuserdata@@YAXPAUlua_State@@PAX@Z
0061c447 push 0xffffd8ef
0061c44c push esi
0061c44d call 0x6124f0 ; func_006124f0
0061c452 push -1
0061c454 push esi
0061c455 call 0x611e00 ; func_00611e00
0061c45a add esp, 0x18
0061c45d test eax, eax
0061c45f jne 0x61c3b6
0061c465 push -2
0061c467 push esi
0061c468 call 0x611c20 ; ?lua_settop@@YAXPAUlua_State@@H@Z
0061c46d push edi
0061c46e push esi
0061c46f call 0x612410 ; ?lua_pushlightuserdata@@YAXPAUlua_State@@PAX@Z
0061c474 push 1
0061c476 push 0x61c0e0
0061c47b push esi
0061c47c call 0x612350 ; func_00612350
0061c481 push edi
0061c482 push esi
0061c483 call 0x612410 ; ?lua_pushlightuserdata@@YAXPAUlua_State@@PAX@Z
0061c488 push -2
0061c48a push esi
0061c48b call 0x611dd0 ; func_00611dd0
0061c490 push 0xffffd8ef
0061c495 push esi
0061c496 call 0x612680 ; func_00612680
0061c49b add esp, 0x34
0061c49e jmp 0x61c3b6
0061c4a3 mov ecx, dword ptr [esi]
0061c4a5 push ebx
0061c4a6 lea edx, [esp + 0x14]
0061c4aa push edx
0061c4ab call 0x61bb30 ; ?findSignal@DescribedBase@Reflection@RBX@@QAE?AVIterator@?$MemberDescriptorContainer@VSign
0061c4b0 mov ecx, dword ptr [esi]
0061c4b2 lea eax, [esp + 0x1c]
0061c4b6 push eax
0061c4b7 call 0x61bb00 ; ?signals_end@DescribedBase@Reflection@RBX@@QAE?AVIterator@?$MemberDescriptorContainer@VSig
0061c4bc mov edi, eax
0061c4be mov eax, dword ptr [esp + 0x14]
0061c4c2 test eax, eax
0061c4c4 je 0x61c4cb
0061c4c6 cmp eax, dword ptr [edi + 4]
0061c4c9 je 0x61c4d1
0061c4cb call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0061c4d1 mov ecx, dword ptr [esp + 0x18]
0061c4d5 cmp ecx, dword ptr [edi + 8]
0061c4d8 je 0x61c510
0061c4da lea edx, [esp + 0x1c]
0061c4de push edx
0061c4df lea ecx, [esp + 0x14]
0061c4e3 call 0x4174b0 ; ??DIterator@?$MemberDescriptorContainer@VPropertyDescriptor@Reflection@RBX@@@Reflection@RB
0061c4e8 sub esp, 8
0061c4eb mov eax, esp
0061c4ed mov dword ptr [esp + 0x30], esp
0061c4f1 push eax
0061c4f2 lea ecx, [esp + 0x28]
0061c4f6 call 0x56bd10 ; func_0056bd10
0061c4fb mov ecx, dword ptr [esp + 0xd4]
0061c502 push ecx
0061c503 call 0x5aaac0 ; ?push@?$SharedPtrBridge@VDescribedBase@Reflection@RBX@@@Lua@RBX@@SAXPAUlua_State@@V?$share
0061c508 add esp, 0xc
0061c50b jmp 0x61c3b6
0061c510 mov eax, dword ptr [esi]
0061c512 push 0
0061c514 push 0x92907c
0061c519 push 0x9291fc
0061c51e push 0
0061c520 push eax
0061c521 call 0x6a17c6 ; ___RTDynamicCast
0061c526 mov ebp, eax
0061c528 add esp, 0x14
0061c52b test ebp, ebp
0061c52d je 0x61c5c2
0061c533 mov edx, dword ptr [esp + 0xc8]
0061c53a push edx
0061c53b lea ecx, [esp + 0x30]
0061c53f call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0061c545 lea eax, [esp + 0x2c]
0061c549 push eax
0061c54a mov ecx, ebp
0061c54c mov dword ptr [esp + 0xc0], 1
0061c557 call 0x557950 ; ?findFirstChildByName@Instance@RBX@@QBEPAV12@ABV?$basic_string@DU?$char_traits@D@std@@V?$a
0061c55c lea ecx, [esp + 0x2c]
0061c560 mov edi, eax
0061c562 mov dword ptr [esp + 0xbc], 0xffffffff
0061c56d call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0061c573 test edi, edi
0061c575 je 0x61c5c2
0061c577 lea ecx, [esp + 0x1c]
0061c57b push edi
0061c57c push ecx
0061c57d call 0x618a40 ; ??$shared_from@VPartInstance@RBX@@@RBX@@YA?AV?$shared_ptr@VPartInstance@RBX@@@boost@@PAVPa
0061c582 mov ecx, esp
0061c584 mov dword ptr [esp + 0x30], esp
0061c588 push eax
0061c589 mov dword ptr [esp + 0xc8], 2
0061c594 call 0x559a20 ; ??$?0VInstance@RBX@@@?$shared_ptr@VDescribedBase@Reflection@RBX@@@boost@@QAE@ABV?$shared_p
0061c599 mov edx, dword ptr [esp + 0xd4]
0061c5a0 push edx
0061c5a1 call 0x5aa730 ; ?push@?$SharedPtrBridge@VDescribedBase@Reflection@RBX@@@Lua@RBX@@SAXPAUlua_State@@V?$share
0061c5a6 add esp, 0xc
0061c5a9 lea ecx, [esp + 0x1c]
0061c5ad mov dword ptr [esp + 0xbc], 0xffffffff
0061c5b8 call 0x600660 ; ??1?$shared_ptr@VChatEnter@@@boost@@QAE@XZ
0061c5bd jmp 0x61c3b6
0061c5c2 call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
0061c5c7 mov edi, dword ptr [esp + 0xc8]
0061c5ce cmp eax, ebx
0061c5d0 jne 0x61c690
0061c5d6 push edi
0061c5d7 lea ecx, [esp + 0x30]
0061c5db call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0061c5e1 cmp dword ptr [esp + 0x44], 0x10
0061c5e6 mov ebx, dword ptr [esp + 0x30]
0061c5ea mov dword ptr [esp + 0xbc], 3
0061c5f5 jae 0x61c5fb
0061c5f7 lea ebx, [esp + 0x30]
0061c5fb movsx eax, byte ptr [edi]
0061c5fe push eax
0061c5ff call dword ptr [0x8027f8] ; MSVCR90!toupper
0061c605 mov byte ptr [ebx], al
0061c607 mov eax, dword ptr [esp + 0x34]
0061c60b mov ebx, 0x10
0061c610 add esp, 4
0061c613 cmp dword ptr [esp + 0x44], ebx
0061c617 jae 0x61c61d
0061c619 lea eax, [esp + 0x30]
0061c61d mov cl, byte ptr [eax]
0061c61f cmp cl, byte ptr [edi]
0061c621 je 0x61c679
0061c623 lea edx, [esp + 0x2c]
0061c627 push edx
0061c628 call 0x554180 ; func_00554180
0061c62d add esp, 4
0061c630 mov ecx, eax
0061c632 call 0x496350 ; ?empty@Name@RBX@@QBE_NXZ
0061c637 test al, al
0061c639 jne 0x61c679
0061c63b mov eax, dword ptr [esp + 0x30]
0061c63f cmp dword ptr [esp + 0x44], ebx
0061c643 jae 0x61c649
0061c645 lea eax, [esp + 0x30]
0061c649 mov ecx, dword ptr [esp + 0xcc]
0061c650 push ecx
0061c651 push eax
0061c652 push esi
0061c653 call 0x61c2c0 ; func_0061c2c0
0061c658 add esp, 0xc
0061c65b lea ecx, [esp + 0x2c]
0061c65f mov esi, eax
0061c661 mov dword ptr [esp + 0xbc], 0xffffffff
0061c66c call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0061c672 mov eax, esi
0061c674 jmp 0x61c3bb
0061c679 lea ecx, [esp + 0x2c]
0061c67d mov dword ptr [esp + 0xbc], 0xffffffff
0061c688 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0061c68e jmp 0x61c695
0061c690 mov ebx, 0x10
0061c695 mov edx, dword ptr [ebp + 0x10]
0061c698 mov eax, dword ptr [edx + 4]
0061c69b lea ecx, [ebp + 0x10]
0061c69e call eax
0061c6a0 cmp dword ptr [eax + 0x1c], ebx
0061c6a3 jb 0x61c6aa
0061c6a5 mov eax, dword ptr [eax + 8]
0061c6a8 jmp 0x61c6ad
0061c6aa add eax, 8
0061c6ad push eax
0061c6ae push edi
0061c6af lea ecx, [esp + 0xa0]
0061c6b6 push 0x8442a0 ; '%s is not a valid member of %s'
0061c6bb push ecx
0061c6bc call 0x509b10 ; ?format@G3D@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PBDZZ
0061c6c1 add esp, 0x10
0061c6c4 push eax
0061c6c5 lea ecx, [esp + 0x74]
0061c6c9 mov dword ptr [esp + 0xc0], 4
0061c6d4 call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
0061c6d9 push 0x8d1bc8
0061c6de lea edx, [esp + 0x74]
0061c6e2 push edx
0061c6e3 call 0x6a158c ; __CxxThrowException@8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006124f0: cdecl (caller pops), 2 arg(s): extern "C" int fn_006124f0(int a1, int a2);
fn_00611e00: cdecl (caller pops), 2 arg(s): extern "C" int fn_00611e00(int a1, int a2);
fn_00612350: cdecl (caller pops), 3 arg(s): extern "C" int fn_00612350(int a1, int a2, int a3);
fn_00611dd0: cdecl (caller pops), 2 arg(s): extern "C" int fn_00611dd0(int a1, int a2);
fn_00612680: cdecl (caller pops), 2 arg(s): extern "C" int fn_00612680(int a1, int a2);
fn_0056bd10: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0056bd10(void* self, int unusedEdx, int a1);
fn_00554180: cdecl (caller pops), 1 arg(s): extern "C" int fn_00554180(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
0x0061abe0: static void pushLuaValue(ConstProperty p, lua_State* L)   (defined in LuaBridge2008Instance.cpp; headers LuaBridge2008/LuaSignalBridge2008.h, LuaBridge2008/LuaEnumBridge2008.h, LuaBridge2008/LuaArguments2008.h)
0x0061c2c0: int ObjectBridge::on_index(const boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)   (defined in LuaBridge2008Instance.cpp; headers LuaBridge2008/LuaSignalBridge2008.h, LuaBridge2008/LuaEnumBridge2008.h, LuaBridge2008/LuaArguments2008.h)
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs-dll roc_claudeM_1feff24e20b19cb1.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by coldek
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs-dll roc_claudeM_1feff24e20b19cb1.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_0061c2c0.cpp(50) : error C2509: 'on_index' : member function not declared in 'RBX::Lua::ObjectBridge'
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <stdexcept>
#include <ctype.h>
#include <boost/shared_ptr.hpp>
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "v8tree/Instance.h"

using namespace RBX;
using namespace RBX::Reflection;
using namespace RBX::Lua;

// INFERRED: local declaration of G3D::format to avoid depending on an unknown header path
namespace G3D {
    std::string format(const char* fmt, ...);
}

// INFERRED: unknown callees, declared with the fixed fn_ convention
extern "C" int fn_006124f0(int a1, int a2);
extern "C" int fn_00611e00(int a1, int a2);
extern "C" int fn_00612350(int a1, int a2, int a3);
extern "C" int fn_00611dd0(int a1, int a2);
extern "C" int fn_00612680(int a1, int a2);
extern "C" int __fastcall fn_0056bd10(void* self, int unusedEdx, int a1);
extern "C" const RBX::Name* fn_00554180(const std::string* s);
extern "C" int fn_0061c0e0(lua_State* L);

// INFERRED: raw reflection iterator / property layouts (headers not visible)
struct RawIter3 { void* a; void* b; void* c; };
struct RawPair  { void* a; void* b; };
struct RawProp  { int a; int b; };
struct SignalHolder98 { int a; int b; };

// INFERRED: reflection helper functions declared with fn_ convention
extern "C" RawPair* __fastcall fn_0061ba10(void* container, int unusedEdx, RawIter3* out, const Name* n);
extern "C" int* __fastcall fn_004174b0(void* it, int unusedEdx, void* out);
extern "C" RawIter3* __fastcall fn_0061bb30(void* self, int unusedEdx, RawIter3* out, const Name* n);
extern "C" RawIter3* __fastcall fn_0061bb00(void* self, int unusedEdx, RawIter3* out);
// INFERRED: pushLuaValue is a static function with a custom convention in the original
extern "C" void fn_0061abe0(RawProp p, lua_State* L);

typedef void* (__thiscall *GetDescriptorFn)(void*);

namespace RBX {
namespace Lua {

int ObjectBridge::on_index(const boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
    if (!object.get())
        throw std::runtime_error(std::string("The object has been deleted"));

    const Name& n = Name::lookup(name);
    char* obj = (char*)object.get();

    // instance properties
    {
        char* desc = *(char**)(obj + 8);
        void* end = *(void**)(desc + 0x18);
        RawIter3 tmp;
        RawPair* r = fn_0061ba10(desc + 8, 0, &tmp, &n);
        RawIter3 it;
        it.a = obj;
        it.b = r->a;
        it.c = r->b;
        if (it.c != end)
        {
            RawIter3 tmp2;
            int* v = fn_004174b0(&it, 0, &tmp2);
            RawProp p;
            p.a = v[0];
            p.b = v[1];
            fn_0061abe0(p, L);
            return 1;
        }
    }

    // class-level (static) properties
    {
        char* desc = *(char**)(obj + 8);
        void* end = *(void**)(desc + 0x80);
        RawIter3 tmp;
        RawPair* r = fn_0061ba10(desc + 0x70, 0, &tmp, &n);
        RawIter3 it;
        it.a = obj;
        it.b = r->a;
        it.c = r->b;
        if (it.c != end)
        {
            RawIter3 tmp2;
            int* v = fn_004174b0(&it, 0, &tmp2);
            void* key = (void*)v[0];
            lua_pushlightuserdata(L, key);
            fn_006124f0((int)L, -10001);
            if (fn_00611e00((int)L, -1))
                return 1;
            lua_settop(L, -2);
            lua_pushlightuserdata(L, key);
            fn_00612350((int)L, (int)&fn_0061c0e0, 1);
            lua_pushlightuserdata(L, key);
            fn_00611dd0((int)L, -2);
            fn_00612680((int)L, -10001);
            return 1;
        }
    }

    // signals
    {
        RawIter3 it;
        RawIter3 e;
        fn_0061bb30(obj, 0, &it, &n);
        fn_0061bb00(obj, 0, &e);
        if (it.c != e.c)
        {
            RawIter3 tmp2;
            int* v = fn_004174b0(&it, 0, &tmp2);
            int copy[2];
            copy[0] = v[0];
            copy[1] = v[1];
            SignalHolder98 h;
            fn_0056bd10(&h, 0, (int)copy);
            SharedPtrBridge<DescribedBase>::push(L, *(boost::shared_ptr<DescribedBase>*)&h);
            return 1;
        }
    }

    // children
    Instance* instance = dynamic_cast<Instance*>(object.get());
    if (instance)
    {
        Instance* child = instance->findFirstChildByName(std::string(name));
        if (child)
        {
            boost::shared_ptr<DescribedBase> p(shared_from<PartInstance>(static_cast<PartInstance*>(child)));
            SharedPtrBridge<DescribedBase>::push(L, p);
            return 1;
        }
    }

    if (&Name::getNullName() == &n)
    {
        std::string s(name);
        s[0] = (char)toupper(name[0]);
        if (s[0] != name[0] && !fn_00554180(&s)->empty())
        {
            return on_index(object, s.c_str(), L);
        }
    }

    // INFERRED: class name lookup through virtual getDescriptor on Instance sub-object
    void* sub = (char*)instance + 0x10;
    GetDescriptorFn f = *(GetDescriptorFn*)(*(char**)sub + 4);
    void* r = f(sub);
    std::string* cname = (std::string*)((char*)r + 8);
    throw std::runtime_error(
        G3D::format("%s is not a valid member of %s", name, cname->c_str()));
}

} // namespace Lua
} // namespace RBX

```
Fix and answer with the full corrected file in one cpp fenced block.