You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004e71c0 at 0x004e71c0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004e71c0 mov eax, dword ptr [esp + 0xc]
004e71c4 cmp eax, 3
004e71c7 je 0x4e720a
004e71c9 test eax, eax
004e71cb jne 0x4e71e4
004e71cd mov eax, dword ptr [esp + 8]
004e71d1 test eax, eax
004e71d3 je 0x4e7214
004e71d5 mov ecx, dword ptr [esp + 4]
004e71d9 mov edx, dword ptr [ecx]
004e71db mov dword ptr [eax], edx
004e71dd mov ecx, dword ptr [ecx + 4]
004e71e0 mov dword ptr [eax + 4], ecx
004e71e3 ret
004e71e4 cmp eax, 1
004e71e7 je 0x4e7214
004e71e9 push esi
004e71ea mov esi, dword ptr [esp + 0xc]
004e71ee mov ecx, dword ptr [esi]
004e71f0 push 0x941888
004e71f5 call dword ptr [0x802878] ; MSVCR90!??8type_info@@QBE_NABV0@@Z
004e71fb movzx edx, al
004e71fe neg edx
004e7200 sbb edx, edx
004e7202 and edx, dword ptr [esp + 8]
004e7206 mov dword ptr [esi], edx
004e7208 pop esi
004e7209 ret
004e720a mov eax, dword ptr [esp + 8]
004e720e mov dword ptr [eax], 0x941888
004e7214 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

