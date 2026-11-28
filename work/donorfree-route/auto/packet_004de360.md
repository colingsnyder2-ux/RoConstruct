You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004de360 at 0x004de360   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004de360 push ebp
004de361 mov ebp, esp
004de363 and esp, 0xfffffff8
004de366 push -1
004de368 push 0x7ca2de
004de36d mov eax, dword ptr fs:[0]
004de373 push eax
004de374 mov dword ptr fs:[0], esp
004de37b sub esp, 0x188
004de381 mov eax, dword ptr [ebp + 8]
004de384 push ebx
004de385 push esi
004de386 mov esi, dword ptr [ebp + 0x10]
004de389 push edi
004de38a push eax
004de38b lea ecx, [esp + 0x94]
004de392 push ecx
004de393 and esi, 7
004de396 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de39b fld dword ptr [esp + 0xa0]
004de3a2 fabs
004de3a4 mov ebx, 4
004de3a9 fld dword ptr [esp + 0x9c]
004de3b0 add esp, 8
004de3b3 fabs
004de3b5 fld dword ptr [esp + 0x90]
004de3bc fabs
004de3be fld dword ptr [ebp + 0xc]
004de3c1 fsub st(1), st(0)
004de3c3 fsubp st(2)
004de3c5 fstp dword ptr [esp + 0x14]
004de3c9 fstp dword ptr [esp + 0x18]
004de3cd fstp dword ptr [esp + 0x1c]
004de3d1 fldz
004de3d3 fst dword ptr [esp + 0x28]
004de3d7 fst dword ptr [esp + 0x2c]
004de3db fld st(0)
004de3dd fxch st(1)
004de3df fst dword ptr [esp + 0x3c]
004de3e3 cmp esi, ebx
004de3e5 ja 0x4de497
004de3eb jmp dword ptr [esi*4 + 0x4def6c]
004de3f2 fstp st(0)
004de3f4 lea edx, [esp + 0x4c]
004de3f8 fstp st(0)
004de3fa push edx
004de3fb fld dword ptr [0x9413c4]
004de401 lea ecx, [esp + 0x18]
004de405 fstp dword ptr [esp + 0x3c]
004de409 fld dword ptr [0x9413c8]
004de40f fstp dword ptr [esp + 0x40]
004de413 call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004de418 fld dword ptr [eax]
004de41a fld dword ptr [0x81c434]
004de420 fmul st(1), st(0)
004de422 fmul dword ptr [eax + 4]
004de425 fxch st(1)
004de427 fstp dword ptr [esp + 0x28]
004de42b fstp dword ptr [esp + 0x2c]
004de42f fld dword ptr [esp + 0x38]
004de433 fldz
004de435 jmp 0x4de497
004de437 fld dword ptr [0x81c434]
004de43d fstp dword ptr [esp + 0x28]
004de441 fld dword ptr [0x826e6c]
004de447 fstp dword ptr [esp + 0x2c]
004de44b jmp 0x4de497
004de44d fld dword ptr [0x81c434]
004de453 fstp dword ptr [esp + 0x28]
004de457 fld dword ptr [0x826e6c]
004de45d fstp dword ptr [esp + 0x2c]
004de461 fld dword ptr [0x826e68]
004de467 jmp 0x4de493
004de469 fld dword ptr [0x81c434]
004de46f fst dword ptr [esp + 0x28]
004de473 fstp dword ptr [esp + 0x2c]
004de477 fld dword ptr [0x826e64]
004de47d jmp 0x4de493
004de47f fld dword ptr [0x81c434]
004de485 fst dword ptr [esp + 0x28]
004de489 fstp dword ptr [esp + 0x2c]
004de48d fld dword ptr [0x826e60]
004de493 fstp dword ptr [esp + 0x3c]
004de497 fld dword ptr [ebp + 0x14]
004de49a mov eax, dword ptr [0x972790]
004de49f fmul dword ptr [0x826e44]
004de4a5 faddp st(2)
004de4a7 fxch st(1)
004de4a9 fstp dword ptr [esp + 0x38]
004de4ad test al, 1
004de4af jne 0x4de4c5
004de4b1 or eax, 1
004de4b4 fst dword ptr [0x972788]
004de4ba fst dword ptr [0x97278c]
004de4c0 mov dword ptr [0x972790], eax
004de4c5 test al, 2
004de4c7 jne 0x4de4df
004de4c9 or eax, 2
004de4cc fst dword ptr [0x972780]
004de4d2 fstp dword ptr [0x972784]
004de4d8 mov dword ptr [0x972790], eax
004de4dd jmp 0x4de4e1
004de4df fstp st(0)
004de4e1 cmp byte ptr [0x97275c], 0
004de4e8 fld dword ptr [0x819bac]
004de4ee jne 0x4de7e0
004de4f4 mov edi, dword ptr [0x8027b0] ; MSVCR90!rand
004de4fa fstp st(0)
004de4fc call edi
004de4fe mov dword ptr [esp + 0x10], eax
004de502 fild dword ptr [esp + 0x10]
004de506 fmul dword ptr [0x826e5c]
004de50c fsub dword ptr [0x826e3c]
004de512 fstp dword ptr [esp + 0x58]
004de516 call edi
004de518 mov dword ptr [esp + 0x10], eax
004de51c fild dword ptr [esp + 0x10]
004de520 fmul dword ptr [0x826e5c]
004de526 fsub dword ptr [0x826e3c]
004de52c fstp dword ptr [esp + 0x5c]
004de530 call edi
004de532 mov dword ptr [esp + 0x10], eax
004de536 fild dword ptr [esp + 0x10]
004de53a fmul dword ptr [0x826e40]
004de540 fcomp dword ptr [0x819bac]
004de546 fnstsw ax
004de548 fld dword ptr [esp + 0x58]
004de54c test ah, 0x41
004de54f je 0x4de553
004de551 fchs
004de553 fstp dword ptr [esp + 0x4c]
004de557 call edi
004de559 mov dword ptr [esp + 0x10], eax
004de55d fild dword ptr [esp + 0x10]
004de561 fmul dword ptr [0x826e40]
004de567 fld dword ptr [0x819bac]
004de56d fcom st(1)
004de56f fnstsw ax
004de571 fstp st(1)
004de573 fld dword ptr [esp + 0x5c]
004de577 fld st(0)
004de579 test ah, 5
004de57c jnp 0x4de580
004de57e fchs
004de580 fld dword ptr [esp + 0x58]
004de584 fst dword ptr [0x972788]
004de58a fxch st(2)
004de58c fst dword ptr [0x97278c]
004de592 fld dword ptr [esp + 0x4c]
004de596 fst dword ptr [0x972780]
004de59c fxch st(2)
004de59e fst dword ptr [0x972784]
004de5a4 fxch st(1)
004de5a6 fxch st(2)
004de5a8 fxch st(1)
004de5aa xor edi, edi
004de5ac cmp esi, edi
004de5ae jne 0x4de805
004de5b4 fstp st(4)
004de5b6 lea eax, [esp + 0x90]
004de5bd fxch st(2)
004de5bf push eax
004de5c0 fst dword ptr [esp + 0x94]
004de5c7 lea ecx, [esp + 0x88]
004de5ce fxch st(1)
004de5d0 push ecx
004de5d1 fst dword ptr [esp + 0x9c]
004de5d8 fld1
004de5da fst dword ptr [esp + 0xa0]
004de5e1 fst dword ptr [esp + 0x5c]
004de5e5 fst dword ptr [esp + 0xc8]
004de5ec fstp dword ptr [esp + 0xd4]
004de5f3 fxch st(1)
004de5f5 fstp dword ptr [esp + 0x54]
004de5f9 fxch st(2)
004de5fb fst dword ptr [esp + 0x58]
004de5ff fstp dword ptr [esp + 0xd0]
004de606 fst dword ptr [esp + 0xc0]
004de60d fstp dword ptr [esp + 0xcc]
004de614 fstp dword ptr [esp + 0xc4]
004de61b call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de620 fld dword ptr [esp + 0x1c]
004de624 lea edx, [esp + 0x48]
004de628 fchs
004de62a push edx
004de62b fstp dword ptr [esp + 0x4c]
004de62f lea eax, [esp + 0x84]
004de636 fld dword ptr [esp + 0x24]
004de63a push eax
004de63b fchs
004de63d fstp dword ptr [esp + 0x54]
004de641 fld dword ptr [esp + 0x2c]
004de645 fstp dword ptr [esp + 0x58]
004de649 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de64e push 1
004de650 lea ecx, [esp + 0x4c]
004de654 push ecx
004de655 lea edx, [esp + 0x9c]
004de65c push edx
004de65d lea eax, [esp + 0x94]
004de664 push eax
004de665 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004de66a lea ecx, [esp + 0xd8]
004de671 push ecx
004de672 lea edx, [esp + 0xa8]
004de679 mov esi, eax
004de67b push edx
004de67c mov dword ptr [esp + 0x4c], esi
004de680 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de685 fld dword ptr [esp + 0x3c]
004de689 fstp dword ptr [esp + 0x68]
004de68d lea eax, [esp + 0x68]
004de691 fld dword ptr [esp + 0x40]
004de695 push eax
004de696 fchs
004de698 lea ecx, [esp + 0xa4]
004de69f fstp dword ptr [esp + 0x70]
004de6a3 push ecx
004de6a4 fld dword ptr [esp + 0x4c]
004de6a8 fstp dword ptr [esp + 0x78]
004de6ac call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de6b1 push 1
004de6b3 lea edx, [esp + 0x6c]
004de6b7 push edx
004de6b8 lea eax, [esp + 0xbc]
004de6bf push eax
004de6c0 lea ecx, [esp + 0xb4]
004de6c7 push ecx
004de6c8 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004de6cd add esp, 0x40
004de6d0 mov edi, eax
004de6d2 lea edx, [esp + 0xc4]
004de6d9 push edx
004de6da lea eax, [esp + 0x88]
004de6e1 push eax
004de6e2 mov dword ptr [esp + 0x3c], edi
004de6e6 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de6eb fld dword ptr [esp + 0x1c]
004de6ef fstp dword ptr [esp + 0x48]
004de6f3 fld dword ptr [esp + 0x20]
004de6f7 lea ecx, [esp + 0x48]
004de6fb fstp dword ptr [esp + 0x4c]
004de6ff push ecx
004de700 fld dword ptr [esp + 0x28]
004de704 lea edx, [esp + 0x84]
004de70b push edx
004de70c fstp dword ptr [esp + 0x58]
004de710 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de715 push 1
004de717 lea eax, [esp + 0x4c]
004de71b push eax
004de71c lea ecx, [esp + 0x9c]
004de723 push ecx
004de724 lea edx, [esp + 0x94]
004de72b push edx
004de72c call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004de731 mov ebx, eax
004de733 lea eax, [esp + 0x6c]
004de737 push eax
004de738 lea ecx, [esp + 0xa8]
004de73f push ecx
004de740 mov dword ptr [esp + 0x38], ebx
004de744 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de749 fld dword ptr [esp + 0x3c]
004de74d fchs
004de74f lea edx, [esp + 0x68]
004de753 fstp dword ptr [esp + 0x68]
004de757 push edx
004de758 fld dword ptr [esp + 0x44]
004de75c lea eax, [esp + 0xa4]
004de763 fstp dword ptr [esp + 0x70]
004de767 push eax
004de768 fld dword ptr [esp + 0x4c]
004de76c fstp dword ptr [esp + 0x78]
004de770 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004de775 push 1
004de777 lea ecx, [esp + 0x6c]
004de77b push ecx
004de77c lea edx, [esp + 0xbc]
004de783 push edx
004de784 lea eax, [esp + 0xb4]
004de78b push eax
004de78c call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004de791 add esp, 0x40
004de794 lea ecx, [esp + 0x30]
004de798 push ecx
004de799 lea edx, [esp + 0x14]
004de79d push edx
004de79e mov edx, dword ptr [ebp + 0x18]
004de7a1 mov dword ptr [esp + 0x38], eax
004de7a5 lea eax, [esp + 0x3c]
004de7a9 push eax
004de7aa lea ecx, [esp + 0x30]
004de7ae push ecx
004de7af mov ecx, dword ptr [edx]
004de7b1 add ecx, 0xc
004de7b4 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004de7b9 mov eax, dword ptr [ebp + 0x1c]
004de7bc mov ecx, dword ptr [esp + 0x30]
004de7c0 mov dword ptr [eax], esi
004de7c2 mov dword ptr [eax + 4], edi
004de7c5 mov dword ptr [eax + 8], ebx
004de7c8 mov dword ptr [eax + 0xc], ecx
004de7cb mov ecx, dword ptr [esp + 0x194]
004de7d2 mov dword ptr fs:[0], ecx
004de7d9 pop edi
004de7da pop esi
004de7db pop ebx
004de7dc mov esp, ebp
004de7de pop ebp
004de7df ret
004de7e0 fld dword ptr [0x972788]
004de7e6 fst dword ptr [esp + 0x58]
004de7ea fld dword ptr [0x97278c]
004de7f0 fst dword ptr [esp + 0x5c]
004de7f4 fld dword ptr [0x972780]
004de7fa fld dword ptr [0x972784]
004de800 jmp 0x4de5aa
004de805 fld dword ptr [esp + 0x14]
004de809 lea edx, [esp + 0x4c]
004de80d fchs
004de80f push edx
004de810 fstp dword ptr [esp + 0x64]
004de814 lea ecx, [esp + 0x18]
004de818 fxch st(1)
004de81a fsubrp st(3)
004de81c fsubrp st(1)
004de81e fxch st(1)
004de820 fmul st(2)
004de822 fstp dword ptr [esp + 0x14]
004de826 fmulp st(1)
004de828 fstp dword ptr [esp + 0x38]
004de82c call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004de831 fld dword ptr [esp + 0x10]
004de835 mov dword ptr [esp + 0x30], edi
004de839 fdiv dword ptr [eax]
004de83b fstp dword ptr [esp + 0xb0]
004de842 fld dword ptr [esp + 0x34]
004de846 fdiv dword ptr [eax + 4]
004de849 fstp dword ptr [esp + 0xb4]
004de850 fld dword ptr [esp + 0x58]
004de854 fstp dword ptr [esp + 0x4c]
004de858 test byte ptr [0x972790], bl
004de85e jne 0x4de88f
004de860 or dword ptr [0x972790], ebx
004de866 mov ecx, 0x972768
004de86b mov dword ptr [esp + 0x19c], edi
004de872 call 0x4293d0 ; ??0?$vector@PBVtrackable@signals@boost@@V?$allocator@PBVtrackable@signals@boost@@@std@@@st
004de877 push 0x7fc510
004de87c call 0x6a17af ; _atexit
004de881 add esp, 4
004de884 mov dword ptr [esp + 0x19c], 0xffffffff
004de88f mov ecx, dword ptr [0x972778]
004de895 mov eax, dword ptr [0x972774]
004de89a mov ebx, ecx
004de89c cmp eax, ecx
004de89e jbe 0x4de8b1
004de8a0 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004de8a6 mov ecx, dword ptr [0x972778]
004de8ac mov eax, dword ptr [0x972774]
004de8b1 mov esi, dword ptr [0x972768]
004de8b7 mov edi, eax
004de8b9 cmp eax, ecx
004de8bb jbe 0x4de8c3
004de8bd call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004de8c3 mov eax, dword ptr [0x972768]
004de8c8 push ebx
004de8c9 push esi
004de8ca push edi
004de8cb push eax
004de8cc lea ecx, [esp + 0xac]
004de8d3 push ecx
004de8d4 mov ecx, 0x972768
004de8d9 call 0x445dc0 ; ?erase@?$vector@PAVLDrawItem@LDraw2Lua@RBX@@V?$allocator@PAVLDrawItem@LDraw2Lua@RBX@@@std@
004de8de fld dword ptr [esp + 0x14]
004de8e2 fld dword ptr [esp + 0x60]
004de8e6 fcom st(1)
004de8e8 fnstsw ax
004de8ea test ah, 5
004de8ed jp 0x4dee95
004de8f3 fld dword ptr [0x826e58]
004de8f9 fld dword ptr [esp + 0x18]
004de8fd fld dword ptr [esp + 0x4c]
004de901 jmp 0x4de90b
004de903 fxch st(3)
004de905 fxch st(4)
004de907 fxch st(1)
004de909 fxch st(3)
004de90b fld dword ptr [esp + 0x28]
004de90f fadd st(4)
004de911 fst dword ptr [esp + 0x10]
004de915 fcomp st(5)
004de917 fnstsw ax
004de919 fstp st(4)
004de91b test ah, 0x41
004de91e lea eax, [esp + 0x14]
004de922 je 0x4de928
004de924 lea eax, [esp + 0x10]
004de928 fld dword ptr [eax]
004de92a mov dword ptr [esp + 0x24], 0
004de932 fst dword ptr [esp + 0x70]
004de936 fld dword ptr [esp + 0xb0]
004de93d fadd st(5)
004de93f fstp dword ptr [esp + 0x68]
004de943 fld st(1)
004de945 fchs
004de947 fst dword ptr [esp + 0x64]
004de94b fld dword ptr [esp + 0x5c]
004de94f fst dword ptr [esp + 0x50]
004de953 fxch st(1)
004de955 fcom st(3)
004de957 fnstsw ax
004de959 test ah, 5
004de95c jp 0x4dee8b
004de962 fxch st(2)
004de964 fsubrp st(5)
004de966 fxch st(4)
004de968 fmul dword ptr [0x826e54]
004de96e fstp dword ptr [esp + 0xa8]
004de975 jmp 0x4de98d
004de977 fld dword ptr [0x826e58]
004de97d fld dword ptr [esp + 0x4c]
004de981 fxch st(4)
004de983 fxch st(2)
004de985 fxch st(3)
004de987 fxch st(1)
004de989 fxch st(2)
004de98b fxch st(1)
004de98d fld dword ptr [esp + 0x2c]
004de991 fadd st(1)
004de993 fst dword ptr [esp + 0x10]
004de997 fcomp st(2)
004de999 fnstsw ax
004de99b fstp st(1)
004de99d test ah, 0x41
004de9a0 lea eax, [esp + 0x18]
004de9a4 je 0x4de9aa
004de9a6 lea eax, [esp + 0x10]
004de9aa fld dword ptr [eax]
004de9ac lea edx, [esp + 0x100]
004de9b3 fst dword ptr [esp + 0x74]
004de9b7 push edx
004de9b8 fld dword ptr [esp + 0xb8]
004de9bf lea eax, [esp + 0x14c]
004de9c6 fadd st(4)
004de9c8 push eax
004de9c9 fstp dword ptr [esp + 0x74]
004de9cd fld dword ptr [esp + 0x40]
004de9d1 fld st(0)
004de9d3 fadd st(4)
004de9d5 fst dword ptr [esp + 0xd8]
004de9dc fxch st(2)
004de9de fsubrp st(3)
004de9e0 fxch st(2)
004de9e2 fmul dword ptr [0x826e50]
004de9e8 fld dword ptr [esp + 0x44]
004de9ec fadd st(1), st(0)
004de9ee fxch st(1)
004de9f0 fst dword ptr [esp + 0xdc]
004de9f7 fxch st(3)
004de9f9 fsubrp st(4)
004de9fb fxch st(3)
004de9fd fadd dword ptr [esp + 0xb0]
004dea04 fst dword ptr [esp + 0xe0]
004dea0b fstp dword ptr [esp + 0xe8]
004dea12 fxch st(1)
004dea14 fstp dword ptr [esp + 0xe4]
004dea1b fxch st(1)
004dea1d fst dword ptr [esp + 0xec]
004dea24 fstp dword ptr [esp + 0xa8]
004dea2b fstp dword ptr [esp + 0xa4]
004dea32 fxch st(1)
004dea34 fstp dword ptr [esp + 0x108]
004dea3b fstp dword ptr [esp + 0x10c]
004dea42 fld1
004dea44 fstp dword ptr [esp + 0x110]
004dea4b call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dea50 fld dword ptr [esp + 0x68]
004dea54 fstp dword ptr [esp + 0x114]
004dea5b lea ecx, [esp + 0x114]
004dea62 fld dword ptr [esp + 0x6c]
004dea66 push ecx
004dea67 fstp dword ptr [esp + 0x11c]
004dea6e lea edx, [esp + 0x13c]
004dea75 fld dword ptr [esp + 0x28]
004dea79 push edx
004dea7a fstp dword ptr [esp + 0x124]
004dea81 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dea86 push 1
004dea88 lea eax, [esp + 0xe4]
004dea8f push eax
004dea90 lea ecx, [esp + 0x160]
004dea97 push ecx
004dea98 lea edx, [esp + 0x14c]
004dea9f push edx
004deaa0 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004deaa5 fld dword ptr [esp + 0x88]
004deaac fstp dword ptr [esp + 0x144]
004deab3 mov esi, eax
004deab5 fld dword ptr [esp + 0x70]
004deab9 lea eax, [esp + 0x144]
004deac0 fstp dword ptr [esp + 0x148]
004deac7 push eax
004deac8 fld1
004deaca lea ecx, [esp + 0x19c]
004dead1 push ecx
004dead2 fstp dword ptr [esp + 0x154]
004dead9 mov dword ptr [esp + 0xd4], esi
004deae0 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004deae5 fld dword ptr [esp + 0x98]
004deaec fstp dword ptr [esp + 0x110]
004deaf3 lea edx, [esp + 0x110]
004deafa fld dword ptr [esp + 0x8c]
004deb01 push edx
004deb02 fstp dword ptr [esp + 0x118]
004deb09 lea eax, [esp + 0x18c]
004deb10 fld dword ptr [esp + 0x48]
004deb14 push eax
004deb15 fstp dword ptr [esp + 0x120]
004deb1c call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004deb21 push 1
004deb23 lea ecx, [esp + 0x10c]
004deb2a push ecx
004deb2b lea edx, [esp + 0x1b0]
004deb32 push edx
004deb33 lea eax, [esp + 0x19c]
004deb3a push eax
004deb3b call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004deb40 fld dword ptr [esp + 0xa8]
004deb47 fstp dword ptr [esp + 0x158]
004deb4e add esp, 0x40
004deb51 fld dword ptr [esp + 0x6c]
004deb55 lea ecx, [esp + 0x118]
004deb5c fstp dword ptr [esp + 0x11c]
004deb63 push ecx
004deb64 fld1
004deb66 lea edx, [esp + 0x140]
004deb6d mov edi, eax
004deb6f fstp dword ptr [esp + 0x124]
004deb76 push edx
004deb77 mov dword ptr [esp + 0xac], edi
004deb7e call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004deb83 fld dword ptr [esp + 0x78]
004deb87 fstp dword ptr [esp + 0xfc]
004deb8e lea eax, [esp + 0xfc]
004deb95 fld dword ptr [esp + 0x7c]
004deb99 push eax
004deb9a fstp dword ptr [esp + 0x104]
004deba1 lea ecx, [esp + 0x160]
004deba8 fld dword ptr [esp + 0x28]
004debac push ecx
004debad fstp dword ptr [esp + 0x10c]
004debb4 call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004debb9 push 1
004debbb lea edx, [esp + 0xf4]
004debc2 push edx
004debc3 lea eax, [esp + 0x154]
004debca push eax
004debcb lea ecx, [esp + 0x170]
004debd2 push ecx
004debd3 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004debd8 fld dword ptr [esp + 0x6c]
004debdc fstp dword ptr [esp + 0x98]
004debe3 lea edx, [esp + 0x98]
004debea fld dword ptr [esp + 0x8c]
004debf1 mov dword ptr [esp + 0x30], eax
004debf5 fstp dword ptr [esp + 0x9c]
004debfc push edx
004debfd fld1
004debff lea eax, [esp + 0x190]
004dec06 push eax
004dec07 fstp dword ptr [esp + 0xa8]
004dec0e call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dec13 fld dword ptr [esp + 0x88]
004dec1a fstp dword ptr [esp + 0xac]
004dec21 lea ecx, [esp + 0xac]
004dec28 fld dword ptr [esp + 0x9c]
004dec2f push ecx
004dec30 fstp dword ptr [esp + 0xb4]
004dec37 lea edx, [esp + 0x1b0]
004dec3e fld dword ptr [esp + 0x48]
004dec42 push edx
004dec43 fstp dword ptr [esp + 0xbc]
004dec4a call 0x5ec1a0 ; ??$uvwToObject@$0A@@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dec4f push 1
004dec51 lea eax, [esp + 0xd0]
004dec58 push eax
004dec59 lea ecx, [esp + 0x1a4]
004dec60 push ecx
004dec61 lea edx, [esp + 0x1c0]
004dec68 push edx
004dec69 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004dec6e mov ecx, dword ptr [0x972774]
004dec74 add esp, 0x40
004dec77 mov dword ptr [esp + 0x34], eax
004dec7b mov dword ptr [esp + 0x20], esi
004dec7f test ecx, ecx
004dec81 jne 0x4dec87
004dec83 xor edx, edx
004dec85 jmp 0x4dec92
004dec87 mov edx, dword ptr [0x97277c]
004dec8d sub edx, ecx
004dec8f sar edx, 2
004dec92 mov eax, dword ptr [0x972778]
004dec97 mov ebx, eax
004dec99 sub ebx, ecx
004dec9b sar ebx, 2
004dec9e cmp ebx, edx
004deca0 mov ebx, dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004deca6 jae 0x4decb4
004deca8 mov dword ptr [eax], esi
004decaa add eax, 4
004decad mov dword ptr [0x972778], eax
004decb2 jmp 0x4decdf
004decb4 mov esi, eax
004decb6 cmp ecx, eax
004decb8 jbe 0x4decbc
004decba call ebx
004decbc mov eax, dword ptr [0x972768]
004decc1 lea ecx, [esp + 0x20]
004decc5 push ecx
004decc6 push esi
004decc7 push eax
004decc8 lea edx, [esp + 0xd0]
004deccf push edx
004decd0 mov ecx, 0x972768
004decd5 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004decda mov eax, dword ptr [0x972778]
004decdf mov edx, dword ptr [0x972774]
004dece5 mov dword ptr [esp + 0x20], edi
004dece9 test edx, edx
004deceb jne 0x4decf1
004deced xor ecx, ecx
004decef jmp 0x4decfc
004decf1 mov ecx, dword ptr [0x97277c]
004decf7 sub ecx, edx
004decf9 sar ecx, 2
004decfc mov esi, eax
004decfe sub esi, edx
004ded00 sar esi, 2
004ded03 cmp esi, ecx
004ded05 jae 0x4ded13
004ded07 mov dword ptr [eax], edi
004ded09 add eax, 4
004ded0c mov dword ptr [0x972778], eax
004ded11 jmp 0x4ded3e
004ded13 mov esi, eax
004ded15 cmp edx, eax
004ded17 jbe 0x4ded1b
004ded19 call ebx
004ded1b mov eax, dword ptr [0x972768]
004ded20 lea ecx, [esp + 0x20]
004ded24 push ecx
004ded25 push esi
004ded26 push eax
004ded27 lea edx, [esp + 0xc4]
004ded2e push edx
004ded2f mov ecx, 0x972768
004ded34 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004ded39 mov eax, dword ptr [0x972778]
004ded3e mov edx, dword ptr [0x972774]
004ded44 mov esi, dword ptr [esp + 0x10]
004ded48 mov dword ptr [esp + 0x20], esi
004ded4c test edx, edx
004ded4e jne 0x4ded54
004ded50 xor ecx, ecx
004ded52 jmp 0x4ded5f
004ded54 mov ecx, dword ptr [0x97277c]
004ded5a sub ecx, edx
004ded5c sar ecx, 2
004ded5f mov edi, eax
004ded61 sub edi, edx
004ded63 sar edi, 2
004ded66 cmp edi, ecx
004ded68 jae 0x4ded76
004ded6a mov dword ptr [eax], esi
004ded6c add eax, 4
004ded6f mov dword ptr [0x972778], eax
004ded74 jmp 0x4ded9e
004ded76 mov esi, eax
004ded78 cmp edx, eax
004ded7a jbe 0x4ded7e
004ded7c call ebx
004ded7e mov eax, dword ptr [0x972768]
004ded83 lea ecx, [esp + 0x20]
004ded87 push ecx
004ded88 push esi
004ded89 push eax
004ded8a lea edx, [esp + 0x4c]
004ded8e push edx
004ded8f mov ecx, 0x972768
004ded94 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004ded99 mov eax, dword ptr [0x972778]
004ded9e mov edx, dword ptr [0x972774]
004deda4 mov esi, dword ptr [esp + 0x34]
004deda8 mov dword ptr [esp + 0x20], esi
004dedac test edx, edx
004dedae jne 0x4dedb4
004dedb0 xor ecx, ecx
004dedb2 jmp 0x4dedbf
004dedb4 mov ecx, dword ptr [0x97277c]
004dedba sub ecx, edx
004dedbc sar ecx, 2
004dedbf mov edi, eax
004dedc1 sub edi, edx
004dedc3 sar edi, 2
004dedc6 cmp edi, ecx
004dedc8 jae 0x4dedd6
004dedca mov dword ptr [eax], esi
004dedcc add eax, 4
004dedcf mov dword ptr [0x972778], eax
004dedd4 jmp 0x4dedfc
004dedd6 mov esi, eax
004dedd8 cmp edx, eax
004dedda jbe 0x4dedde
004deddc call ebx
004dedde mov eax, dword ptr [0x972768]
004dede3 lea ecx, [esp + 0x20]
004dede7 push ecx
004dede8 push esi
004dede9 push eax
004dedea lea edx, [esp + 0x9c]
004dedf1 push edx
004dedf2 mov ecx, 0x972768
004dedf7 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004dedfc lea eax, [esp + 0x34]
004dee00 push eax
004dee01 lea ecx, [esp + 0x14]
004dee05 push ecx
004dee06 mov ecx, dword ptr [ebp + 0x18]
004dee09 mov ecx, dword ptr [ecx]
004dee0b lea edx, [esp + 0xac]
004dee12 push edx
004dee13 lea eax, [esp + 0xb8]
004dee1a push eax
004dee1b add ecx, 0xc
004dee1e call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004dee23 fld dword ptr [esp + 0x74]
004dee27 inc dword ptr [esp + 0x24]
004dee2b fld st(0)
004dee2d fst dword ptr [esp + 0x64]
004dee31 fld dword ptr [esp + 0x6c]
004dee35 fst dword ptr [esp + 0x50]
004dee39 fld dword ptr [esp + 0x18]
004dee3d fcom st(3)
004dee3f fnstsw ax
004dee41 fstp st(3)
004dee43 test ah, 0x41
004dee46 je 0x4de977
004dee4c fstp st(0)
004dee4e fstp st(0)
004dee50 fld dword ptr [0x826e58]
004dee56 fld dword ptr [esp + 0x70]
004dee5a fxch st(1)
004dee5c inc dword ptr [esp + 0x30]
004dee60 fld st(1)
004dee62 fst dword ptr [esp + 0x60]
004dee66 fld dword ptr [esp + 0x68]
004dee6a fst dword ptr [esp + 0x4c]
004dee6e fld dword ptr [esp + 0x14]
004dee72 fcom st(4)
004dee74 fnstsw ax
004dee76 fstp st(4)
004dee78 test ah, 0x41
004dee7b je 0x4de903
004dee81 fstp st(4)
004dee83 fstp st(1)
004dee85 fstp st(1)
004dee87 fstp st(0)
004dee89 jmp 0x4dee97
004dee8b fstp st(1)
004dee8d fstp st(0)
004dee8f fstp st(3)
004dee91 fstp st(3)
004dee93 jmp 0x4dee5c
004dee95 fstp st(1)
004dee97 mov edx, dword ptr [0x972778]
004dee9d fstp st(0)
004dee9f sub edx, dword ptr [0x972774]
004deea5 sar edx, 2
004deea8 test edx, edx
004deeaa ja 0x4deeb2
004deeac call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004deeb2
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_004de360.cpp(24) : error C3861: 'fabsf': identifier not found
AutoRecover_004de360.cpp(24) : error C3861: 'fabsf': identifier not found
AutoRecover_004de360.cpp(24) : error C3861: 'fabsf': identifier not found
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: draft only. Not compiled or diffed. Types and the control flow of the face-quad builder are guessed from the disassembly.
#include <stdlib.h>

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Rect2D { float x0, y0, x1, y1; };
struct IntArray { unsigned* data; int num; int cap; };   // G3D::Array<unsigned>
struct MeshData { int pad[3]; IntArray indices; };       // INFERRED: array lives at +0xc

extern "C" Vector3* __cdecl fn_005ec1a0(Vector3* out, const Vector3* in);
extern "C" unsigned __cdecl fn_00548000(const Vector3* pos, const Vector3* normal, const Vector2* uv, bool flag);
extern "C" Vector2* __fastcall fn_005185d0(Rect2D* self, int unusedEdx, Vector2* ret);
extern "C" void __fastcall fn_004dc6a0(IntArray* self, int unusedEdx, const unsigned* a, const unsigned* b, const unsigned* c, const unsigned* d);

static float s_jitter[4];
static bool s_jitterInit;

extern "C" void __cdecl fn_004de360(const Vector3* size, float depth, int face, float step,
                                    MeshData** mesh, unsigned* outVerts)
{
    Vector3 obj;
    fn_005ec1a0(&obj, size);
    float ax = fabsf(obj.x), ay = fabsf(obj.y), az = fabsf(obj.z);
    float rx = depth - ax, ry = depth - ay, rz = depth - az;
    (void)rx; (void)ry; (void)rz; (void)step;

    face &= 7;
    Vector3 uvw = { 0, 0, 0 };
    Vector3 nrm = { 0, 0, 1 };
    Vector2 uv = { 0, 0 };
    Rect2D rect = { 0, 0, 1, 1 };
    Vector2 origin;
    fn_005185d0(&rect, 0, &origin);

    if (!s_jitterInit) {
        s_jitterInit = true;
        s_jitter[0] = (float)rand() * (1.0f / 32768.0f);
        s_jitter[1] = (float)rand() * (1.0f / 32768.0f);
    }

    Vector3 p0, p1, p2, p3;
    fn_005ec1a0(&p0, &uvw);
    unsigned v0 = fn_00548000(&p0, &nrm, &uv, true);
    fn_005ec1a0(&p1, &uvw);
    unsigned v1 = fn_00548000(&p1, &nrm, &uv, true);
    fn_005ec1a0(&p2, &uvw);
    unsigned v2 = fn_00548000(&p2, &nrm, &uv, true);
    fn_005ec1a0(&p3, &uvw);
    unsigned v3 = fn_00548000(&p3, &nrm, &uv, true);

    fn_004dc6a0(&(*mesh)->indices, 0, &v0, &v1, &v2, &v3);
    outVerts[0] = v0;
    outVerts[1] = v1;
    outVerts[2] = v2;
    outVerts[3] = v3;
}

```
Fix and answer with the full corrected file in one cpp fenced block.