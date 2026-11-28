You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_00704da0 at 0x00704da0   (demangled: ?)
Target ABI from its own code: __stdcall, 3 argument dword(s) (ret 12)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00704da0 mov eax, dword ptr [esp + 0xc]
00704da4 mov edx, dword ptr [esp + 8]
00704da8 push eax
00704da9 mov eax, dword ptr [esp + 8]
00704dad push edx
00704dae push eax
00704daf call 0x7048b0 ; ?OnLButtonDown@CXTPTabClientWnd@@IAEXIVCPoint@@@Z
00704db4 ret 0xc
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbx2016-g3d BinaryInput.cpp, real name ?readBool8@BinaryInput@G3D@@QAEXPA_N_J@Z. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 00704da0  unit: CXTPTabClientWnd  size: 23 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 00704da0
//
// 00704da0  8b44240c             mov eax, dword ptr [esp + 0xc]
// 00704da4  8b542408             mov edx, dword ptr [esp + 8]
// 00704da8  50                   push eax
// 00704da9  8b442408             mov eax, dword ptr [esp + 8]
// 00704dad  52                   push edx
// 00704dae  50                   push eax
// 00704daf  e8fcfaffff           call 0x7048b0
// 00704db4  c20c00               ret 0xc
// library rbx2016-g3d/BinaryInput.cpp (function ?readBool8@BinaryInput@G3D@@QAEXPA_N_J@Z)

// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
// roc-lib: rbx2016-g3d BinaryInput.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
ABI mismatch: the definition is __stdcall with 2 parameter(s), but the original is __stdcall, 3 argument dword(s) (ret 12)
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: CPoint-like by-value struct (two dwords). The original loads both halves
// into registers and re-pushes them, which is what a by-value struct forward does.
// Passing three plain ints compiled to a tail-call jmp instead.
struct FnPoint00704da0 {
    int x;
    int y;
};

// INFERRED: callee is the CXTPTabClientWnd::OnLButtonDown-style helper (UINT, CPoint),
// stdcall with 12 bytes of args.
extern "C" void __stdcall fn_007048b0(unsigned int nFlags, FnPoint00704da0 pt);

// INFERRED: the target forwards (nFlags, point) unchanged to fn_007048b0.
extern "C" void __stdcall fn_00704da0(unsigned int nFlags, FnPoint00704da0 pt)
{
    fn_007048b0(nFlags, pt);
}

```
Fix and answer with the full corrected file in one cpp fenced block.