You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0050d3c0 at 0x0050d3c0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0050d3c0 fld1
0050d3c2 push ebx
0050d3c3 mov ebx, dword ptr [esp + 0xc]
0050d3c7 fld dword ptr [esp + 0x14]
0050d3cb movzx eax, bl
0050d3ce fsub st(1), st(0)
0050d3d0 mov dword ptr [esp + 0x14], eax
0050d3d4 push esi
0050d3d5 fild dword ptr [esp + 0x18]
0050d3d9 fmul st(1)
0050d3db call 0x6a17f0 ; __ftol2_sse
0050d3e0 movzx ecx, byte ptr [esp + 0x14]
0050d3e5 mov dword ptr [esp + 0x18], eax
0050d3e9 mov esi, dword ptr [esp + 0xc]
0050d3ed fild dword ptr [esp + 0x18]
0050d3f1 mov dword ptr [esp + 0x18], ecx
0050d3f5 fild dword ptr [esp + 0x18]
0050d3f9 fnstcw word ptr [esp + 0x18]
0050d3fd movzx eax, word ptr [esp + 0x18]
0050d402 fmul st(3)
0050d404 or eax, 0xc00
0050d409 mov dword ptr [esp + 0x10], eax
0050d40d mov eax, ebx
0050d40f faddp st(1)
0050d411 shr eax, 8
0050d414 fldcw word ptr [esp + 0x10]
0050d418 movzx ecx, al
0050d41b fistp dword ptr [esp + 0x10]
0050d41f mov dl, byte ptr [esp + 0x10]
0050d423 mov byte ptr [esi], dl
0050d425 fldcw word ptr [esp + 0x18]
0050d429 mov dword ptr [esp + 0x18], ecx
0050d42d fild dword ptr [esp + 0x18]
0050d431 fmul st(1)
0050d433 call 0x6a17f0 ; __ftol2_sse
0050d438 mov edx, dword ptr [esp + 0x14]
0050d43c mov dword ptr [esp + 0x18], eax
0050d440 fild dword ptr [esp + 0x18]
0050d444 shr edx, 8
0050d447 movzx eax, dl
0050d44a mov dword ptr [esp + 0x18], eax
0050d44e mov edx, ebx
0050d450 shr edx, 0x10
0050d453 fild dword ptr [esp + 0x18]
0050d457 fnstcw word ptr [esp + 0x18]
0050d45b movzx eax, word ptr [esp + 0x18]
0050d460 fmul st(3)
0050d462 or eax, 0xc00
0050d467 mov dword ptr [esp + 0x10], eax
0050d46b movzx eax, dl
0050d46e faddp st(1)
0050d470 fldcw word ptr [esp + 0x10]
0050d474 fistp dword ptr [esp + 0x10]
0050d478 movzx ecx, byte ptr [esp + 0x10]
0050d47d mov byte ptr [esi + 1], cl
0050d480 fldcw word ptr [esp + 0x18]
0050d484 mov dword ptr [esp + 0x18], eax
0050d488 fild dword ptr [esp + 0x18]
0050d48c fmul st(1)
0050d48e call 0x6a17f0 ; __ftol2_sse
0050d493 mov ecx, dword ptr [esp + 0x14]
0050d497 mov dword ptr [esp + 0x18], eax
0050d49b fild dword ptr [esp + 0x18]
0050d49f shr ecx, 0x10
0050d4a2 movzx edx, cl
0050d4a5 mov dword ptr [esp + 0x18], edx
0050d4a9 fild dword ptr [esp + 0x18]
0050d4ad fnstcw word ptr [esp + 0x18]
0050d4b1 movzx eax, word ptr [esp + 0x18]
0050d4b6 fmul st(3)
0050d4b8 or eax, 0xc00
0050d4bd mov dword ptr [esp + 0x10], eax
0050d4c1 shr ebx, 0x18
0050d4c4 faddp st(1)
0050d4c6 fldcw word ptr [esp + 0x10]
0050d4ca fistp dword ptr [esp + 0x10]
0050d4ce mov al, byte ptr [esp + 0x10]
0050d4d2 mov byte ptr [esi + 2], al
0050d4d5 fldcw word ptr [esp + 0x18]
0050d4d9 mov dword ptr [esp + 0x18], ebx
0050d4dd fimul dword ptr [esp + 0x18]
0050d4e1 call 0x6a17f0 ; __ftol2_sse
0050d4e6 mov dword ptr [esp + 0x18], eax
0050d4ea mov eax, dword ptr [esp + 0x14]
0050d4ee fild dword ptr [esp + 0x18]
0050d4f2 shr eax, 0x18
0050d4f5 mov dword ptr [esp + 0x14], eax
0050d4f9 fild dword ptr [esp + 0x14]
0050d4fd fnstcw word ptr [esp + 0x14]
0050d501 movzx eax, word ptr [esp + 0x14]
0050d506 fmulp st(2)
0050d508 or eax, 0xc00
0050d50d mov dword ptr [esp + 0x18], eax
0050d511 mov eax, esi
0050d513 faddp st(1)
0050d515 fldcw word ptr [esp + 0x18]
0050d519 fistp dword ptr [esp + 0x18]
0050d51d movzx ecx, byte ptr [esp + 0x18]
0050d522 mov byte ptr [esi + 3], cl
0050d525 pop esi
0050d526 fldcw word ptr [esp + 0x10]
0050d52a pop ebx
0050d52b ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

