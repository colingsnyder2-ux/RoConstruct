You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_007baf50 at 0x007baf50   (demangled: ?)
Target ABI from its own code: __thiscall, 1 stack argument dword(s) (ret 4). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
007baf50 fldz
007baf52 fld dword ptr [esp + 4]
007baf56 fucom st(1)
007baf58 fnstsw ax
007baf5a fstp st(1)
007baf5c test ah, 0x44
007baf5f jnp 0x7baf86
007baf61 fld1
007baf63 mov eax, ecx
007baf65 fdivrp st(1)
007baf67 fld dword ptr [ecx]
007baf69 fmul st(1)
007baf6b fstp dword ptr [ecx]
007baf6d fld dword ptr [ecx + 4]
007baf70 fmul st(1)
007baf72 fstp dword ptr [ecx + 4]
007baf75 fld dword ptr [ecx + 8]
007baf78 fmul st(1)
007baf7a fstp dword ptr [ecx + 8]
007baf7d fmul dword ptr [ecx + 0xc]
007baf80 fstp dword ptr [ecx + 0xc]
007baf83 ret 4
007baf86 mov eax, 1
007baf8b fstp st(0)
007baf8d test byte ptr [0x96f020], al
007baf93 jne 0x7bafa9
007baf95 mov edx, dword ptr [0x8024ac] ; MSVCP90!_Inf
007baf9b or dword ptr [0x96f020], eax
007bafa1 fld qword ptr [edx]
007bafa3 fstp qword ptr [0x96f018]
007bafa9 fld qword ptr [0x96f018]
007bafaf fstp dword ptr [ecx]
007bafb1 test byte ptr [0x96f020], al
007bafb7 jne 0x7bafcd
007bafb9 mov edx, dword ptr [0x8024ac] ; MSVCP90!_Inf
007bafbf or dword ptr [0x96f020], eax
007bafc5 fld qword ptr [edx]
007bafc7 fstp qword ptr [0x96f018]
007bafcd fld qword ptr [0x96f018]
007bafd3 fstp dword ptr [ecx + 4]
007bafd6 test byte ptr [0x96f020], al
007bafdc jne 0x7baff2
007bafde mov edx, dword ptr [0x8024ac] ; MSVCP90!_Inf
007bafe4 or dword ptr [0x96f020], eax
007bafea fld qword ptr [edx]
007bafec fstp qword ptr [0x96f018]
007baff2 fld qword ptr [0x96f018]
007baff8 fstp dword ptr [ecx + 8]
007baffb test byte ptr [0x96f020], al
007bb001 jne 0x7bb016
007bb003 or dword ptr [0x96f020], eax
007bb009 mov eax, dword ptr [0x8024ac] ; MSVCP90!_Inf
007bb00e fld qword ptr [eax]
007bb010 fstp qword ptr [0x96f018]
007bb016 fld qword ptr [0x96f018]
007bb01c mov eax, ecx
007bb01e fstp dword ptr [ecx + 0xc]
007bb021 ret 4
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from g3d-6.09 G3Dcpp/roc_export_d6396554ab66dc9e.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by tester
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD /fp:fast
// roc-lib: g3d-6.09 G3Dcpp/roc_export_d6396554ab66dc9e.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 53.6% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 007baf50 212 bytes unit=G3D::H::PAV?$Array::?$Set
candidate @fn_007baf50@12 202 bytes: first divergence at insn 1 (007baf52)
--- target
+++ candidate
@@ -1,58 +1,61 @@
 fldz 
-fld dword ptr [esp + 4]
+push esi
+fld dword ptr [esp + 8]
+mov esi, ecx
 fucom st(1)
 fnstsw ax
 fstp st(1)
 test ah, 0x44
-jnp 0x7baf86
+jnp 0x7baf8a
 fld1 
-mov eax, ecx
+mov eax, esi
 fdivrp st(1)
-fld dword ptr [ecx]
+fld dword ptr [esi]
 fmul st(1)
-fstp dword ptr [ecx]
-fld dword ptr [ecx + 4]
+fstp dword ptr [esi]
+fld dword ptr [esi + 4]
 fmul st(1)
-fstp dword ptr [ecx + 4]
-fld dword ptr [ecx + 8]
+fstp dword ptr [esi + 4]
+fld dword ptr [esi + 8]
 fmul st(1)
-fstp dword ptr [ecx + 8]
-fmul dword ptr [ecx + 0xc]
-fstp dword ptr [ecx + 0xc]
+fstp dword ptr [esi + 8]
+fmul dword ptr [esi + 0xc]
+fstp dword ptr [esi + 0xc]
+pop esi
 ret 4
-mov eax, 1
+push ebx
 fstp st(0)
-test byte ptr [0], al
-jne 0x7bafa9
-mov edx, dword ptr [0]
-or dword ptr [0], eax
-fld qword ptr [edx]
-fstp qword ptr [0]
+mov ebx, 1
+test byte ptr [0], bl
+jne 0x7bafae
+or dword ptr [0], ebx
+call dword ptr [0]
+fst qword ptr [0]
+jmp 0x7bafb4
 fld qword ptr [0]
-fstp dword ptr [ecx]
-test byte ptr [0], al
-jne 0x7bafcd
-mov edx, dword ptr [0]
-or dword ptr [0], eax
-fld qword ptr [edx]
-fstp qword ptr [0]
-fld qword ptr [0]
-fstp dword ptr [ecx + 4]
-test byte ptr [0], al
-jne 0x7baff2
-mov edx, dword ptr [0]
-or dword ptr [0], eax
-fld qword ptr [edx]
-fstp qword ptr [0]
-fld qword ptr [0]
-fstp dword ptr [ecx + 8]
-test byte ptr [0], al
-jne 0x7bb016
-or dword ptr [0], eax
-mov eax, dword ptr [0]
-fld qword ptr [eax]
-fstp qword ptr [0]
-fld qword ptr [0]
-mov eax, ecx
-fstp dword ptr [ecx + 0xc]
+fst dword ptr [esi]
+test byte ptr [0], bl
+jne 0x7bafd2
+or dword ptr [0], ebx
+fstp st(0)
+call dword ptr [0]
+fst qword ptr [0]
+fst dword ptr [esi + 4]
+test byte ptr [0], bl
+jne 0x7baff1
+or dword ptr [0], ebx
+fstp st(0)
+call dword ptr [0]
+fst qword ptr [0]
+fst dword ptr [esi + 8]
+test byte ptr [0], bl
+jne 0x7bb010
+or dword ptr [0], ebx
+fstp st(0)
+call dword ptr [0]
+fst qword ptr [0]
+pop ebx
+fstp dword ptr [esi + 0xc]
+mov eax, esi
+pop esi
 ret 4

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <limits>

// Minimal local stand-in for G3D::Vector4 (g3d-6.09); layout x,y,z,w floats.
struct Vector4 {
    float x, y, z, w;
};

// INFERRED: the vendor object was built with /fp:fast; approximate it with float_control.
#pragma float_control(precise, off, push)

// Shared function-static guard/value, as in the original disassembly
// (one guard at 0x96f020, one value at 0x96f018, inlined four times).
static inline double g3dInf() {
    static double i = std::numeric_limits<double>::infinity();
    return i;
}

// INFERRED: G3D Vector4::operator/=(float) - divides by k, or sets all components to inf when k == 0.
extern "C" Vector4* __fastcall fn_007baf50(Vector4* self, int unusedEdx, float k)
{
    if (k != 0.0f) {
        float r = 1.0f / k;
        self->x *= r;
        self->y *= r;
        self->z *= r;
        self->w *= r;
    } else {
        self->x = (float)g3dInf();
        self->y = (float)g3dInf();
        self->z = (float)g3dInf();
        self->w = (float)g3dInf();
    }
    return self;
}

#pragma float_control(pop)

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.