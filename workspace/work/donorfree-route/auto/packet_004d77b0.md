You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004d77b0 at 0x004d77b0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004d77b0 mov eax, dword ptr [esp + 0xc]
004d77b4 cmp eax, 3
004d77b7 je 0x4d77fa
004d77b9 test eax, eax
004d77bb jne 0x4d77d4
004d77bd mov eax, dword ptr [esp + 8]
004d77c1 test eax, eax
004d77c3 je 0x4d7804
004d77c5 mov ecx, dword ptr [esp + 4]
004d77c9 mov edx, dword ptr [ecx]
004d77cb mov dword ptr [eax], edx
004d77cd mov ecx, dword ptr [ecx + 4]
004d77d0 mov dword ptr [eax + 4], ecx
004d77d3 ret
004d77d4 cmp eax, 1
004d77d7 je 0x4d7804
004d77d9 push esi
004d77da mov esi, dword ptr [esp + 0xc]
004d77de mov ecx, dword ptr [esi]
004d77e0 push 0x940b90
004d77e5 call dword ptr [0x802878] ; MSVCR90!??8type_info@@QBE_NABV0@@Z
004d77eb movzx edx, al
004d77ee neg edx
004d77f0 sbb edx, edx
004d77f2 and edx, dword ptr [esp + 8]
004d77f6 mov dword ptr [esi], edx
004d77f8 pop esi
004d77f9 ret
004d77fa mov eax, dword ptr [esp + 8]
004d77fe mov dword ptr [eax], 0x940b90
004d7804 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

