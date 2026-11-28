You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0062b5c0 at 0x0062b5c0   (demangled: ?)
Target ABI from its own code: __thiscall, 1 stack argument dword(s) (ret 4). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0062b5c0 fldz
0062b5c2 fld dword ptr [esp + 4]
0062b5c6 fcom st(1)
0062b5c8 fnstsw ax
0062b5ca test ah, 0x41
0062b5cd jnp 0x62b5e4
0062b5cf fstp st(1)
0062b5d1 fld dword ptr [0x8163a4]
0062b5d7 fcom st(1)
0062b5d9 fnstsw ax
0062b5db test ah, 0x41
0062b5de jp 0x62b5e4
0062b5e0 fstp st(1)
0062b5e2 jmp 0x62b5e6
0062b5e4 fstp st(0)
0062b5e6 fcom dword ptr [ecx + 0x154]
0062b5ec fnstsw ax
0062b5ee test ah, 0x44
0062b5f1 jnp 0x62b606
0062b5f3 fstp dword ptr [ecx + 0x154]
0062b5f9 mov dword ptr [esp + 4], 0x97bfd4
0062b601 jmp 0x40db00
0062b606 fstp st(0)
0062b608 ret 4
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs roc_unit_fd60914847771c1b.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// roc-lib: rbxgs roc_unit_fd60914847771c1b.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 75.6% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0062b5c0 75 bytes unit=RBX::Explosion
candidate @fn_0062b5c0@12 89 bytes: first divergence at insn 4 (0062b5ca)
--- target
+++ candidate
@@ -3,19 +3,24 @@
 fcom st(1)
 fnstsw ax
-test ah, 0x41
-jnp 0x62b5e4
+test ah, 1
+jne 0x62b5e4
 fstp st(1)
 fld dword ptr [0]
 fcom st(1)
 fnstsw ax
-test ah, 0x41
+test ah, 5
 jp 0x62b5e4
 fstp st(1)
 jmp 0x62b5e6
 fstp st(0)
-fcom dword ptr [ecx + 0x154]
+fstp dword ptr [esp + 4]
+fld dword ptr [ecx + 0x154]
+fld dword ptr [esp + 4]
+fld st(0)
+fucomp st(2)
 fnstsw ax
+fstp st(1)
 test ah, 0x44
-jnp 0x62b606
+jnp 0x62b614
 fstp dword ptr [ecx + 0x154]
 mov dword ptr [esp + 4], 0

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: Field layout from the access at offset 0x154.
struct Explosion {
    char padding[0x154];
    float blastRadius;
};

// INFERRED: Property descriptor, limit, and notification helper.
extern char g_0097bfd4;
extern float g_008163a4;
extern "C" void __fastcall fn_0040db00(Explosion* self, int unusedEdx, const void* property);

extern "C" void __fastcall fn_0062b5c0(Explosion* self, int unusedEdx, float radius)
{
    // INFERRED: Candidate source; byte-exact codegen is unverified.
    float newRadius = radius >= 0.0f
        ? (g_008163a4 < radius ? g_008163a4 : radius)
        : 0.0f;
    if (self->blastRadius != newRadius) {
        self->blastRadius = newRadius;
        fn_0040db00(self, unusedEdx, &g_0097bfd4);
    }
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.