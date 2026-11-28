You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0044b6b0 at 0x0044b6b0   (demangled: ?)
Target ABI from its own code: __stdcall, 3 argument dword(s) (ret 12)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0044b6b0 push ebp
0044b6b1 mov ebp, dword ptr [esp + 8]
0044b6b5 test ebp, ebp
0044b6b7 jne 0x44b6c2
0044b6b9 mov eax, 0x80070057
0044b6be pop ebp
0044b6bf ret 0xc
0044b6c2 push ebx
0044b6c3 mov ebx, dword ptr [ebp + 8]
0044b6c6 push esi
0044b6c7 push edi
0044b6c8 xor edi, edi
0044b6ca cmp ebx, dword ptr [ebp + 0xc]
0044b6cd jae 0x44b71d
0044b6cf nop
0044b6d0 mov esi, dword ptr [ebx]
0044b6d2 test esi, esi
0044b6d4 je 0x44b711
0044b6d6 mov eax, dword ptr [esp + 0x1c]
0044b6da test eax, eax
0044b6dc je 0x44b6ee
0044b6de mov ecx, dword ptr [esi]
0044b6e0 push ecx
0044b6e1 push eax
0044b6e2 call 0x42ad40 ; _IsEqualGUID
0044b6e7 add esp, 8
0044b6ea test eax, eax
0044b6ec je 0x44b711
0044b6ee mov edx, dword ptr [esi + 4]
0044b6f1 push 1
0044b6f3 call edx
0044b6f5 mov edi, eax
0044b6f7 test edi, edi
0044b6f9 jl 0x44b731
0044b6fb mov eax, dword ptr [esi + 0x1c]
0044b6fe push 1
0044b700 call eax
0044b702 mov ecx, dword ptr [esi]
0044b704 push eax
0044b705 push ecx
0044b706 call 0x44b1b0 ; ?AtlRegisterClassCategoriesHelper@ATL@@YGJABU_GUID@@PBU_ATL_CATMAP_ENTRY@1@H@Z
0044b70b mov edi, eax
0044b70d test edi, edi
0044b70f jl 0x44b731
0044b711 add ebx, 4
0044b714 cmp ebx, dword ptr [ebp + 0xc]
0044b717 jb 0x44b6d0
0044b719 test edi, edi
0044b71b jl 0x44b731
0044b71d cmp dword ptr [esp + 0x18], 0
0044b722 je 0x44b731
0044b724 mov edx, dword ptr [ebp + 4]
0044b727 push 0
0044b729 push edx
0044b72a call 0x44b590 ; ?AtlRegisterTypeLib@ATL@@YGJPAUHINSTANCE__@@PB_W@Z
0044b72f mov edi, eax
0044b731 mov eax, edi
0044b733 pop edi
0044b734 pop esi
0044b735 pop ebx
0044b736 pop ebp
0044b737 ret 0xc
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from atl-8.0 atl.cpp, real name _AtlComModuleRegisterServer@12. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0044b6b0  unit: CRobloxApp  size: 138 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0044b6b0
//
// 0044b6b0  55                   push ebp
// 0044b6b1  8b6c2408             mov ebp, dword ptr [esp + 8]
// 0044b6b5  85ed                 test ebp, ebp
// 0044b6b7  7509                 jne 0x44b6c2
// 0044b6b9  b857000780           mov eax, 0x80070057
// 0044b6be  5d                   pop ebp
// 0044b6bf  c20c00               ret 0xc
// 0044b6c2  53                   push ebx
// 0044b6c3  8b5d08               mov ebx, dword ptr [ebp + 8]
// 0044b6c6  56                   push esi
// 0044b6c7  57                   push edi
// 0044b6c8  33ff                 xor edi, edi
// 0044b6ca  3b5d0c               cmp ebx, dword ptr [ebp + 0xc]
// 0044b6cd  734e                 jae 0x44b71d
// 0044b6cf  90                   nop 
// 0044b6d0  8b33                 mov esi, dword ptr [ebx]
// 0044b6d2  85f6                 test esi, esi
// 0044b6d4  743b                 je 0x44b711
// 0044b6d6  8b44241c             mov eax, dword ptr [esp + 0x1c]
// 0044b6da  85c0                 test eax, eax
// 0044b6dc  7410                 je 0x44b6ee
// 0044b6de  8b0e                 mov ecx, dword ptr [esi]
// 0044b6e0  51                   push ecx
// 0044b6e1  50                   push eax
// 0044b6e2  e859f6fdff           call 0x42ad40
// 0044b6e7  83c408               add esp, 8
// 0044b6ea  85c0                 test eax, eax
// 0044b6ec  7423                 je 0x44b711
// 0044b6ee  8b5604               mov edx, dword ptr [esi + 4]
// 0044b6f1  6a01                 push 1
// 0044b6f3  ffd2                 call edx
// 0044b6f5  8bf8                 mov edi, eax
// 0044b6f7  85ff                 test edi, edi
// 0044b6f9  7c36                 jl 0x44b731
// 0044b6fb  8b461c               mov eax, dword ptr [esi + 0x1c]
// 0044b6fe  6a01                 push 1
// 0044b700  ffd0                 call eax
// 0044b702  8b0e                 mov ecx, dword ptr [esi]
// 0044b704  50                   push eax
// 0044b705  51                   push ecx
// 0044b706  e8a5faffff           call 0x44b1b0
// 0044b70b  8bf8                 mov edi, eax
// 0044b70d  85ff                 test edi, edi
// 0044b70f  7c20                 jl 0x44b731
// 0044b711  83c304               add ebx, 4
// 0044b714  3b5d0c               cmp ebx, dword ptr [ebp + 0xc]
// 0044b717  72b7                 jb 0x44b6d0
// 0044b719  85ff                 test edi, edi
// 0044b71b  7c14                 jl 0x44b731
// 0044b71d  837c241800           cmp dword ptr [esp + 0x18], 0
// 0044b722  740d                 je 0x44b731
// 0044b724  8b5504               mov edx, dword ptr [ebp + 4]
// 0044b727  6a00                 push 0
// 0044b729  52                   push edx
// 0044b72a  e861feffff           call 0x44b590
// 0044b72f  8bf8                 mov edi, eax
// 0044b731  8bc7                 mov eax, edi
// 0044b733  5f                   pop edi
// 0044b734  5e                   pop esi
// 0044b735  5b                   pop ebx
// 0044b736  5d                   pop ebp
// 0044b737  c20c00               ret 0xc
// library atl-8.0/atl.cpp (function _AtlComModuleRegisterServer@12)

// roc-lang: cpp
// roc-cl: 50727
// roc-flags: /O2 /GS- /MD
// roc-lib: atl-8.0 atl.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

