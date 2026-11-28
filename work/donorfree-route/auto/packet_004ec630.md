You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ec630 at 0x004ec630   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ec630 push ebp
004ec631 mov ebp, esp
004ec633 and esp, 0xfffffff8
004ec636 push -1
004ec638 push 0x7caab8
004ec63d mov eax, dword ptr fs:[0]
004ec643 push eax
004ec644 mov dword ptr fs:[0], esp
004ec64b sub esp, 0x84
004ec651 push ebx
004ec652 push ebp
004ec653 push esi
004ec654 push edi
004ec655 push 0x972750
004ec65a push 0x4d9930
004ec65f call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004ec664 mov ebx, dword ptr [0x972738]
004ec66a lea ecx, [ebx + 0x10]
004ec66d add esp, 8
004ec670 mov dword ptr [esp + 0x14], ebx
004ec674 mov dword ptr [esp + 0x28], ecx
004ec678 call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004ec67d mov byte ptr [esp + 0x2c], 1
004ec682 mov esi, dword ptr [ebx + 0xc]
004ec685 mov ecx, dword ptr [ebx + 8]
004ec688 xor edi, edi
004ec68a mov dword ptr [esp + 0x9c], edi
004ec691 mov dword ptr [esp + 0x50], ebx
004ec695 mov dword ptr [esp + 0x54], esi
004ec699 mov dword ptr [esp + 0x58], ecx
004ec69d cmp esi, edi
004ec69f jne 0x4ec6a7
004ec6a1 mov eax, dword ptr [esp + 0x4c]
004ec6a5 jmp 0x4ec6de
004ec6a7 mov eax, dword ptr [ecx]
004ec6a9 mov dword ptr [esp + 0x48], edi
004ec6ad mov dword ptr [esp + 0x4c], eax
004ec6b1 mov byte ptr [esp + 0x5c], 0
004ec6b6 test eax, eax
004ec6b8 jne 0x4ec6e3
004ec6ba lea ebx, [ebx]
004ec6c0 inc edi
004ec6c1 cmp edi, esi
004ec6c3 jge 0x4ec6d6
004ec6c5 mov eax, dword ptr [ecx + edi*4]
004ec6c8 test eax, eax
004ec6ca je 0x4ec6c0
004ec6cc mov dword ptr [esp + 0x4c], eax
004ec6d0 mov dword ptr [esp + 0x48], edi
004ec6d4 jmp 0x4ec6f4
004ec6d6 mov dword ptr [esp + 0x4c], eax
004ec6da mov dword ptr [esp + 0x48], edi
004ec6de mov byte ptr [esp + 0x5c], 1
004ec6e3 cmp byte ptr [esp + 0x5c], 1
004ec6e8 jne 0x4ec6f4
004ec6ea cmp ebx, dword ptr [esp + 0x50]
004ec6ee je 0x4ec7f3
004ec6f4 mov edi, dword ptr [eax + 0x14]
004ec6f7 mov esi, dword ptr [eax + 0x10]
004ec6fa lea ebp, [eax + 8]
004ec6fd mov dword ptr [esp + 0x38], ebp
004ec701 mov dword ptr [esp + 0x3c], edi
004ec705 mov dword ptr [esp + 0x40], esi
004ec709 test edi, edi
004ec70b jne 0x4ec713
004ec70d mov ecx, dword ptr [esp + 0x34]
004ec711 jmp 0x4ec745
004ec713 mov ecx, dword ptr [esi]
004ec715 xor eax, eax
004ec717 mov dword ptr [esp + 0x30], eax
004ec71b mov dword ptr [esp + 0x34], ecx
004ec71f mov byte ptr [esp + 0x44], al
004ec723 test ecx, ecx
004ec725 jne 0x4ec74a
004ec727 inc eax
004ec728 cmp eax, edi
004ec72a jge 0x4ec73d
004ec72c mov ecx, dword ptr [esi + eax*4]
004ec72f test ecx, ecx
004ec731 je 0x4ec727
004ec733 mov dword ptr [esp + 0x34], ecx
004ec737 mov dword ptr [esp + 0x30], eax
004ec73b jmp 0x4ec760
004ec73d mov dword ptr [esp + 0x34], ecx
004ec741 mov dword ptr [esp + 0x30], eax
004ec745 mov byte ptr [esp + 0x44], 1
004ec74a cmp byte ptr [esp + 0x44], 1
004ec74f jne 0x4ec760
004ec751 cmp ebp, dword ptr [esp + 0x38]
004ec755 je 0x4ec7da
004ec75b jmp 0x4ec760
004ec75d lea ecx, [ecx]
004ec760 cmp dword ptr [ecx + 0x10], 0
004ec764 lea edi, [ecx + 0x10]
004ec767 je 0x4ec7c1
004ec769 mov eax, dword ptr [edi]
004ec76b add eax, 4
004ec76e mov eax, dword ptr [eax]
004ec770 cmp eax, 1
004ec773 jne 0x4ec7c1
004ec775 mov eax, dword ptr [edi]
004ec777 test eax, eax
004ec779 je 0x4ec7c1
004ec77b add eax, 4
004ec77e push eax
004ec77f call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ec785 test eax, eax
004ec787 jne 0x4ec7bb
004ec789 mov ecx, dword ptr [edi]
004ec78b mov esi, dword ptr [ecx + 8]
004ec78e test esi, esi
004ec790 je 0x4ec7ad
004ec792 mov ecx, dword ptr [esi]
004ec794 mov edx, dword ptr [ecx]
004ec796 mov eax, dword ptr [edx + 4]
004ec799 call eax
004ec79b mov eax, esi
004ec79d mov esi, dword ptr [esi + 4]
004ec7a0 push eax
004ec7a1 call 0x6a067a ; ??3@YAXPAX@Z
004ec7a6 add esp, 4
004ec7a9 test esi, esi
004ec7ab jne 0x4ec792
004ec7ad mov ecx, dword ptr [edi]
004ec7af test ecx, ecx
004ec7b1 je 0x4ec7bb
004ec7b3 mov edx, dword ptr [ecx]
004ec7b5 mov eax, dword ptr [edx]
004ec7b7 push 1
004ec7b9 call eax
004ec7bb mov dword ptr [edi], 0
004ec7c1 push 0
004ec7c3 lea ecx, [esp + 0x64]
004ec7c7 push ecx
004ec7c8 lea ecx, [esp + 0x38]
004ec7cc call 0x4e6cf0 ; func_004e6cf0
004ec7d1 mov ecx, dword ptr [esp + 0x34]
004ec7d5 jmp 0x4ec74a
004ec7da push 0
004ec7dc lea edx, [esp + 0x7c]
004ec7e0 push edx
004ec7e1 lea ecx, [esp + 0x50]
004ec7e5 call 0x4e6c90 ; func_004e6c90
004ec7ea mov eax, dword ptr [esp + 0x4c]
004ec7ee jmp 0x4ec6e3
004ec7f3 mov ebp, dword ptr [esp + 0x14]
004ec7f7 mov eax, dword ptr [ebp + 0x34]
004ec7fa mov ebx, dword ptr [eax]
004ec7fc mov esi, dword ptr [ebp + 0x1c]
004ec7ff mov dword ptr [esp + 0x1c], ebx
004ec803 mov dword ptr [esp + 0x18], esi
004ec807 mov edi, dword ptr [ebp + 0x34]
004ec80a mov eax, dword ptr [ebp + 0x1c]
004ec80d test esi, esi
004ec80f je 0x4ec815
004ec811 cmp esi, eax
004ec813 je 0x4ec81b
004ec815 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec81b cmp ebx, edi
004ec81d je 0x4ec90a
004ec823 test esi, esi
004ec825 jne 0x4ec8f5
004ec82b call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec831 xor eax, eax
004ec833 cmp ebx, dword ptr [eax + 0x18]
004ec836 jne 0x4ec83e
004ec838 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec83e cmp dword ptr [ebx + 0x1c], 0
004ec842 lea edi, [ebx + 0x1c]
004ec845 je 0x4ec8df
004ec84b test esi, esi
004ec84d jne 0x4ec8fc
004ec853 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec859 cmp ebx, dword ptr [esi + 0x18]
004ec85c jne 0x4ec864
004ec85e call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec864 mov eax, dword ptr [edi]
004ec866 add eax, 4
004ec869 mov eax, dword ptr [eax]
004ec86b cmp eax, 1
004ec86e jne 0x4ec8df
004ec870 mov eax, dword ptr [esp + 0x18]
004ec874 test eax, eax
004ec876 jne 0x4ec903
004ec87c call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec882 xor eax, eax
004ec884 mov ecx, dword ptr [esp + 0x1c]
004ec888 cmp ecx, dword ptr [eax + 0x18]
004ec88b jne 0x4ec893
004ec88d call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec893 mov eax, dword ptr [edi]
004ec895 test eax, eax
004ec897 je 0x4ec8df
004ec899 add eax, 4
004ec89c push eax
004ec89d call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ec8a3 test eax, eax
004ec8a5 jne 0x4ec8d9
004ec8a7 mov edx, dword ptr [edi]
004ec8a9 mov esi, dword ptr [edx + 8]
004ec8ac test esi, esi
004ec8ae je 0x4ec8cb
004ec8b0 mov ecx, dword ptr [esi]
004ec8b2 mov eax, dword ptr [ecx]
004ec8b4 mov edx, dword ptr [eax + 4]
004ec8b7 call edx
004ec8b9 mov eax, esi
004ec8bb mov esi, dword ptr [esi + 4]
004ec8be push eax
004ec8bf call 0x6a067a ; ??3@YAXPAX@Z
004ec8c4 add esp, 4
004ec8c7 test esi, esi
004ec8c9 jne 0x4ec8b0
004ec8cb mov ecx, dword ptr [edi]
004ec8cd test ecx, ecx
004ec8cf je 0x4ec8d9
004ec8d1 mov eax, dword ptr [ecx]
004ec8d3 mov edx, dword ptr [eax]
004ec8d5 push 1
004ec8d7 call edx
004ec8d9 mov dword ptr [edi], 0
004ec8df lea ecx, [esp + 0x18]
004ec8e3 call 0x4d7240 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@VColor4@G3D@@U?$less
004ec8e8 mov ebx, dword ptr [esp + 0x1c]
004ec8ec mov esi, dword ptr [esp + 0x18]
004ec8f0 jmp 0x4ec807
004ec8f5 mov eax, dword ptr [esi]
004ec8f7 jmp 0x4ec833
004ec8fc mov esi, dword ptr [esi]
004ec8fe jmp 0x4ec859
004ec903 mov eax, dword ptr [eax]
004ec905 jmp 0x4ec884
004ec90a mov eax, dword ptr [ebp + 0x54]
004ec90d mov ebx, dword ptr [eax]
004ec90f mov esi, dword ptr [ebp + 0x3c]
004ec912 mov dword ptr [esp + 0x24], ebx
004ec916 mov dword ptr [esp + 0x20], esi
004ec91a lea ebx, [ebx]
004ec920 mov edi, dword ptr [ebp + 0x54]
004ec923 mov eax, dword ptr [ebp + 0x3c]
004ec926 test esi, esi
004ec928 je 0x4ec92e
004ec92a cmp esi, eax
004ec92c je 0x4ec934
004ec92e call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec934 cmp ebx, edi
004ec936 je 0x4eca2a
004ec93c test esi, esi
004ec93e jne 0x4eca15
004ec944 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec94a xor eax, eax
004ec94c cmp ebx, dword ptr [eax + 0x18]
004ec94f jne 0x4ec957
004ec951 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec957 cmp dword ptr [ebx + 0x24], 0
004ec95b lea edi, [ebx + 0x24]
004ec95e je 0x4ec9ff
004ec964 test esi, esi
004ec966 jne 0x4eca1c
004ec96c call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec972 cmp ebx, dword ptr [esi + 0x18]
004ec975 jne 0x4ec97d
004ec977 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec97d mov eax, dword ptr [edi]
004ec97f add eax, 4
004ec982 mov eax, dword ptr [eax]
004ec984 cmp eax, 1
004ec987 jne 0x4ec9ff
004ec989 mov eax, dword ptr [esp + 0x20]
004ec98d test eax, eax
004ec98f jne 0x4eca23
004ec995 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec99b xor eax, eax
004ec99d mov ecx, dword ptr [esp + 0x24]
004ec9a1 cmp ecx, dword ptr [eax + 0x18]
004ec9a4 jne 0x4ec9ac
004ec9a6 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec9ac mov eax, dword ptr [edi]
004ec9ae test eax, eax
004ec9b0 je 0x4ec9ff
004ec9b2 add eax, 4
004ec9b5 push eax
004ec9b6 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ec9bc test eax, eax
004ec9be jne 0x4ec9f9
004ec9c0 mov edx, dword ptr [edi]
004ec9c2 mov esi, dword ptr [edx + 8]
004ec9c5 test esi, esi
004ec9c7 je 0x4ec9eb
004ec9c9 lea esp, [esp]
004ec9d0 mov ecx, dword ptr [esi]
004ec9d2 mov eax, dword ptr [ecx]
004ec9d4 mov edx, dword ptr [eax + 4]
004ec9d7 call edx
004ec9d9 mov eax, esi
004ec9db mov esi, dword ptr [esi + 4]
004ec9de push eax
004ec9df call 0x6a067a ; ??3@YAXPAX@Z
004ec9e4 add esp, 4
004ec9e7 test esi, esi
004ec9e9 jne 0x4ec9d0
004ec9eb mov ecx, dword ptr [edi]
004ec9ed test ecx, ecx
004ec9ef je 0x4ec9f9
004ec9f1 mov eax, dword ptr [ecx]
004ec9f3 mov edx, dword ptr [eax]
004ec9f5 push 1
004ec9f7 call edx
004ec9f9 mov dword ptr [edi], 0
004ec9ff lea ecx, [esp + 0x20]
004eca03 call 0x438770 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@PBVClassDescriptor@Reflection@RBX@@V?$vector@
004eca08 mov ebx, dword ptr [esp + 0x24]
004eca0c mov esi, dword ptr [esp + 0x20]
004eca10 jmp 0x4ec920
004eca15 mov eax, dword ptr [esi]
004eca17 jmp 0x4ec94c
004eca1c mov esi, dword ptr [esi]
004eca1e jmp 0x4ec972
004eca23 mov eax, dword ptr [eax]
004eca25 jmp 0x4ec99d
004eca2a mov ecx, dword ptr [esp + 0x28]
004eca2e mov dword ptr [esp + 0x9c], 0xffffffff
004eca39 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004eca3e mov ecx, dword ptr [esp + 0x94]
004eca45 pop edi
004eca46 mov dword ptr fs:[0], ecx
004eca4d pop esi
004eca4e pop ebp
004eca4f pop ebx
004eca50 mov esp, ebp
004eca52 pop ebp
004eca53 ret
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

