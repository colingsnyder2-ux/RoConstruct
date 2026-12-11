You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004af270 at 0x004af270   (demangled: ?)
Target ABI from its own code: __thiscall, 2 stack argument dword(s) (ret 8). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004af270 sub esp, 0xc
004af273 push ebx
004af274 mov ebx, dword ptr [esp + 0x18]
004af278 push ebp
004af279 push esi
004af27a push edi
004af27b mov edi, ecx
004af27d mov esi, dword ptr [edi + 0x18]
004af280 mov eax, dword ptr [esi + 4]
004af283 cmp byte ptr [eax + 0x19], 0
004af287 mov cl, 1
004af289 mov byte ptr [esp + 0x10], cl
004af28d jne 0x4af2ae
004af28f mov edx, dword ptr [ebx]
004af291 cmp edx, dword ptr [eax + 0xc]
004af294 mov esi, eax
004af296 setb cl
004af299 mov byte ptr [esp + 0x10], cl
004af29d test cl, cl
004af29f je 0x4af2a5
004af2a1 mov eax, dword ptr [eax]
004af2a3 jmp 0x4af2a8
004af2a5 mov eax, dword ptr [eax + 8]
004af2a8 cmp byte ptr [eax + 0x19], 0
004af2ac je 0x4af291
004af2ae mov edx, dword ptr [edi]
004af2b0 mov ebp, esi
004af2b2 mov dword ptr [esp + 0x18], ebp
004af2b6 mov dword ptr [esp + 0x14], edx
004af2ba test cl, cl
004af2bc je 0x4af310
004af2be mov eax, dword ptr [edi + 0x18]
004af2c1 mov ebp, dword ptr [eax]
004af2c3 test edx, edx
004af2c5 je 0x4af2cb
004af2c7 cmp edx, edx
004af2c9 je 0x4af2d1
004af2cb call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004af2d1 lea ecx, [esp + 0x14]
004af2d5 cmp esi, ebp
004af2d7 jne 0x4af303
004af2d9 push ebx
004af2da push esi
004af2db push 1
004af2dd push ecx
004af2de mov ecx, edi
004af2e0 call 0x4ae370 ; ?_Insert@?$_Tree@V?$_Tmap_traits@W4SoundType@RBX@@V?$shared_ptr@VSoundChannel@Soundscape@R
004af2e5 pop edi
004af2e6 mov ecx, eax
004af2e8 mov edx, dword ptr [ecx]
004af2ea mov eax, dword ptr [esp + 0x1c]
004af2ee mov ecx, dword ptr [ecx + 4]
004af2f1 pop esi
004af2f2 pop ebp
004af2f3 mov dword ptr [eax + 4], ecx
004af2f6 mov byte ptr [eax + 8], 1
004af2fa mov dword ptr [eax], edx
004af2fc pop ebx
004af2fd add esp, 0xc
004af300 ret 8
004af303 call 0x4abf40 ; ?_Dec@const_iterator@?$_Tree@V?$_Tmap_traits@PBVPropertyDescriptor@Reflection@RBX@@VValue@
004af308 mov ebp, dword ptr [esp + 0x18]
004af30c mov edx, dword ptr [esp + 0x14]
004af310 mov eax, dword ptr [ebp + 0xc]
004af313 cmp eax, dword ptr [ebx]
004af315 jae 0x4af348
004af317 mov ecx, dword ptr [esp + 0x10]
004af31b push ebx
004af31c push esi
004af31d push ecx
004af31e lea edx, [esp + 0x20]
004af322 push edx
004af323 mov ecx, edi
004af325 call 0x4ae370 ; ?_Insert@?$_Tree@V?$_Tmap_traits@W4SoundType@RBX@@V?$shared_ptr@VSoundChannel@Soundscape@R
004af32a pop edi
004af32b mov ecx, eax
004af32d mov edx, dword ptr [ecx]
004af32f mov eax, dword ptr [esp + 0x1c]
004af333 mov ecx, dword ptr [ecx + 4]
004af336 pop esi
004af337 pop ebp
004af338 mov dword ptr [eax + 4], ecx
004af33b mov byte ptr [eax + 8], 1
004af33f mov dword ptr [eax], edx
004af341 pop ebx
004af342 add esp, 0xc
004af345 ret 8
004af348 mov eax, dword ptr [esp + 0x20]
004af34c pop edi
004af34d pop esi
004af34e mov dword ptr [eax + 4], ebp
004af351 pop ebp
004af352 mov byte ptr [eax + 8], 0
004af356 mov dword ptr [eax], edx
004af358 pop ebx
004af359 add esp, 0xc
004af35c ret 8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

