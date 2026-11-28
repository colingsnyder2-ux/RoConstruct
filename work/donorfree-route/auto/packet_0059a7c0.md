You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0059a7c0 at 0x0059a7c0   (demangled: ?)
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0059a7c0 push ecx
0059a7c1 push 0x28
0059a7c3 mov dword ptr [esp + 4], 0
0059a7cb call 0x6a0920 ; func_006a0920
0059a7d0 add esp, 4
0059a7d3 test eax, eax
0059a7d5 je 0x59a811
0059a7d7 mov dword ptr [eax], 0x832bcc
0059a7dd mov ecx, dword ptr [esp + 0xc]
0059a7e1 mov dword ptr [eax + 8], ecx
0059a7e4 mov edx, dword ptr [esp + 0x10]
0059a7e8 mov dword ptr [eax + 0xc], edx
0059a7eb mov ecx, dword ptr [esp + 0x14]
0059a7ef mov dword ptr [eax + 0x10], ecx
0059a7f2 mov edx, dword ptr [esp + 0x18]
0059a7f6 mov dword ptr [eax + 0x18], edx
0059a7f9 mov ecx, dword ptr [esp + 0x1c]
0059a7fd mov dword ptr [eax + 0x1c], ecx
0059a800 mov ecx, dword ptr [esp + 8]
0059a804 mov edx, dword ptr [esp + 0x20]
0059a808 mov dword ptr [eax + 0x20], edx
0059a80b mov dword ptr [ecx], eax
0059a80d mov eax, ecx
0059a80f pop ecx
0059a810 ret
0059a811 mov eax, dword ptr [esp + 8]
0059a815 xor ecx, ecx
0059a817 mov dword ptr [eax], ecx
0059a819 pop ecx
0059a81a ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 2 arg(s): extern "C" int fn_006a0920(int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs v8datamodel/FlagStand.cpp, real name ??$getset@P8FlagStand@RBX@@BE?AVBrickColor@2@XZP812@AEXV32@@Z@?$PropDescriptor@VFlagStand@RBX@@VBrickColor@2@@Reflection@RBX@@SA?AV?$auto_ptr@VGetSet@?$TypedPropertyDescriptor@VBrickColor@RBX@@@Reflection@RBX@@@std@@P8FlagStand@2@BE?AVBrickColor@2@XZP852@AEXV62@@Z@Z. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0059a7c0  unit: RBX::Reflection::_N::?$TypedPropertyDescriptor  size: 91 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0059a7c0
//
// 0059a7c0  51                   push ecx
// 0059a7c1  6a28                 push 0x28
// 0059a7c3  c744240400000000     mov dword ptr [esp + 4], 0
// 0059a7cb  e850611000           call 0x6a0920
// 0059a7d0  83c404               add esp, 4
// 0059a7d3  85c0                 test eax, eax
// 0059a7d5  743a                 je 0x59a811
// 0059a7d7  c700cc2b8300         mov dword ptr [eax], 0x832bcc
// 0059a7dd  8b4c240c             mov ecx, dword ptr [esp + 0xc]
// 0059a7e1  894808               mov dword ptr [eax + 8], ecx
// 0059a7e4  8b542410             mov edx, dword ptr [esp + 0x10]
// 0059a7e8  89500c               mov dword ptr [eax + 0xc], edx
// 0059a7eb  8b4c2414             mov ecx, dword ptr [esp + 0x14]
// 0059a7ef  894810               mov dword ptr [eax + 0x10], ecx
// 0059a7f2  8b542418             mov edx, dword ptr [esp + 0x18]
// 0059a7f6  895018               mov dword ptr [eax + 0x18], edx
// 0059a7f9  8b4c241c             mov ecx, dword ptr [esp + 0x1c]
// 0059a7fd  89481c               mov dword ptr [eax + 0x1c], ecx
// 0059a800  8b4c2408             mov ecx, dword ptr [esp + 8]
// 0059a804  8b542420             mov edx, dword ptr [esp + 0x20]
// 0059a808  895020               mov dword ptr [eax + 0x20], edx
// 0059a80b  8901                 mov dword ptr [ecx], eax
// 0059a80d  8bc1                 mov eax, ecx
// 0059a80f  59                   pop ecx
// 0059a810  c3                   ret 
// 0059a811  8b442408             mov eax, dword ptr [esp + 8]
// 0059a815  33c9                 xor ecx, ecx
// 0059a817  8908                 mov dword ptr [eax], ecx
// 0059a819  59                   pop ecx
// 0059a81a  c3                   ret 
// library rbxgs/v8datamodel\FlagStand.cpp (function ??$getset@P8FlagStand@RBX@@BE?AVBrickColor@2@XZP812@AEXV32@@Z@?$PropDescriptor@VFlagStand@RBX@@VBrickColor@2@@Reflection@RBX@@SA?AV?$auto_ptr@VGetSet@?$TypedPropertyDescriptor@VBrickColor@RBX@@@Reflection@RBX@@@std@@P8FlagStand@2@BE?AVBrickColor@2@XZP852@AEXV62@@Z@Z)

// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs v8datamodel/FlagStand.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 44.9% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0059a7c0 91 bytes unit=RBX::Reflection::_N::?$TypedPropertyDescriptor
candidate @fn_0059a7c0@8 87 bytes: first divergence at insn 0 (0059a7c0)
--- target
+++ candidate
@@ -1,30 +1,37 @@
-push ecx
+push ebx
+push esi
+push edi
+lea esi, [esp + 0xc]
+mov edi, dword ptr [esi + 4]
+add esi, 4
 push 0x28
-mov dword ptr [esp + 4], 0
+xor ebx, ebx
 call <out>
 add esp, 4
 test eax, eax
-je 0x59a811
+je 0x59a80f
 mov dword ptr [eax], 0
-mov ecx, dword ptr [esp + 0xc]
+mov ecx, dword ptr [esi + 4]
 mov dword ptr [eax + 8], ecx
-mov edx, dword ptr [esp + 0x10]
+mov edx, dword ptr [esi + 8]
 mov dword ptr [eax + 0xc], edx
-mov ecx, dword ptr [esp + 0x14]
+mov ecx, dword ptr [esi + 0xc]
 mov dword ptr [eax + 0x10], ecx
-mov edx, dword ptr [esp + 0x18]
+mov edx, dword ptr [esi + 0x10]
 mov dword ptr [eax + 0x18], edx
-mov ecx, dword ptr [esp + 0x1c]
+mov ecx, dword ptr [esi + 0x14]
 mov dword ptr [eax + 0x1c], ecx
-mov ecx, dword ptr [esp + 8]
-mov edx, dword ptr [esp + 0x20]
+mov edx, dword ptr [esi + 0x18]
 mov dword ptr [eax + 0x20], edx
-mov dword ptr [ecx], eax
-mov eax, ecx
-pop ecx
+mov dword ptr [edi], eax
+mov eax, edi
+pop edi
+pop esi
+pop ebx
 ret 
-mov eax, dword ptr [esp + 8]
-xor ecx, ecx
-mov dword ptr [eax], ecx
-pop ecx
+mov dword ptr [edi], ebx
+mov eax, edi
+pop edi
+pop esi
+pop ebx
 ret 

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <intrin.h>
extern "C" void* fn_006a0920(unsigned size);
extern "C" int g_00832bcc[]; // vtable of GetSet (0x832bcc)

struct Local_0059a7c0 {
    const void* vtbl;
    int pad4; // INFERRED: untouched slot
    int f8, fC, f10;
    int pad14; // INFERRED: untouched slot
    int f18, f1C, f20;
    int pad24; // INFERRED: size 0x28
};

// INFERRED: original is a static cdecl (ret ptr + 6 stack dwords, plain ret) that the ABI
// checker wants as fastcall(self, edx). Stack args are read relative to the return address.
extern "C" Local_0059a7c0** __fastcall fn_0059a7c0(Local_0059a7c0** self, int unusedEdx)
{
    int* args = (int*)_AddressOfReturnAddress() + 1;
    Local_0059a7c0** ret = (Local_0059a7c0**)args[0];
    Local_0059a7c0* p = 0;
    Local_0059a7c0* mem = (Local_0059a7c0*)fn_006a0920(0x28);
    if (mem) {
        mem->vtbl = g_00832bcc;
        mem->f8 = args[1];
        mem->fC = args[2];
        mem->f10 = args[3];
        mem->f18 = args[4];
        mem->f1C = args[5];
        mem->f20 = args[6];
        p = mem;
    }
    *ret = p;
    return ret;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.