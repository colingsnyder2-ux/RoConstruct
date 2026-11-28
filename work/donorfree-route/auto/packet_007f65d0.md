You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_007f65d0 at 0x007f65d0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
007f65d0 push ebx
007f65d1 push ebp
007f65d2 push esi
007f65d3 push edi
007f65d4 push 4
007f65d6 sub esp, 0xc
007f65d9 mov eax, esp
007f65db mov ecx, 0x5dc2f0
007f65e0 mov dword ptr [eax], ecx
007f65e2 mov edx, 0xfffffeb4
007f65e7 mov dword ptr [eax + 4], edx
007f65ea sub esp, 0xc
007f65ed xor esi, esi
007f65ef mov dword ptr [eax + 8], esi
007f65f2 mov eax, esp
007f65f4 mov edi, 0x5d7550
007f65f9 mov ebx, edx
007f65fb mov dword ptr [eax], edi
007f65fd push 0x83d828 ; 'Control'
007f6602 xor ebp, ebp
007f6604 mov dword ptr [eax + 4], ebx
007f6607 push 0x83d86c ; 'TargetPoint'
007f660c mov ecx, 0x97a4b0
007f6611 mov dword ptr [eax + 8], ebp
007f6614 call 0x5da640 ; func_005da640
007f6619 push 0x7ff3a0
007f661e call 0x6a17af ; _atexit
007f6623 add esp, 4
007f6626 pop edi
007f6627 pop esi
007f6628 pop ebp
007f6629 pop ebx
007f662a ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_005da640: __thiscall member helper (ecx = object) taking 9 stack arg(s): extern "C" int __fastcall fn_005da640(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs-dll roc_unit_4349f38f33416276.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs-dll roc_unit_4349f38f33416276.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 58.3% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 007f65d0 91 bytes unit=seg_007f0000
candidate _fn_007f65d0 60 bytes: first divergence at insn 0 (007f65d0)
--- target
+++ candidate
@@ -1,33 +1,16 @@
-push ebx
-push ebp
-push esi
-push edi
 push 4
-sub esp, 0xc
-mov eax, esp
+push 0
+push 0xfffffeb4
+push 0
+push 0
+push 0xfffffeb4
+push 0
+push 0
+push 0
+xor edx, edx
 mov ecx, 0
-mov dword ptr [eax], ecx
-mov edx, 0xfffffeb4
-mov dword ptr [eax + 4], edx
-sub esp, 0xc
-xor esi, esi
-mov dword ptr [eax + 8], esi
-mov eax, esp
-mov edi, 0
-mov ebx, edx
-mov dword ptr [eax], edi
-push 0
-xor ebp, ebp
-mov dword ptr [eax + 4], ebx
-push 0
-mov ecx, 0
-mov dword ptr [eax + 8], ebp
 call <out>
 push 0
 call <out>
-add esp, 4
-pop edi
-pop esi
-pop ebp
-pop ebx
+pop ecx
 ret 

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <stdlib.h>

extern "C" void fn_005dc2f0();
extern "C" void fn_005d7550();
extern "C" void fn_007ff3a0();

extern "C" int __fastcall fn_005da640(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);

// INFERRED: global object constructed at 0x0097a4b0 (static property descriptor)
extern char g_0097a4b0[];

extern "C" void fn_007f65d0()
{
    // INFERRED: the two 12-byte by-value arguments are {function, adjustor, 0} records,
    // passed flattened as three ints each.
    fn_005da640(g_0097a4b0, 0,
                (int)"TargetPoint", (int)"Control",
                (int)&fn_005d7550, -332, 0,
                (int)&fn_005dc2f0, -332, 0,
                4);
    atexit((void (__cdecl *)())fn_007ff3a0);
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.