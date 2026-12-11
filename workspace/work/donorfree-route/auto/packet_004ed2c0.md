You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ed2c0 at 0x004ed2c0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ed2c0 push ebp
004ed2c1 mov ebp, esp
004ed2c3 and esp, 0xfffffff8
004ed2c6 push -1
004ed2c8 push 0x7caab8
004ed2cd mov eax, dword ptr fs:[0]
004ed2d3 push eax
004ed2d4 mov dword ptr fs:[0], esp
004ed2db sub esp, 0x84
004ed2e1 push ebx
004ed2e2 push ebp
004ed2e3 push esi
004ed2e4 push edi
004ed2e5 push 0x972744
004ed2ea push 0x4d9810
004ed2ef call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004ed2f4 mov ebx, dword ptr [0x97272c]
004ed2fa lea ecx, [ebx + 0x10]
004ed2fd add esp, 8
004ed300 mov dword ptr [esp + 0x14], ebx
004ed304 mov dword ptr [esp + 0x28], ecx
004ed308 call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004ed30d mov byte ptr [esp + 0x2c], 1
004ed312 mov esi, dword ptr [ebx + 0xc]
004ed315 mov ecx, dword ptr [ebx + 8]
004ed318 xor edi, edi
004ed31a mov dword ptr [esp + 0x9c], edi
004ed321 mov dword ptr [esp + 0x50], ebx
004ed325 mov dword ptr [esp + 0x54], esi
004ed329 mov dword ptr [esp + 0x58], ecx
004ed32d cmp esi, edi
004ed32f jne 0x4ed337
004ed331 mov eax, dword ptr [esp + 0x4c]
004ed335 jmp 0x4ed36e
004ed337 mov eax, dword ptr [ecx]
004ed339 mov dword ptr [esp + 0x48], edi
004ed33d mov dword ptr [esp + 0x4c], eax
004ed341 mov byte ptr [esp + 0x5c], 0
004ed346 test eax, eax
004ed348 jne 0x4ed373
004ed34a lea ebx, [ebx]
004ed350 inc edi
004ed351 cmp edi, esi
004ed353 jge 0x4ed366
004ed355 mov eax, dword ptr [ecx + edi*4]
004ed358 test eax, eax
004ed35a je 0x4ed350
004ed35c mov dword ptr [esp + 0x4c], eax
004ed360 mov dword ptr [esp + 0x48], edi
004ed364 jmp 0x4ed384
004ed366 mov dword ptr [esp + 0x4c], eax
004ed36a mov dword ptr [esp + 0x48], edi
004ed36e mov byte ptr [esp + 0x5c], 1
004ed373 cmp byte ptr [esp + 0x5c], 1
004ed378 jne 0x4ed384
004ed37a cmp ebx, dword ptr [esp + 0x50]
004ed37e je 0x4ed483
004ed384 mov edi, dword ptr [eax + 0x14]
004ed387 mov esi, dword ptr [eax + 0x10]
004ed38a lea ebp, [eax + 8]
004ed38d mov dword ptr [esp + 0x38], ebp
004ed391 mov dword ptr [esp + 0x3c], edi
004ed395 mov dword ptr [esp + 0x40], esi
004ed399 test edi, edi
004ed39b jne 0x4ed3a3
004ed39d mov ecx, dword ptr [esp + 0x34]
004ed3a1 jmp 0x4ed3d5
004ed3a3 mov ecx, dword ptr [esi]
004ed3a5 xor eax, eax
004ed3a7 mov dword ptr [esp + 0x30], eax
004ed3ab mov dword ptr [esp + 0x34], ecx
004ed3af mov byte ptr [esp + 0x44], al
004ed3b3 test ecx, ecx
004ed3b5 jne 0x4ed3da
004ed3b7 inc eax
004ed3b8 cmp eax, edi
004ed3ba jge 0x4ed3cd
004ed3bc mov ecx, dword ptr [esi + eax*4]
004ed3bf test ecx, ecx
004ed3c1 je 0x4ed3b7
004ed3c3 mov dword ptr [esp + 0x34], ecx
004ed3c7 mov dword ptr [esp + 0x30], eax
004ed3cb jmp 0x4ed3f0
004ed3cd mov dword ptr [esp + 0x34], ecx
004ed3d1 mov dword ptr [esp + 0x30], eax
004ed3d5 mov byte ptr [esp + 0x44], 1
004ed3da cmp byte ptr [esp + 0x44], 1
004ed3df jne 0x4ed3f0
004ed3e1 cmp ebp, dword ptr [esp + 0x38]
004ed3e5 je 0x4ed46a
004ed3eb jmp 0x4ed3f0
004ed3ed lea ecx, [ecx]
004ed3f0 cmp dword ptr [ecx + 0x10], 0
004ed3f4 lea edi, [ecx + 0x10]
004ed3f7 je 0x4ed451
004ed3f9 mov eax, dword ptr [edi]
004ed3fb add eax, 4
004ed3fe mov eax, dword ptr [eax]
004ed400 cmp eax, 1
004ed403 jne 0x4ed451
004ed405 mov eax, dword ptr [edi]
004ed407 test eax, eax
004ed409 je 0x4ed451
004ed40b add eax, 4
004ed40e push eax
004ed40f call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ed415 test eax, eax
004ed417 jne 0x4ed44b
004ed419 mov ecx, dword ptr [edi]
004ed41b mov esi, dword ptr [ecx + 8]
004ed41e test esi, esi
004ed420 je 0x4ed43d
004ed422 mov ecx, dword ptr [esi]
004ed424 mov edx, dword ptr [ecx]
004ed426 mov eax, dword ptr [edx + 4]
004ed429 call eax
004ed42b mov eax, esi
004ed42d mov esi, dword ptr [esi + 4]
004ed430 push eax
004ed431 call 0x6a067a ; ??3@YAXPAX@Z
004ed436 add esp, 4
004ed439 test esi, esi
004ed43b jne 0x4ed422
004ed43d mov ecx, dword ptr [edi]
004ed43f test ecx, ecx
004ed441 je 0x4ed44b
004ed443 mov edx, dword ptr [ecx]
004ed445 mov eax, dword ptr [edx]
004ed447 push 1
004ed449 call eax
004ed44b mov dword ptr [edi], 0
004ed451 push 0
004ed453 lea ecx, [esp + 0x64]
004ed457 push ecx
004ed458 lea ecx, [esp + 0x38]
004ed45c call 0x4e6cf0 ; func_004e6cf0
004ed461 mov ecx, dword ptr [esp + 0x34]
004ed465 jmp 0x4ed3da
004ed46a push 0
004ed46c lea edx, [esp + 0x7c]
004ed470 push edx
004ed471 lea ecx, [esp + 0x50]
004ed475 call 0x4e6c90 ; func_004e6c90
004ed47a mov eax, dword ptr [esp + 0x4c]
004ed47e jmp 0x4ed373
004ed483 mov ebp, dword ptr [esp + 0x14]
004ed487 mov eax, dword ptr [ebp + 0x34]
004ed48a mov ebx, dword ptr [eax]
004ed48c mov esi, dword ptr [ebp + 0x1c]
004ed48f mov dword ptr [esp + 0x1c], ebx
004ed493 mov dword ptr [esp + 0x18], esi
004ed497 mov edi, dword ptr [ebp + 0x34]
004ed49a mov eax, dword ptr [ebp + 0x1c]
004ed49d test esi, esi
004ed49f je 0x4ed4a5
004ed4a1 cmp esi, eax
004ed4a3 je 0x4ed4ab
004ed4a5 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed4ab cmp ebx, edi
004ed4ad je 0x4ed59a
004ed4b3 test esi, esi
004ed4b5 jne 0x4ed585
004ed4bb call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed4c1 xor eax, eax
004ed4c3 cmp ebx, dword ptr [eax + 0x18]
004ed4c6 jne 0x4ed4ce
004ed4c8 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed4ce cmp dword ptr [ebx + 0x1c], 0
004ed4d2 lea edi, [ebx + 0x1c]
004ed4d5 je 0x4ed56f
004ed4db test esi, esi
004ed4dd jne 0x4ed58c
004ed4e3 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed4e9 cmp ebx, dword ptr [esi + 0x18]
004ed4ec jne 0x4ed4f4
004ed4ee call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed4f4 mov eax, dword ptr [edi]
004ed4f6 add eax, 4
004ed4f9 mov eax, dword ptr [eax]
004ed4fb cmp eax, 1
004ed4fe jne 0x4ed56f
004ed500 mov eax, dword ptr [esp + 0x18]
004ed504 test eax, eax
004ed506 jne 0x4ed593
004ed50c call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed512 xor eax, eax
004ed514 mov ecx, dword ptr [esp + 0x1c]
004ed518 cmp ecx, dword ptr [eax + 0x18]
004ed51b jne 0x4ed523
004ed51d call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed523 mov eax, dword ptr [edi]
004ed525 test eax, eax
004ed527 je 0x4ed56f
004ed529 add eax, 4
004ed52c push eax
004ed52d call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ed533 test eax, eax
004ed535 jne 0x4ed569
004ed537 mov edx, dword ptr [edi]
004ed539 mov esi, dword ptr [edx + 8]
004ed53c test esi, esi
004ed53e je 0x4ed55b
004ed540 mov ecx, dword ptr [esi]
004ed542 mov eax, dword ptr [ecx]
004ed544 mov edx, dword ptr [eax + 4]
004ed547 call edx
004ed549 mov eax, esi
004ed54b mov esi, dword ptr [esi + 4]
004ed54e push eax
004ed54f call 0x6a067a ; ??3@YAXPAX@Z
004ed554 add esp, 4
004ed557 test esi, esi
004ed559 jne 0x4ed540
004ed55b mov ecx, dword ptr [edi]
004ed55d test ecx, ecx
004ed55f je 0x4ed569
004ed561 mov eax, dword ptr [ecx]
004ed563 mov edx, dword ptr [eax]
004ed565 push 1
004ed567 call edx
004ed569 mov dword ptr [edi], 0
004ed56f lea ecx, [esp + 0x18]
004ed573 call 0x4d7240 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@VColor4@G3D@@U?$less
004ed578 mov ebx, dword ptr [esp + 0x1c]
004ed57c mov esi, dword ptr [esp + 0x18]
004ed580 jmp 0x4ed497
004ed585 mov eax, dword ptr [esi]
004ed587 jmp 0x4ed4c3
004ed58c mov esi, dword ptr [esi]
004ed58e jmp 0x4ed4e9
004ed593 mov eax, dword ptr [eax]
004ed595 jmp 0x4ed514
004ed59a mov eax, dword ptr [ebp + 0x54]
004ed59d mov ebx, dword ptr [eax]
004ed59f mov esi, dword ptr [ebp + 0x3c]
004ed5a2 mov dword ptr [esp + 0x24], ebx
004ed5a6 mov dword ptr [esp + 0x20], esi
004ed5aa lea ebx, [ebx]
004ed5b0 mov edi, dword ptr [ebp + 0x54]
004ed5b3 mov eax, dword ptr [ebp + 0x3c]
004ed5b6 test esi, esi
004ed5b8 je 0x4ed5be
004ed5ba cmp esi, eax
004ed5bc je 0x4ed5c4
004ed5be call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed5c4 cmp ebx, edi
004ed5c6 je 0x4ed6ba
004ed5cc test esi, esi
004ed5ce jne 0x4ed6a5
004ed5d4 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed5da xor eax, eax
004ed5dc cmp ebx, dword ptr [eax + 0x18]
004ed5df jne 0x4ed5e7
004ed5e1 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed5e7 cmp dword ptr [ebx + 0x24], 0
004ed5eb lea edi, [ebx + 0x24]
004ed5ee je 0x4ed68f
004ed5f4 test esi, esi
004ed5f6 jne 0x4ed6ac
004ed5fc call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed602 cmp ebx, dword ptr [esi + 0x18]
004ed605 jne 0x4ed60d
004ed607 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed60d mov eax, dword ptr [edi]
004ed60f add eax, 4
004ed612 mov eax, dword ptr [eax]
004ed614 cmp eax, 1
004ed617 jne 0x4ed68f
004ed619 mov eax, dword ptr [esp + 0x20]
004ed61d test eax, eax
004ed61f jne 0x4ed6b3
004ed625 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed62b xor eax, eax
004ed62d mov ecx, dword ptr [esp + 0x24]
004ed631 cmp ecx, dword ptr [eax + 0x18]
004ed634 jne 0x4ed63c
004ed636 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed63c mov eax, dword ptr [edi]
004ed63e test eax, eax
004ed640 je 0x4ed68f
004ed642 add eax, 4
004ed645 push eax
004ed646 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ed64c test eax, eax
004ed64e jne 0x4ed689
004ed650 mov edx, dword ptr [edi]
004ed652 mov esi, dword ptr [edx + 8]
004ed655 test esi, esi
004ed657 je 0x4ed67b
004ed659 lea esp, [esp]
004ed660 mov ecx, dword ptr [esi]
004ed662 mov eax, dword ptr [ecx]
004ed664 mov edx, dword ptr [eax + 4]
004ed667 call edx
004ed669 mov eax, esi
004ed66b mov esi, dword ptr [esi + 4]
004ed66e push eax
004ed66f call 0x6a067a ; ??3@YAXPAX@Z
004ed674 add esp, 4
004ed677 test esi, esi
004ed679 jne 0x4ed660
004ed67b mov ecx, dword ptr [edi]
004ed67d test ecx, ecx
004ed67f je 0x4ed689
004ed681 mov eax, dword ptr [ecx]
004ed683 mov edx, dword ptr [eax]
004ed685 push 1
004ed687 call edx
004ed689 mov dword ptr [edi], 0
004ed68f lea ecx, [esp + 0x20]
004ed693 call 0x438770 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@PBVClassDescriptor@Reflection@RBX@@V?$vector@
004ed698 mov ebx, dword ptr [esp + 0x24]
004ed69c mov esi, dword ptr [esp + 0x20]
004ed6a0 jmp 0x4ed5b0
004ed6a5 mov eax, dword ptr [esi]
004ed6a7 jmp 0x4ed5dc
004ed6ac mov esi, dword ptr [esi]
004ed6ae jmp 0x4ed602
004ed6b3 mov eax, dword ptr [eax]
004ed6b5 jmp 0x4ed62d
004ed6ba mov ecx, dword ptr [esp + 0x28]
004ed6be mov dword ptr [esp + 0x9c], 0xffffffff
004ed6c9 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ed6ce mov ecx, dword ptr [esp + 0x94]
004ed6d5 pop edi
004ed6d6 mov dword ptr fs:[0], ecx
004ed6dd pop esi
004ed6de pop ebp
004ed6df pop ebx
004ed6e0 mov esp, ebp
004ed6e2 pop ebp
004ed6e3 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e6cf0: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
fn_004e6c90: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

