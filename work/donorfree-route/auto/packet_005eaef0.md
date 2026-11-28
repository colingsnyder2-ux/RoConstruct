You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005eaef0 at 0x005eaef0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005eaef0 push -1
005eaef2 push 0x7d6cad
005eaef7 mov eax, dword ptr fs:[0]
005eaefd push eax
005eaefe mov dword ptr fs:[0], esp
005eaf05 sub esp, 0x5c
005eaf08 push ebx
005eaf09 xor ebx, ebx
005eaf0b push ebp
005eaf0c mov ebp, dword ptr [esp + 0x74]
005eaf10 mov dword ptr [esp + 8], ebx
005eaf14 mov dword ptr [esp + 0xc], 0x81975c
005eaf1c mov dword ptr [esp + 0x1c], ebx
005eaf20 mov dword ptr [esp + 0x18], ebx
005eaf24 mov dword ptr [esp + 0x14], ebx
005eaf28 mov dword ptr [esp + 0x10], ebx
005eaf2c push 8
005eaf2e push esi
005eaf2f lea ecx, [esp + 0x14]
005eaf33 mov dword ptr [esp + 0x74], 1
005eaf3b call 0x510490 ; func_00510490
005eaf40 mov eax, dword ptr [esp + 0x14]
005eaf44 cmp eax, dword ptr [edi + 8]
005eaf47 je 0x5eaf7a
005eaf49 push 0x83f99c ; 'skybox images have different widths'
005eaf4e lea ecx, [esp + 0x24]
005eaf52 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
005eaf58 lea ecx, [esp + 0x20]
005eaf5c push ecx
005eaf5d lea ecx, [esp + 0x40]
005eaf61 mov byte ptr [esp + 0x70], 2
005eaf66 call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
005eaf6b push 0x8d1bc8
005eaf70 lea edx, [esp + 0x40]
005eaf74 push edx
005eaf75 call 0x6a158c ; __CxxThrowException@8
005eaf7a mov eax, dword ptr [esp + 0x18]
005eaf7e cmp eax, dword ptr [edi + 0xc]
005eaf81 je 0x5eafb4
005eaf83 push 0x83f974 ; 'skybox images have different heights'
005eaf88 lea ecx, [esp + 0x24]
005eaf8c call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
005eaf92 lea ecx, [esp + 0x20]
005eaf96 push ecx
005eaf97 lea ecx, [esp + 0x40]
005eaf9b mov byte ptr [esp + 0x70], 3
005eafa0 call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
005eafa5 push 0x8d1bc8
005eafaa lea edx, [esp + 0x40]
005eafae push edx
005eafaf call 0x6a158c ; __CxxThrowException@8
005eafb4 mov eax, dword ptr [esp + 0x1c]
005eafb8 cmp eax, dword ptr [edi + 0x10]
005eafbb je 0x5eafee
005eafbd push 0x83f940 ; 'skybox images have different numbers of channels'
005eafc2 lea ecx, [esp + 0x24]
005eafc6 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
005eafcc lea ecx, [esp + 0x20]
005eafd0 push ecx
005eafd1 lea ecx, [esp + 0x40]
005eafd5 mov byte ptr [esp + 0x70], 4
005eafda call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
005eafdf push 0x8d1bc8
005eafe4 lea edx, [esp + 0x40]
005eafe8 push edx
005eafe9 call 0x6a158c ; __CxxThrowException@8
005eafee push esi
005eafef mov ecx, ebp
005eaff1 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
005eaff7 lea ecx, [esp + 0xc]
005eaffb mov dword ptr [esp + 8], 1
005eb003 mov byte ptr [esp + 0x6c], bl
005eb007 call 0x50e230 ; ??1GImage@G3D@@UAE@XZ
005eb00c mov ecx, dword ptr [esp + 0x64]
005eb010 mov eax, ebp
005eb012 pop ebp
005eb013 pop ebx
005eb014 mov dword ptr fs:[0], ecx
005eb01b add esp, 0x68
005eb01e ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_00510490: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_00510490(void* self, int unusedEdx, int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

