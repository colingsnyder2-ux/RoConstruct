You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0054e6b0 at 0x0054e6b0   (demangled: ?)
Target ABI from its own code: __thiscall, 4 stack argument dword(s) (ret 16). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>, <arg4>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0054e6b0 push ebp
0054e6b1 mov ebp, esp
0054e6b3 push -1
0054e6b5 push 0x7cd589
0054e6ba mov eax, dword ptr fs:[0]
0054e6c0 push eax
0054e6c1 sub esp, 0x50
0054e6c4 push esi
0054e6c5 mov eax, dword ptr [0x965cc0]
0054e6ca xor eax, ebp
0054e6cc push eax
0054e6cd lea eax, [ebp - 0xc]
0054e6d0 mov dword ptr fs:[0], eax
0054e6d6 mov dword ptr [ebp - 0x5c], ecx
0054e6d9 mov ecx, dword ptr [ebp - 0x5c]
0054e6dc call 0x54f980 ; func_0054f980
0054e6e1 sub eax, 1
0054e6e4 mov ecx, dword ptr [ebp - 0x5c]
0054e6e7 cmp eax, dword ptr [ecx + 0x1c]
0054e6ea ja 0x54e72b
0054e6ec push 0x80b28c ; 'map/set<T> too long'
0054e6f1 lea ecx, [ebp - 0x58]
0054e6f4 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0054e6fa mov dword ptr [ebp - 4], 0
0054e701 lea edx, [ebp - 0x58]
0054e704 push edx
0054e705 lea ecx, [ebp - 0x3c]
0054e708 call 0x402480 ; func_00402480
0054e70d push 0x8d0cc0
0054e712 lea eax, [ebp - 0x3c]
0054e715 push eax
0054e716 call 0x6a158c ; __CxxThrowException@8
0054e71b mov dword ptr [ebp - 4], 0xffffffff
0054e722 lea ecx, [ebp - 0x58]
0054e725 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0054e72b push 0
0054e72d mov ecx, dword ptr [ebp + 0x14]
0054e730 push ecx
0054e731 mov edx, dword ptr [ebp - 0x5c]
0054e734 mov eax, dword ptr [edx + 0x18]
0054e737 push eax
0054e738 mov ecx, dword ptr [ebp + 0x10]
0054e73b push ecx
0054e73c mov edx, dword ptr [ebp - 0x5c]
0054e73f mov eax, dword ptr [edx + 0x18]
0054e742 push eax
0054e743 mov ecx, dword ptr [ebp - 0x5c]
0054e746 call 0x54fb80 ; func_0054fb80
0054e74b mov dword ptr [ebp - 0x10], eax
0054e74e mov ecx, dword ptr [ebp - 0x5c]
0054e751 mov edx, dword ptr [ecx + 0x1c]
0054e754 add edx, 1
0054e757 mov eax, dword ptr [ebp - 0x5c]
0054e75a mov dword ptr [eax + 0x1c], edx
0054e75d mov ecx, dword ptr [ebp - 0x5c]
0054e760 mov edx, dword ptr [ebp + 0x10]
0054e763 cmp edx, dword ptr [ecx + 0x18]
0054e766 jne 0x54e791
0054e768 mov ecx, dword ptr [ebp - 0x5c]
0054e76b call 0x5423f0 ; func_005423f0
0054e770 mov ecx, dword ptr [ebp - 0x10]
0054e773 mov dword ptr [eax], ecx
0054e775 mov ecx, dword ptr [ebp - 0x5c]
0054e778 call 0x5508e0 ; ?_Lmost@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IBEAAPAU_
0054e77d mov edx, dword ptr [ebp - 0x10]
0054e780 mov dword ptr [eax], edx
0054e782 mov ecx, dword ptr [ebp - 0x5c]
0054e785 call 0x54cec0 ; func_0054cec0
0054e78a mov ecx, dword ptr [ebp - 0x10]
0054e78d mov dword ptr [eax], ecx
0054e78f jmp 0x54e7f5
0054e791 movzx edx, byte ptr [ebp + 0xc]
0054e795 test edx, edx
0054e797 je 0x54e7c8
0054e799 mov eax, dword ptr [ebp + 0x10]
0054e79c push eax
0054e79d call 0x54c630 ; func_0054c630
0054e7a2 add esp, 4
0054e7a5 mov ecx, dword ptr [ebp - 0x10]
0054e7a8 mov dword ptr [eax], ecx
0054e7aa mov ecx, dword ptr [ebp - 0x5c]
0054e7ad call 0x5508e0 ; ?_Lmost@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IBEAAPAU_
0054e7b2 mov edx, dword ptr [ebp + 0x10]
0054e7b5 cmp edx, dword ptr [eax]
0054e7b7 jne 0x54e7c6
0054e7b9 mov ecx, dword ptr [ebp - 0x5c]
0054e7bc call 0x5508e0 ; ?_Lmost@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IBEAAPAU_
0054e7c1 mov ecx, dword ptr [ebp - 0x10]
0054e7c4 mov dword ptr [eax], ecx
0054e7c6 jmp 0x54e7f5
0054e7c8 mov edx, dword ptr [ebp + 0x10]
0054e7cb push edx
0054e7cc call 0x541da0 ; func_00541da0
0054e7d1 add esp, 4
0054e7d4 mov ecx, dword ptr [ebp - 0x10]
0054e7d7 mov dword ptr [eax], ecx
0054e7d9 mov ecx, dword ptr [ebp - 0x5c]
0054e7dc call 0x54cec0 ; func_0054cec0
0054e7e1 mov edx, dword ptr [ebp + 0x10]
0054e7e4 cmp edx, dword ptr [eax]
0054e7e6 jne 0x54e7f5
0054e7e8 mov ecx, dword ptr [ebp - 0x5c]
0054e7eb call 0x54cec0 ; func_0054cec0
0054e7f0 mov ecx, dword ptr [ebp - 0x10]
0054e7f3 mov dword ptr [eax], ecx
0054e7f5 mov edx, dword ptr [ebp - 0x10]
0054e7f8 mov dword ptr [ebp - 0x14], edx
0054e7fb mov eax, dword ptr [ebp - 0x14]
0054e7fe push eax
0054e7ff call 0x54c640 ; func_0054c640
0054e804 add esp, 4
0054e807 mov ecx, dword ptr [eax]
0054e809 push ecx
0054e80a call 0x54c5f0 ; func_0054c5f0
0054e80f add esp, 4
0054e812 movsx edx, byte ptr [eax]
0054e815 test edx, edx
0054e817 jne 0x54eaeb
0054e81d mov eax, dword ptr [ebp - 0x14]
0054e820 push eax
0054e821 call 0x54c640 ; func_0054c640
0054e826 add esp, 4
0054e829 mov esi, eax
0054e82b mov ecx, dword ptr [ebp - 0x14]
0054e82e push ecx
0054e82f call 0x54c640 ; func_0054c640
0054e834 add esp, 4
0054e837 mov edx, dword ptr [eax]
0054e839 push edx
0054e83a call 0x54c640 ; func_0054c640
0054e83f add esp, 4
0054e842 mov eax, dword ptr [eax]
0054e844 push eax
0054e845 call 0x54c630 ; func_0054c630
0054e84a add esp, 4
0054e84d mov ecx, dword ptr [esi]
0054e84f cmp ecx, dword ptr [eax]
0054e851 jne 0x54e9a1
0054e857 mov edx, dword ptr [ebp - 0x14]
0054e85a push edx
0054e85b call 0x54c640 ; func_0054c640
0054e860 add esp, 4
0054e863 mov eax, dword ptr [eax]
0054e865 push eax
0054e866 call 0x54c640 ; func_0054c640
0054e86b add esp, 4
0054e86e mov ecx, dword ptr [eax]
0054e870 push ecx
0054e871 call 0x541da0 ; func_00541da0
0054e876 add esp, 4
0054e879 mov edx, dword ptr [eax]
0054e87b mov dword ptr [ebp + 0x10], edx
0054e87e mov eax, dword ptr [ebp + 0x10]
0054e881 push eax
0054e882 call 0x54c5f0 ; func_0054c5f0
0054e887 add esp, 4
0054e88a movsx ecx, byte ptr [eax]
0054e88d test ecx, ecx
0054e88f jne 0x54e900
0054e891 mov edx, dword ptr [ebp - 0x14]
0054e894 push edx
0054e895 call 0x54c640 ; func_0054c640
0054e89a add esp, 4
0054e89d mov eax, dword ptr [eax]
0054e89f push eax
0054e8a0 call 0x54c5f0 ; func_0054c5f0
0054e8a5 add esp, 4
0054e8a8 mov byte ptr [eax], 1
0054e8ab mov ecx, dword ptr [ebp + 0x10]
0054e8ae push ecx
0054e8af call 0x54c5f0 ; func_0054c5f0
0054e8b4 add esp, 4
0054e8b7 mov byte ptr [eax], 1
0054e8ba mov edx, dword ptr [ebp - 0x14]
0054e8bd push edx
0054e8be call 0x54c640 ; func_0054c640
0054e8c3 add esp, 4
0054e8c6 mov eax, dword ptr [eax]
0054e8c8 push eax
0054e8c9 call 0x54c640 ; func_0054c640
0054e8ce add esp, 4
0054e8d1 mov ecx, dword ptr [eax]
0054e8d3 push ecx
0054e8d4 call 0x54c5f0 ; func_0054c5f0
0054e8d9 add esp, 4
0054e8dc mov byte ptr [eax], 0
0054e8df mov edx, dword ptr [ebp - 0x14]
0054e8e2 push edx
0054e8e3 call 0x54c640 ; func_0054c640
0054e8e8 add esp, 4
0054e8eb mov eax, dword ptr [eax]
0054e8ed push eax
0054e8ee call 0x54c640 ; func_0054c640
0054e8f3 add esp, 4
0054e8f6 mov ecx, dword ptr [eax]
0054e8f8 mov dword ptr [ebp - 0x14], ecx
0054e8fb jmp 0x54e99c
0054e900 mov edx, dword ptr [ebp - 0x14]
0054e903 push edx
0054e904 call 0x54c640 ; func_0054c640
0054e909 add esp, 4
0054e90c mov eax, dword ptr [eax]
0054e90e push eax
0054e90f call 0x541da0 ; func_00541da0
0054e914 add esp, 4
0054e917 mov ecx, dword ptr [ebp - 0x14]
0054e91a cmp ecx, dword ptr [eax]
0054e91c jne 0x54e93b
0054e91e mov edx, dword ptr [ebp - 0x14]
0054e921 push edx
0054e922 call 0x54c640 ; func_0054c640
0054e927 add esp, 4
0054e92a mov eax, dword ptr [eax]
0054e92c mov dword ptr [ebp - 0x14], eax
0054e92f mov ecx, dword ptr [ebp - 0x14]
0054e932 push ecx
0054e933 mov ecx, dword ptr [ebp - 0x5c]
0054e936 call 0x54cd10 ; func_0054cd10
0054e93b mov edx, dword ptr [ebp - 0x14]
0054e93e push edx
0054e93f call 0x54c640 ; func_0054c640
0054e944 add esp, 4
0054e947 mov eax, dword ptr [eax]
0054e949 push eax
0054e94a call 0x54c5f0 ; func_0054c5f0
0054e94f add esp, 4
0054e952 mov byte ptr [eax], 1
0054e955 mov ecx, dword ptr [ebp - 0x14]
0054e958 push ecx
0054e959 call 0x54c640 ; func_0054c640
0054e95e add esp, 4
0054e961 mov edx, dword ptr [eax]
0054e963 push edx
0054e964 call 0x54c640 ; func_0054c640
0054e969 add esp, 4
0054e96c mov eax, dword ptr [eax]
0054e96e push eax
0054e96f call 0x54c5f0 ; func_0054c5f0
0054e974 add esp, 4
0054e977 mov byte ptr [eax], 0
0054e97a mov ecx, dword ptr [ebp - 0x14]
0054e97d push ecx
0054e97e call 0x54c640 ; func_0054c640
0054e983 add esp, 4
0054e986 mov edx, dword ptr [eax]
0054e988 push edx
0054e989 call 0x54c640 ; func_0054c640
0054e98e add esp, 4
0054e991 mov eax, dword ptr [eax]
0054e993 push eax
0054e994 mov ecx, dword ptr [ebp - 0x5c]
0054e997 call 0x54cee0 ; ?_Lrotate@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IAEXPAU
0054e99c jmp 0x54eae6
0054e9a1 mov ecx, dword ptr [ebp - 0x14]
0054e9a4 push ecx
0054e9a5 call 0x54c640 ; func_0054c640
0054e9aa add esp, 4
0054e9ad mov edx, dword ptr [eax]
0054e9af push edx
0054e9b0 call 0x54c640 ; func_0054c640
0054e9b5 add esp, 4
0054e9b8 mov eax, dword ptr [eax]
0054e9ba push eax
0054e9bb call 0x54c630 ; func_0054c630
0054e9c0 add esp, 4
0054e9c3 mov ecx, dword ptr [eax]
0054e9c5 mov dword ptr [ebp + 0x10], ecx
0054e9c8 mov edx, dword ptr [ebp + 0x10]
0054e9cb push edx
0054e9cc call 0x54c5f0 ; func_0054c5f0
0054e9d1 add esp, 4
0054e9d4 movsx eax, byte ptr [eax]
0054e9d7 test eax, eax
0054e9d9 jne 0x54ea4a
0054e9db mov ecx, dword ptr [ebp - 0x14]
0054e9de push ecx
0054e9df call 0x54c640 ; func_0054c640
0054e9e4 add esp, 4
0054e9e7 mov edx, dword ptr [eax]
0054e9e9 push edx
0054e9ea call 0x54c5f0 ; func_0054c5f0
0054e9ef add esp, 4
0054e9f2 mov byte ptr [eax], 1
0054e9f5 mov eax, dword ptr [ebp + 0x10]
0054e9f8 push eax
0054e9f9 call 0x54c5f0 ; func_0054c5f0
0054e9fe add esp, 4
0054ea01 mov byte ptr [eax], 1
0054ea04 mov ecx, dword ptr [ebp - 0x14]
0054ea07 push ecx
0054ea08 call 0x54c640 ; func_0054c640
0054ea0d add esp, 4
0054ea10 mov edx, dword ptr [eax]
0054ea12 push edx
0054ea13 call 0x54c640 ; func_0054c640
0054ea18 add esp, 4
0054ea1b mov eax, dword ptr [eax]
0054ea1d push eax
0054ea1e call 0x54c5f0 ; func_0054c5f0
0054ea23 add esp, 4
0054ea26 mov byte ptr [eax], 0
0054ea29 mov ecx, dword ptr [ebp - 0x14]
0054ea2c push ecx
0054ea2d call 0x54c640 ; func_0054c640
0054ea32 add esp, 4
0054ea35 mov edx, dword ptr [eax]
0054ea37 push edx
0054ea38 call 0x54c640 ; func_0054c640
0054ea3d add esp, 4
0054ea40 mov eax, dword ptr [eax]
0054ea42 mov dword ptr [ebp - 0x14], eax
0054ea45 jmp 0x54eae6
0054ea4a mov ecx, dword ptr [ebp - 0x14]
0054ea4d push ecx
0054ea4e call 0x54c640 ; func_0054c640
0054ea53 add esp, 4
0054ea56 mov edx, dword ptr [eax]
0054ea58 push edx
0054ea59 call 0x54c630 ; func_0054c630
0054ea5e add esp, 4
0054ea61 mov ecx, dword ptr [ebp - 0x14]
0054ea64 cmp ecx, dword ptr [eax]
0054ea66 jne 0x54ea85
0054ea68 mov edx, dword ptr [ebp - 0x14]
0054ea6b push edx
0054ea6c call 0x54c640 ; func_0054c640
0054ea71 add esp, 4
0054ea74 mov eax, dword ptr [eax]
0054ea76 mov dword ptr [ebp - 0x14], eax
0054ea79 mov ecx, dword ptr [ebp - 0x14]
0054ea7c push ecx
0054ea7d mov ecx, dword ptr [ebp - 0x5c]
0054ea80 call 0x54cee0 ; ?_Lrotate@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IAEXPAU
0054ea85 mov edx, dword ptr [ebp - 0x14]
0054ea88 push edx
0054ea89 call 0x54c640 ; func_0054c640
0054ea8e add esp, 4
0054ea91 mov eax, dword ptr [eax]
0054ea93 push eax
0054ea94 call 0x54c5f0 ; func_0054c5f0
0054ea99 add esp, 4
0054ea9c mov byte ptr [eax], 1
0054ea9f mov ecx, dword ptr [ebp - 0x14]
0054eaa2 push ecx
0054eaa3 call 0x54c640 ; func_0054c640
0054eaa8 add esp, 4
0054eaab mov edx, dword ptr [eax]
0054eaad push edx
0054eaae call 0x54c640 ; func_0054c640
0054eab3 add esp, 4
0054eab6 mov eax, dword ptr [eax]
0054eab8 push eax
0054eab9 call 0x54c5f0 ; func_0054c5f0
0054eabe add esp, 4
0054eac1 mov byte ptr [eax], 0
0054eac4 mov ecx, dword ptr [ebp - 0x14]
0054eac7 push ecx
0054eac8 call 0x54c640 ; func_0054c640
0054eacd add esp, 4
0054ead0 mov edx, dword ptr [eax]
0054ead2 push edx
0054ead3 call 0x54c640 ; func_0054c640
0054ead8 add esp, 4
0054eadb mov eax, dword ptr [eax]
0054eadd push eax
0054eade mov ecx, dword ptr [ebp - 0x5c]
0054eae1 call 0x54cd10 ; func_0054cd10
0054eae6 jmp 0x54e7fb
0054eaeb mov ecx, dword ptr [ebp - 0x5c]
0054eaee call 0x5423f0 ; func_005423f0
0054eaf3 mov ecx, dword ptr [eax]
0054eaf5 push ecx
0054eaf6 call 0x54c5f0 ; func_0054c5f0
0054eafb add esp, 4
0054eafe mov byte ptr [eax], 1
0054eb01 mov edx, dword ptr [ebp - 0x5c]
0054eb04 push edx
0054eb05 mov eax, dword ptr [ebp - 0x10]
0054eb08 push eax
0054eb09 mov ecx, dword ptr [ebp + 8]
0054eb0c call 0x54e320 ; ??0Quaternion@Ogre@@QAE@ABVRadian@1@ABVVector3@1@@Z
0054eb11 mov eax, dword ptr [ebp + 8]
0054eb14 mov ecx, dword ptr [ebp - 0xc]
0054eb17 mov dword ptr fs:[0], ecx
0054eb1e pop ecx
0054eb1f pop esi
0054eb20 mov esp, ebp
0054eb22 pop ebp
0054eb23 ret 0x10
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_0054f980: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_0054f980(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_00402480: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00402480(void* self, int unusedEdx, int a1);
fn_0054fb80: __thiscall member helper (ecx = object) taking 5 stack arg(s): extern "C" int __fastcall fn_0054fb80(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
fn_005423f0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx);
fn_0054cec0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_0054cec0(void* self, int unusedEdx);
fn_0054c630: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0054c630(void* self, int unusedEdx, int a1);
fn_00541da0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00541da0(void* self, int unusedEdx, int a1);
fn_0054c640: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0054c640(void* self, int unusedEdx, int a1);
fn_0054c5f0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0054c5f0(void* self, int unusedEdx, int a1);
fn_0054cd10: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0054cd10(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from templates-boost-1_34_1 roc_large_tree_c038c7cd2fa8574a.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /Od /Ob0 /GS /EHsc /MD
// roc-lib: templates-boost-1_34_1 roc_large_tree_c038c7cd2fa8574a.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 0.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0054e6b0 1142 bytes unit=RBX::RenderBase::Mesh

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: Recovery blocked. The supplied byte-exact analog is empty.
// The supplied helper declarations conflict with the disassembly:
// fn_0054f980 receives no stack arguments here, while its declaration requires
// six; fn_0054c630, fn_00541da0, fn_0054c640 and fn_0054c5f0 use caller
// stack cleanup here, but their supplied declarations require __fastcall.
// A byte-exact, ABI-correct function cannot be established from this evidence.

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.