You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0054f3f0 at 0x0054f3f0   (demangled: ?)
Target ABI from its own code: __thiscall, 4 stack argument dword(s) (ret 16). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>, <arg4>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0054f3f0 push ebp
0054f3f1 mov ebp, esp
0054f3f3 push -1
0054f3f5 push 0x7cd589
0054f3fa mov eax, dword ptr fs:[0]
0054f400 push eax
0054f401 sub esp, 0x50
0054f404 push esi
0054f405 mov eax, dword ptr [0x965cc0]
0054f40a xor eax, ebp
0054f40c push eax
0054f40d lea eax, [ebp - 0xc]
0054f410 mov dword ptr fs:[0], eax
0054f416 mov dword ptr [ebp - 0x5c], ecx
0054f419 mov ecx, dword ptr [ebp - 0x5c]
0054f41c call 0x543650 ; func_00543650
0054f421 sub eax, 1
0054f424 mov ecx, dword ptr [ebp - 0x5c]
0054f427 cmp eax, dword ptr [ecx + 0x1c]
0054f42a ja 0x54f46b
0054f42c push 0x80b28c ; 'map/set<T> too long'
0054f431 lea ecx, [ebp - 0x58]
0054f434 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0054f43a mov dword ptr [ebp - 4], 0
0054f441 lea edx, [ebp - 0x58]
0054f444 push edx
0054f445 lea ecx, [ebp - 0x3c]
0054f448 call 0x402480 ; func_00402480
0054f44d push 0x8d0cc0
0054f452 lea eax, [ebp - 0x3c]
0054f455 push eax
0054f456 call 0x6a158c ; __CxxThrowException@8
0054f45b mov dword ptr [ebp - 4], 0xffffffff
0054f462 lea ecx, [ebp - 0x58]
0054f465 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0054f46b push 0
0054f46d mov ecx, dword ptr [ebp + 0x14]
0054f470 push ecx
0054f471 mov edx, dword ptr [ebp - 0x5c]
0054f474 mov eax, dword ptr [edx + 0x18]
0054f477 push eax
0054f478 mov ecx, dword ptr [ebp + 0x10]
0054f47b push ecx
0054f47c mov edx, dword ptr [ebp - 0x5c]
0054f47f mov eax, dword ptr [edx + 0x18]
0054f482 push eax
0054f483 mov ecx, dword ptr [ebp - 0x5c]
0054f486 call 0x550a30 ; func_00550a30
0054f48b mov dword ptr [ebp - 0x10], eax
0054f48e mov ecx, dword ptr [ebp - 0x5c]
0054f491 mov edx, dword ptr [ecx + 0x1c]
0054f494 add edx, 1
0054f497 mov eax, dword ptr [ebp - 0x5c]
0054f49a mov dword ptr [eax + 0x1c], edx
0054f49d mov ecx, dword ptr [ebp - 0x5c]
0054f4a0 mov edx, dword ptr [ebp + 0x10]
0054f4a3 cmp edx, dword ptr [ecx + 0x18]
0054f4a6 jne 0x54f4d1
0054f4a8 mov ecx, dword ptr [ebp - 0x5c]
0054f4ab call 0x5423f0 ; func_005423f0
0054f4b0 mov ecx, dword ptr [ebp - 0x10]
0054f4b3 mov dword ptr [eax], ecx
0054f4b5 mov ecx, dword ptr [ebp - 0x5c]
0054f4b8 call 0x5508e0 ; ?_Lmost@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IBEAAPAU_
0054f4bd mov edx, dword ptr [ebp - 0x10]
0054f4c0 mov dword ptr [eax], edx
0054f4c2 mov ecx, dword ptr [ebp - 0x5c]
0054f4c5 call 0x54cec0 ; func_0054cec0
0054f4ca mov ecx, dword ptr [ebp - 0x10]
0054f4cd mov dword ptr [eax], ecx
0054f4cf jmp 0x54f535
0054f4d1 movzx edx, byte ptr [ebp + 0xc]
0054f4d5 test edx, edx
0054f4d7 je 0x54f508
0054f4d9 mov eax, dword ptr [ebp + 0x10]
0054f4dc push eax
0054f4dd call 0x54c630 ; func_0054c630
0054f4e2 add esp, 4
0054f4e5 mov ecx, dword ptr [ebp - 0x10]
0054f4e8 mov dword ptr [eax], ecx
0054f4ea mov ecx, dword ptr [ebp - 0x5c]
0054f4ed call 0x5508e0 ; ?_Lmost@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IBEAAPAU_
0054f4f2 mov edx, dword ptr [ebp + 0x10]
0054f4f5 cmp edx, dword ptr [eax]
0054f4f7 jne 0x54f506
0054f4f9 mov ecx, dword ptr [ebp - 0x5c]
0054f4fc call 0x5508e0 ; ?_Lmost@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IBEAAPAU_
0054f501 mov ecx, dword ptr [ebp - 0x10]
0054f504 mov dword ptr [eax], ecx
0054f506 jmp 0x54f535
0054f508 mov edx, dword ptr [ebp + 0x10]
0054f50b push edx
0054f50c call 0x541da0 ; func_00541da0
0054f511 add esp, 4
0054f514 mov ecx, dword ptr [ebp - 0x10]
0054f517 mov dword ptr [eax], ecx
0054f519 mov ecx, dword ptr [ebp - 0x5c]
0054f51c call 0x54cec0 ; func_0054cec0
0054f521 mov edx, dword ptr [ebp + 0x10]
0054f524 cmp edx, dword ptr [eax]
0054f526 jne 0x54f535
0054f528 mov ecx, dword ptr [ebp - 0x5c]
0054f52b call 0x54cec0 ; func_0054cec0
0054f530 mov ecx, dword ptr [ebp - 0x10]
0054f533 mov dword ptr [eax], ecx
0054f535 mov edx, dword ptr [ebp - 0x10]
0054f538 mov dword ptr [ebp - 0x14], edx
0054f53b mov eax, dword ptr [ebp - 0x14]
0054f53e push eax
0054f53f call 0x54c640 ; func_0054c640
0054f544 add esp, 4
0054f547 mov ecx, dword ptr [eax]
0054f549 push ecx
0054f54a call 0x543630 ; func_00543630
0054f54f add esp, 4
0054f552 movsx edx, byte ptr [eax]
0054f555 test edx, edx
0054f557 jne 0x54f82b
0054f55d mov eax, dword ptr [ebp - 0x14]
0054f560 push eax
0054f561 call 0x54c640 ; func_0054c640
0054f566 add esp, 4
0054f569 mov esi, eax
0054f56b mov ecx, dword ptr [ebp - 0x14]
0054f56e push ecx
0054f56f call 0x54c640 ; func_0054c640
0054f574 add esp, 4
0054f577 mov edx, dword ptr [eax]
0054f579 push edx
0054f57a call 0x54c640 ; func_0054c640
0054f57f add esp, 4
0054f582 mov eax, dword ptr [eax]
0054f584 push eax
0054f585 call 0x54c630 ; func_0054c630
0054f58a add esp, 4
0054f58d mov ecx, dword ptr [esi]
0054f58f cmp ecx, dword ptr [eax]
0054f591 jne 0x54f6e1
0054f597 mov edx, dword ptr [ebp - 0x14]
0054f59a push edx
0054f59b call 0x54c640 ; func_0054c640
0054f5a0 add esp, 4
0054f5a3 mov eax, dword ptr [eax]
0054f5a5 push eax
0054f5a6 call 0x54c640 ; func_0054c640
0054f5ab add esp, 4
0054f5ae mov ecx, dword ptr [eax]
0054f5b0 push ecx
0054f5b1 call 0x541da0 ; func_00541da0
0054f5b6 add esp, 4
0054f5b9 mov edx, dword ptr [eax]
0054f5bb mov dword ptr [ebp + 0x10], edx
0054f5be mov eax, dword ptr [ebp + 0x10]
0054f5c1 push eax
0054f5c2 call 0x543630 ; func_00543630
0054f5c7 add esp, 4
0054f5ca movsx ecx, byte ptr [eax]
0054f5cd test ecx, ecx
0054f5cf jne 0x54f640
0054f5d1 mov edx, dword ptr [ebp - 0x14]
0054f5d4 push edx
0054f5d5 call 0x54c640 ; func_0054c640
0054f5da add esp, 4
0054f5dd mov eax, dword ptr [eax]
0054f5df push eax
0054f5e0 call 0x543630 ; func_00543630
0054f5e5 add esp, 4
0054f5e8 mov byte ptr [eax], 1
0054f5eb mov ecx, dword ptr [ebp + 0x10]
0054f5ee push ecx
0054f5ef call 0x543630 ; func_00543630
0054f5f4 add esp, 4
0054f5f7 mov byte ptr [eax], 1
0054f5fa mov edx, dword ptr [ebp - 0x14]
0054f5fd push edx
0054f5fe call 0x54c640 ; func_0054c640
0054f603 add esp, 4
0054f606 mov eax, dword ptr [eax]
0054f608 push eax
0054f609 call 0x54c640 ; func_0054c640
0054f60e add esp, 4
0054f611 mov ecx, dword ptr [eax]
0054f613 push ecx
0054f614 call 0x543630 ; func_00543630
0054f619 add esp, 4
0054f61c mov byte ptr [eax], 0
0054f61f mov edx, dword ptr [ebp - 0x14]
0054f622 push edx
0054f623 call 0x54c640 ; func_0054c640
0054f628 add esp, 4
0054f62b mov eax, dword ptr [eax]
0054f62d push eax
0054f62e call 0x54c640 ; func_0054c640
0054f633 add esp, 4
0054f636 mov ecx, dword ptr [eax]
0054f638 mov dword ptr [ebp - 0x14], ecx
0054f63b jmp 0x54f6dc
0054f640 mov edx, dword ptr [ebp - 0x14]
0054f643 push edx
0054f644 call 0x54c640 ; func_0054c640
0054f649 add esp, 4
0054f64c mov eax, dword ptr [eax]
0054f64e push eax
0054f64f call 0x541da0 ; func_00541da0
0054f654 add esp, 4
0054f657 mov ecx, dword ptr [ebp - 0x14]
0054f65a cmp ecx, dword ptr [eax]
0054f65c jne 0x54f67b
0054f65e mov edx, dword ptr [ebp - 0x14]
0054f661 push edx
0054f662 call 0x54c640 ; func_0054c640
0054f667 add esp, 4
0054f66a mov eax, dword ptr [eax]
0054f66c mov dword ptr [ebp - 0x14], eax
0054f66f mov ecx, dword ptr [ebp - 0x14]
0054f672 push ecx
0054f673 mov ecx, dword ptr [ebp - 0x5c]
0054f676 call 0x550900 ; ?_Lrotate@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IAEXPAU
0054f67b mov edx, dword ptr [ebp - 0x14]
0054f67e push edx
0054f67f call 0x54c640 ; func_0054c640
0054f684 add esp, 4
0054f687 mov eax, dword ptr [eax]
0054f689 push eax
0054f68a call 0x543630 ; func_00543630
0054f68f add esp, 4
0054f692 mov byte ptr [eax], 1
0054f695 mov ecx, dword ptr [ebp - 0x14]
0054f698 push ecx
0054f699 call 0x54c640 ; func_0054c640
0054f69e add esp, 4
0054f6a1 mov edx, dword ptr [eax]
0054f6a3 push edx
0054f6a4 call 0x54c640 ; func_0054c640
0054f6a9 add esp, 4
0054f6ac mov eax, dword ptr [eax]
0054f6ae push eax
0054f6af call 0x543630 ; func_00543630
0054f6b4 add esp, 4
0054f6b7 mov byte ptr [eax], 0
0054f6ba mov ecx, dword ptr [ebp - 0x14]
0054f6bd push ecx
0054f6be call 0x54c640 ; func_0054c640
0054f6c3 add esp, 4
0054f6c6 mov edx, dword ptr [eax]
0054f6c8 push edx
0054f6c9 call 0x54c640 ; func_0054c640
0054f6ce add esp, 4
0054f6d1 mov eax, dword ptr [eax]
0054f6d3 push eax
0054f6d4 mov ecx, dword ptr [ebp - 0x5c]
0054f6d7 call 0x544070 ; func_00544070
0054f6dc jmp 0x54f826
0054f6e1 mov ecx, dword ptr [ebp - 0x14]
0054f6e4 push ecx
0054f6e5 call 0x54c640 ; func_0054c640
0054f6ea add esp, 4
0054f6ed mov edx, dword ptr [eax]
0054f6ef push edx
0054f6f0 call 0x54c640 ; func_0054c640
0054f6f5 add esp, 4
0054f6f8 mov eax, dword ptr [eax]
0054f6fa push eax
0054f6fb call 0x54c630 ; func_0054c630
0054f700 add esp, 4
0054f703 mov ecx, dword ptr [eax]
0054f705 mov dword ptr [ebp + 0x10], ecx
0054f708 mov edx, dword ptr [ebp + 0x10]
0054f70b push edx
0054f70c call 0x543630 ; func_00543630
0054f711 add esp, 4
0054f714 movsx eax, byte ptr [eax]
0054f717 test eax, eax
0054f719 jne 0x54f78a
0054f71b mov ecx, dword ptr [ebp - 0x14]
0054f71e push ecx
0054f71f call 0x54c640 ; func_0054c640
0054f724 add esp, 4
0054f727 mov edx, dword ptr [eax]
0054f729 push edx
0054f72a call 0x543630 ; func_00543630
0054f72f add esp, 4
0054f732 mov byte ptr [eax], 1
0054f735 mov eax, dword ptr [ebp + 0x10]
0054f738 push eax
0054f739 call 0x543630 ; func_00543630
0054f73e add esp, 4
0054f741 mov byte ptr [eax], 1
0054f744 mov ecx, dword ptr [ebp - 0x14]
0054f747 push ecx
0054f748 call 0x54c640 ; func_0054c640
0054f74d add esp, 4
0054f750 mov edx, dword ptr [eax]
0054f752 push edx
0054f753 call 0x54c640 ; func_0054c640
0054f758 add esp, 4
0054f75b mov eax, dword ptr [eax]
0054f75d push eax
0054f75e call 0x543630 ; func_00543630
0054f763 add esp, 4
0054f766 mov byte ptr [eax], 0
0054f769 mov ecx, dword ptr [ebp - 0x14]
0054f76c push ecx
0054f76d call 0x54c640 ; func_0054c640
0054f772 add esp, 4
0054f775 mov edx, dword ptr [eax]
0054f777 push edx
0054f778 call 0x54c640 ; func_0054c640
0054f77d add esp, 4
0054f780 mov eax, dword ptr [eax]
0054f782 mov dword ptr [ebp - 0x14], eax
0054f785 jmp 0x54f826
0054f78a mov ecx, dword ptr [ebp - 0x14]
0054f78d push ecx
0054f78e call 0x54c640 ; func_0054c640
0054f793 add esp, 4
0054f796 mov edx, dword ptr [eax]
0054f798 push edx
0054f799 call 0x54c630 ; func_0054c630
0054f79e add esp, 4
0054f7a1 mov ecx, dword ptr [ebp - 0x14]
0054f7a4 cmp ecx, dword ptr [eax]
0054f7a6 jne 0x54f7c5
0054f7a8 mov edx, dword ptr [ebp - 0x14]
0054f7ab push edx
0054f7ac call 0x54c640 ; func_0054c640
0054f7b1 add esp, 4
0054f7b4 mov eax, dword ptr [eax]
0054f7b6 mov dword ptr [ebp - 0x14], eax
0054f7b9 mov ecx, dword ptr [ebp - 0x14]
0054f7bc push ecx
0054f7bd mov ecx, dword ptr [ebp - 0x5c]
0054f7c0 call 0x544070 ; func_00544070
0054f7c5 mov edx, dword ptr [ebp - 0x14]
0054f7c8 push edx
0054f7c9 call 0x54c640 ; func_0054c640
0054f7ce add esp, 4
0054f7d1 mov eax, dword ptr [eax]
0054f7d3 push eax
0054f7d4 call 0x543630 ; func_00543630
0054f7d9 add esp, 4
0054f7dc mov byte ptr [eax], 1
0054f7df mov ecx, dword ptr [ebp - 0x14]
0054f7e2 push ecx
0054f7e3 call 0x54c640 ; func_0054c640
0054f7e8 add esp, 4
0054f7eb mov edx, dword ptr [eax]
0054f7ed push edx
0054f7ee call 0x54c640 ; func_0054c640
0054f7f3 add esp, 4
0054f7f6 mov eax, dword ptr [eax]
0054f7f8 push eax
0054f7f9 call 0x543630 ; func_00543630
0054f7fe add esp, 4
0054f801 mov byte ptr [eax], 0
0054f804 mov ecx, dword ptr [ebp - 0x14]
0054f807 push ecx
0054f808 call 0x54c640 ; func_0054c640
0054f80d add esp, 4
0054f810 mov edx, dword ptr [eax]
0054f812 push edx
0054f813 call 0x54c640 ; func_0054c640
0054f818 add esp, 4
0054f81b mov eax, dword ptr [eax]
0054f81d push eax
0054f81e mov ecx, dword ptr [ebp - 0x5c]
0054f821 call 0x550900 ; ?_Lrotate@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@IAEXPAU
0054f826 jmp 0x54f53b
0054f82b mov ecx, dword ptr [ebp - 0x5c]
0054f82e call 0x5423f0 ; func_005423f0
0054f833 mov ecx, dword ptr [eax]
0054f835 push ecx
0054f836 call 0x543630 ; func_00543630
0054f83b add esp, 4
0054f83e mov byte ptr [eax], 1
0054f841 mov edx, dword ptr [ebp - 0x5c]
0054f844 push edx
0054f845 mov eax, dword ptr [ebp - 0x10]
0054f848 push eax
0054f849 mov ecx, dword ptr [ebp + 8]
0054f84c call 0x54e320 ; ??0Quaternion@Ogre@@QAE@ABVRadian@1@ABVVector3@1@@Z
0054f851 mov eax, dword ptr [ebp + 8]
0054f854 mov ecx, dword ptr [ebp - 0xc]
0054f857 mov dword ptr fs:[0], ecx
0054f85e pop ecx
0054f85f pop esi
0054f860 mov esp, ebp
0054f862 pop ebp
0054f863 ret 0x10
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_00543650: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_00543650(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_00402480: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00402480(void* self, int unusedEdx, int a1);
fn_00550a30: __thiscall member helper (ecx = object) taking 5 stack arg(s): extern "C" int __fastcall fn_00550a30(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
fn_005423f0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx);
fn_0054cec0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_0054cec0(void* self, int unusedEdx);
fn_0054c630: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0054c630(void* self, int unusedEdx, int a1);
fn_00541da0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00541da0(void* self, int unusedEdx, int a1);
fn_0054c640: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0054c640(void* self, int unusedEdx, int a1);
fn_00543630: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00543630(void* self, int unusedEdx, int a1);
fn_00544070: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00544070(void* self, int unusedEdx, int a1);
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
== 0054f3f0 1142 bytes unit=seg_00540000

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: Recovery blocked. The promised byte-exact analog source is empty.
// The supplied helper ABIs conflict with the disassembly: fn_00543650 is
// called with no stack arguments, and fn_0054c630, fn_00541da0,
// fn_0054c640, and fn_00543630 use caller stack cleanup.
// The analog's stated /Od /Ob0 /GS flags also conflict with required flags.
// No byte-exact implementation can be verified from this packet.

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.