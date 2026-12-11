You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?classDescriptor@?$Described@VInstance@RBX@@$1?sInstance@2@3QBDBVDescribedBase@Reflection@2@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ at 0x0049e9a0   (demangled: public: static class RBX::Reflection::ClassDescriptor & __cdecl RBX::Reflection::Described<class RBX::Instance,&char const * const RBX::sInstance,class RBX::Reflection::DescribedBase>::classDescriptor(void))
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0049e9a0 mov eax, dword ptr fs:[0]
0049e9a6 push -1
0049e9a8 push 0x7c762e
0049e9ad push eax
0049e9ae mov eax, 1
0049e9b3 mov dword ptr fs:[0], esp
0049e9ba test byte ptr [0x970798], al
0049e9c0 jne 0x49e9f2
0049e9c2 or dword ptr [0x970798], eax
0049e9c8 push 0x82f7d8 ; 'ServiceProvider'
0049e9cd mov dword ptr [esp + 0xc], 0
0049e9d5 call 0x40ad80 ; ?classDescriptor@?$Described@VInstance@RBX@@$1?sInstance@2@3QBDBVDescribedBase@Reflection@
0049e9da push eax
0049e9db mov ecx, 0x9706d8
0049e9e0 call 0x5708f0 ; ??0ClassDescriptor@Reflection@RBX@@QAE@AAV012@PBD@Z
0049e9e5 push 0x7fba80
0049e9ea call 0x6a17af ; _atexit
0049e9ef add esp, 4
0049e9f2 mov ecx, dword ptr [esp]
0049e9f5 mov eax, 0x9706d8
0049e9fa mov dword ptr fs:[0], ecx
0049ea01 add esp, 0xc
0049ea04 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from openrbx-client App/script/Script.cpp, real name ?classDescriptor@?$Described@VInstance@RBX@@$1?sInstance@2@3QBDBVDescribedBase@Reflection@2@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0049e9a0  unit: RBX::Network::AbuseReporter::Udata::?$sp_counted_impl_p  size: 101 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0049e9a0
//
// 0049e9a0  64a100000000         mov eax, dword ptr fs:[0]
// 0049e9a6  6aff                 push -1
// 0049e9a8  682e767c00           push 0x7c762e
// 0049e9ad  50                   push eax
// 0049e9ae  b801000000           mov eax, 1
// 0049e9b3  64892500000000       mov dword ptr fs:[0], esp
// 0049e9ba  840598079700         test byte ptr [0x970798], al
// 0049e9c0  7530                 jne 0x49e9f2
// 0049e9c2  090598079700         or dword ptr [0x970798], eax
// 0049e9c8  68d8f78200           push 0x82f7d8
// 0049e9cd  c744240c00000000     mov dword ptr [esp + 0xc], 0
// 0049e9d5  e8a6c3f6ff           call 0x40ad80
// 0049e9da  50                   push eax
// 0049e9db  b9d8069700           mov ecx, 0x9706d8
// 0049e9e0  e80b1f0d00           call 0x5708f0
// 0049e9e5  6880ba7f00           push 0x7fba80
// 0049e9ea  e8c02d2000           call 0x6a17af
// 0049e9ef  83c404               add esp, 4
// 0049e9f2  8b0c24               mov ecx, dword ptr [esp]
// 0049e9f5  b8d8069700           mov eax, 0x9706d8
// 0049e9fa  64890d00000000       mov dword ptr fs:[0], ecx
// 0049ea01  83c40c               add esp, 0xc
// 0049ea04  c3                   ret 
// library openrbx-client/App\script\Script.cpp (function ?classDescriptor@?$Described@VInstance@RBX@@$1?sInstance@2@3QBDBVDescribedBase@Reflection@2@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ)

// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: openrbx-client App/script/Script.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_0049e9a0.cpp(17) : error C2440: 'specialization' : cannot convert from 'const char *const *' to 'const char *'
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: sInstance is `const char* const` (mangled ...$1?sInstance@2@3QBDB), not an array.
// The previous attempt failed because the header's array declaration gave the template
// argument the type const char(*)[]. Instance.h is not included, so that declaration is not seen.
// INFERRED: Described<> body is the usual function-local static built from the base descriptor
// and the class name ('ServiceProvider' string at 0x82f7d8).
#include "reflection/Reflection.h"

namespace RBX {

class Instance;
extern const char* const sInstance;

namespace Reflection {

template<>
ClassDescriptor& Described<Instance, &sInstance, DescribedBase>::classDescriptor()
{
    static ClassDescriptor desc(DescribedBase::classDescriptor(), sInstance);
    return desc;
}

}
}

```
Fix and answer with the full corrected file in one cpp fenced block.