You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?IsTitleVisible@CXTPDockingPaneTabbedContainer@@QBEHXZ at 0x0075da80   (demangled: public: int __thiscall CXTPDockingPaneTabbedContainer::IsTitleVisible(void)const )
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0075da80 push esi
0075da81 mov esi, ecx
0075da83 cmp dword ptr [esi + 0x198], 0
0075da8a je 0x75dab4
0075da8c mov ecx, dword ptr [esi + 0x1a4]
0075da92 test ecx, ecx
0075da94 je 0x75dab4
0075da96 call 0x7075e0 ; ?GetOptions@CXTPDockingPane@@QBEKXZ
0075da9b test al, 8
0075da9d jne 0x75dab4
0075da9f lea ecx, [esi + 0x54]
0075daa2 call 0x75d4b0 ; ?GetPaintManager@CXTPDockingPaneBase@@QBEPAVCXTPDockingPanePaintManager@@XZ
0075daa7 cmp dword ptr [eax + 0x2c], 0
0075daab je 0x75dab4
0075daad mov eax, 1
0075dab2 pop esi
0075dab3 ret
0075dab4 xor eax, eax
0075dab6 pop esi
0075dab7 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0075da80  unit: CXTPDockingPaneAutoHidePanel  size: 56 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0075da80
//
// 0075da80  56                   push esi
// 0075da81  8bf1                 mov esi, ecx
// 0075da83  83be9801000000       cmp dword ptr [esi + 0x198], 0
// 0075da8a  7428                 je 0x75dab4
// 0075da8c  8b8ea4010000         mov ecx, dword ptr [esi + 0x1a4]
// 0075da92  85c9                 test ecx, ecx
// 0075da94  741e                 je 0x75dab4
// 0075da96  e8459bfaff           call 0x7075e0
// 0075da9b  a808                 test al, 8
// 0075da9d  7515                 jne 0x75dab4
// 0075da9f  8d4e54               lea ecx, [esi + 0x54]
// 0075daa2  e809faffff           call 0x75d4b0
// 0075daa7  83782c00             cmp dword ptr [eax + 0x2c], 0
// 0075daab  7407                 je 0x75dab4
// 0075daad  b801000000           mov eax, 1
// 0075dab2  5e                   pop esi
// 0075dab3  c3                   ret 
// 0075dab4  33c0                 xor eax, eax
// 0075dab6  5e                   pop esi
// 0075dab7  c3                   ret 
// library xtp-11.2.2/Source\DockingPane\XTPDockingPaneTabbedContainer.cpp (function ?IsTitleVisible@CXTPDockingPaneTabbedContainer@@QBEHXZ)

// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /MD
// roc-lib: xtp-11.2.2 Source/DockingPane/XTPDockingPaneTabbedContainer.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

