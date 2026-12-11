You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0050ad90 at 0x0050ad90   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0050ad90 push -1
0050ad92 push 0x7c4a3a
0050ad97 mov eax, dword ptr fs:[0]
0050ad9d push eax
0050ad9e mov dword ptr fs:[0], esp
0050ada5 sub esp, 0x24
0050ada8 push ebx
0050ada9 push ebp
0050adaa push edi
0050adab mov edi, dword ptr [esp + 0x48]
0050adaf add edi, edi
0050adb1 add edi, edi
0050adb3 xor ebx, ebx
0050adb5 push edi
0050adb6 mov dword ptr [esp + 0x14], ebx
0050adba call 0x508530 ; ?malloc@System@G3D@@SAPAXI@Z
0050adbf add esp, 4
0050adc2 mov ebp, eax
0050adc4 mov dword ptr [esp + 0xc], ebp
0050adc8 cmp byte ptr [0x9735f8], bl
0050adce jne 0x50ae60
0050add4 cmp ebp, ebx
0050add6 jne 0x50ae60
0050addc call 0x50a940 ; ?_releaseInputGrab_@_internal@G3D@@YAXXZ
0050ade1 cmp dword ptr [0x94278c], ebx
0050ade7 je 0x50ae30
0050ade9 push 0x827e88 ; 'Out of memory'
0050adee lea ecx, [esp + 0x18]
0050adf2 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0050adf8 mov dword ptr [esp + 0x38], ebx
0050adfc mov ebx, 1
0050ae01 push ebx
0050ae02 push 0x9735f8
0050ae07 push 0x189
0050ae0c push 0x827e74 ; '.\\G3Dcpp\\GImage.cpp'
0050ae11 lea eax, [esp + 0x24]
0050ae15 push eax
0050ae16 push 0x827e64 ; 'temp != NULL'
0050ae1b mov dword ptr [esp + 0x28], ebx
0050ae1f call dword ptr [0x94278c]
0050ae25 add esp, 0x18
0050ae28 mov byte ptr [esp + 0x48], bl
0050ae2c test al, al
0050ae2e jne 0x50ae35
0050ae30 mov byte ptr [esp + 0x48], 0
0050ae35 mov dword ptr [esp + 0x38], 0xffffffff
0050ae3d test bl, 1
0050ae40 je 0x50ae4c
0050ae42 lea ecx, [esp + 0x14]
0050ae46 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050ae4c cmp byte ptr [esp + 0x48], 0
0050ae51 je 0x50ae5b
0050ae53 push -1
0050ae55 call dword ptr [0x8027f4] ; MSVCR90!exit
0050ae5b call 0x50a9b0 ; ?_restoreInputGrab_@_internal@G3D@@YAXXZ
0050ae60 push esi
0050ae61 mov esi, dword ptr [esp + 0x50]
0050ae65 mov eax, esi
0050ae67 cdq
0050ae68 sub eax, edx
0050ae6a sar eax, 1
0050ae6c test eax, eax
0050ae6e jle 0x50aeca
0050ae70 mov ebx, dword ptr [esp + 0x48]
0050ae74 mov ebp, dword ptr [esp + 0x44]
0050ae78 dec esi
0050ae79 imul esi, edi
0050ae7c mov ecx, edi
0050ae7e neg ecx
0050ae80 add esi, ebx
0050ae82 mov dword ptr [esp + 0x14], ecx
0050ae86 sub ebp, ebx
0050ae88 mov dword ptr [esp + 0x4c], eax
0050ae8c lea esp, [esp]
0050ae90 mov edx, dword ptr [esp + 0x10]
0050ae94 push edi
0050ae95 lea ecx, [ebx + ebp]
0050ae98 push ecx
0050ae99 push edx
0050ae9a call 0x5089e0 ; ?memcpy@System@G3D@@SAXPAXPBXI@Z
0050ae9f push edi
0050aea0 lea eax, [esi + ebp]
0050aea3 push eax
0050aea4 push ebx
0050aea5 call 0x5089e0 ; ?memcpy@System@G3D@@SAXPAXPBXI@Z
0050aeaa mov ecx, dword ptr [esp + 0x28]
0050aeae push edi
0050aeaf push ecx
0050aeb0 push esi
0050aeb1 call 0x5089e0 ; ?memcpy@System@G3D@@SAXPAXPBXI@Z
0050aeb6 add esi, dword ptr [esp + 0x38]
0050aeba add esp, 0x24
0050aebd add ebx, edi
0050aebf sub dword ptr [esp + 0x4c], 1
0050aec4 jne 0x50ae90
0050aec6 mov ebp, dword ptr [esp + 0x10]
0050aeca push ebp
0050aecb call 0x507d00 ; ?free@System@G3D@@SAXPAX@Z
0050aed0 mov ecx, dword ptr [esp + 0x38]
0050aed4 add esp, 4
0050aed7 pop esi
0050aed8 pop edi
0050aed9 pop ebp
0050aeda pop ebx
0050aedb mov dword ptr fs:[0], ecx
0050aee2 add esp, 0x30
0050aee5 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

