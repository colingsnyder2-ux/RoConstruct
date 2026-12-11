You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_007f25e0 at 0x007f25e0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
007f25e0 mov eax, dword ptr [0x96f020]
007f25e5 mov ecx, dword ptr [0x8024ac] ; MSVCP90!_Inf
007f25eb test al, 1
007f25ed jne 0x7f2627
007f25ef or eax, 1
007f25f2 mov dword ptr [0x96f020], eax
007f25f7 fld qword ptr [ecx]
007f25f9 fstp qword ptr [0x96f018]
007f25ff test al, 1
007f2601 jne 0x7f2627
007f2603 or eax, 1
007f2606 mov dword ptr [0x96f020], eax
007f260b fld qword ptr [ecx]
007f260d fstp qword ptr [0x96f018]
007f2613 test al, 1
007f2615 jne 0x7f2627
007f2617 or eax, 1
007f261a mov dword ptr [0x96f020], eax
007f261f fld qword ptr [ecx]
007f2621 fstp qword ptr [0x96f018]
007f2627 fld qword ptr [0x96f018]
007f262d fst dword ptr [0x973834]
007f2633 fst dword ptr [0x973838]
007f2639 fstp dword ptr [0x97383c]
007f263f ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from g3d-6.09 G3Dcpp/roc_export_2e510945f61df65f.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by tester
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD /fp:fast
// roc-lib: g3d-6.09 G3Dcpp/roc_export_2e510945f61df65f.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 62.5% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 007f25e0 96 bytes unit=seg_007f0000
candidate _fn_007f25e0 112 bytes: first divergence at insn 3 (007f25ed)
--- target
+++ candidate
@@ -2,24 +2,32 @@
 mov ecx, dword ptr [0]
 test al, 1
-jne 0x7f2627
+jne 0x7f2601
+fld qword ptr [ecx]
 or eax, 1
+fst qword ptr [0]
 mov dword ptr [0], eax
+jmp 0x7f2607
+fld qword ptr [0]
+fld st(0)
+test al, 1
+jne 0x7f2621
+fstp st(1)
+or eax, 1
 fld qword ptr [ecx]
-fstp qword ptr [0]
+mov dword ptr [0], eax
+fst qword ptr [0]
+fxch st(1)
+fld st(1)
 test al, 1
-jne 0x7f2627
+jne 0x7f263b
+fstp st(2)
 or eax, 1
+fld qword ptr [ecx]
 mov dword ptr [0], eax
-fld qword ptr [ecx]
-fstp qword ptr [0]
-test al, 1
-jne 0x7f2627
-or eax, 1
-mov dword ptr [0], eax
-fld qword ptr [ecx]
-fstp qword ptr [0]
-fld qword ptr [0]
-fst dword ptr [0]
-fst dword ptr [0]
+fst qword ptr [0]
+fxch st(2)
+fxch st(1)
+fstp dword ptr [0]
+fstp dword ptr [0]
 fstp dword ptr [0]
 ret 

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <limits>

// INFERRED: static initializer for a G3D Vector3 constant (Vector3::inf)
// built from three inlined calls to G3D::inf(). inf() holds a function-local
// static, which explains the repeated guard checks on the guard bit at 0x96f020.
// INFERRED: the three destination floats are x/y/z of a global Vector3 at 0x973834.
extern float g_00973834;
extern float g_00973838;
extern float g_0097383c;

static inline double g3d_inf()
{
    static double i = std::numeric_limits<double>::infinity();
    return i;
}

extern "C" void fn_007f25e0()
{
    // INFERRED: keep the values as doubles and convert to float only at the
    // stores, so the compiler can reuse one load of the static after the guards.
    double a = g3d_inf();
    double b = g3d_inf();
    double c = g3d_inf();
    g_00973834 = (float)a;
    g_00973838 = (float)b;
    g_0097383c = (float)c;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.