You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004def80 at 0x004def80   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004def80 push ebp
004def81 mov ebp, esp
004def83 and esp, 0xfffffff8
004def86 push -1
004def88 push 0x7ca2fe
004def8d mov eax, dword ptr fs:[0]
004def93 push eax
004def94 mov dword ptr fs:[0], esp
004def9b sub esp, 0x188
004defa1 mov eax, dword ptr [ebp + 8]
004defa4 push ebx
004defa5 push esi
004defa6 mov esi, dword ptr [ebp + 0x10]
004defa9 push edi
004defaa push eax
004defab lea ecx, [esp + 0x94]
004defb2 shr esi, 3
004defb5 push ecx
004defb6 and esi, 7
004defb9 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004defbe fld dword ptr [esp + 0xa0]
004defc5 fabs
004defc7 mov ebx, 4
004defcc fld dword ptr [esp + 0x9c]
004defd3 add esp, 8
004defd6 fabs
004defd8 fld dword ptr [esp + 0x90]
004defdf fabs
004defe1 fld dword ptr [ebp + 0xc]
004defe4 fsub st(1), st(0)
004defe6 fsubp st(2)
004defe8 fstp dword ptr [esp + 0x14]
004defec fstp dword ptr [esp + 0x18]
004deff0 fstp dword ptr [esp + 0x1c]
004deff4 fldz
004deff6 fst dword ptr [esp + 0x28]
004deffa fst dword ptr [esp + 0x2c]
004deffe fld st(0)
004df000 fxch st(1)
004df002 fst dword ptr [esp + 0x3c]
004df006 cmp esi, ebx
004df008 ja 0x4df0ba
004df00e jmp dword ptr [esi*4 + 0x4dfb90]
004df015 fstp st(0)
004df017 lea edx, [esp + 0x4c]
004df01b fstp st(0)
004df01d push edx
004df01e fld dword ptr [0x9413c4]
004df024 lea ecx, [esp + 0x18]
004df028 fstp dword ptr [esp + 0x3c]
004df02c fld dword ptr [0x9413c8]
004df032 fstp dword ptr [esp + 0x40]
004df036 call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004df03b fld dword ptr [eax]
004df03d fld dword ptr [0x81c434]
004df043 fmul st(1), st(0)
004df045 fmul dword ptr [eax + 4]
004df048 fxch st(1)
004df04a fstp dword ptr [esp + 0x28]
004df04e fstp dword ptr [esp + 0x2c]
004df052 fld dword ptr [esp + 0x38]
004df056 fldz
004df058 jmp 0x4df0ba
004df05a fld dword ptr [0x81c434]
004df060 fstp dword ptr [esp + 0x28]
004df064 fld dword ptr [0x826e6c]
004df06a fstp dword ptr [esp + 0x2c]
004df06e jmp 0x4df0ba
004df070 fld dword ptr [0x81c434]
004df076 fstp dword ptr [esp + 0x28]
004df07a fld dword ptr [0x826e6c]
004df080 fstp dword ptr [esp + 0x2c]
004df084 fld dword ptr [0x826e68]
004df08a jmp 0x4df0b6
004df08c fld dword ptr [0x81c434]
004df092 fst dword ptr [esp + 0x28]
004df096 fstp dword ptr [esp + 0x2c]
004df09a fld dword ptr [0x826e64]
004df0a0 jmp 0x4df0b6
004df0a2 fld dword ptr [0x81c434]
004df0a8 fst dword ptr [esp + 0x28]
004df0ac fstp dword ptr [esp + 0x2c]
004df0b0 fld dword ptr [0x826e60]
004df0b6 fstp dword ptr [esp + 0x3c]
004df0ba fld dword ptr [ebp + 0x14]
004df0bd mov eax, dword ptr [0x9727bc]
004df0c2 fmul dword ptr [0x826e44]
004df0c8 faddp st(2)
004df0ca fxch st(1)
004df0cc fstp dword ptr [esp + 0x38]
004df0d0 test al, 1
004df0d2 jne 0x4df0e8
004df0d4 or eax, 1
004df0d7 fst dword ptr [0x9727b4]
004df0dd fst dword ptr [0x9727b8]
004df0e3 mov dword ptr [0x9727bc], eax
004df0e8 test al, 2
004df0ea jne 0x4df102
004df0ec or eax, 2
004df0ef fst dword ptr [0x9727ac]
004df0f5 fstp dword ptr [0x9727b0]
004df0fb mov dword ptr [0x9727bc], eax
004df100 jmp 0x4df104
004df102 fstp st(0)
004df104 cmp byte ptr [0x97275c], 0
004df10b fld dword ptr [0x819bac]
004df111 jne 0x4df403
004df117 mov edi, dword ptr [0x8027b0] ; MSVCR90!rand
004df11d fstp st(0)
004df11f call edi
004df121 mov dword ptr [esp + 0x10], eax
004df125 fild dword ptr [esp + 0x10]
004df129 fmul dword ptr [0x826e5c]
004df12f fsub dword ptr [0x826e3c]
004df135 fstp dword ptr [esp + 0x58]
004df139 call edi
004df13b mov dword ptr [esp + 0x10], eax
004df13f fild dword ptr [esp + 0x10]
004df143 fmul dword ptr [0x826e5c]
004df149 fsub dword ptr [0x826e3c]
004df14f fstp dword ptr [esp + 0x5c]
004df153 call edi
004df155 mov dword ptr [esp + 0x10], eax
004df159 fild dword ptr [esp + 0x10]
004df15d fmul dword ptr [0x826e40]
004df163 fcomp dword ptr [0x819bac]
004df169 fnstsw ax
004df16b fld dword ptr [esp + 0x58]
004df16f test ah, 0x41
004df172 je 0x4df176
004df174 fchs
004df176 fstp dword ptr [esp + 0x4c]
004df17a call edi
004df17c mov dword ptr [esp + 0x10], eax
004df180 fild dword ptr [esp + 0x10]
004df184 fmul dword ptr [0x826e40]
004df18a fld dword ptr [0x819bac]
004df190 fcom st(1)
004df192 fnstsw ax
004df194 fstp st(1)
004df196 fld dword ptr [esp + 0x5c]
004df19a fld st(0)
004df19c test ah, 5
004df19f jnp 0x4df1a3
004df1a1 fchs
004df1a3 fld dword ptr [esp + 0x58]
004df1a7 fst dword ptr [0x9727b4]
004df1ad fxch st(2)
004df1af fst dword ptr [0x9727b8]
004df1b5 fld dword ptr [esp + 0x4c]
004df1b9 fst dword ptr [0x9727ac]
004df1bf fxch st(2)
004df1c1 fst dword ptr [0x9727b0]
004df1c7 fxch st(1)
004df1c9 fxch st(2)
004df1cb fxch st(1)
004df1cd xor edi, edi
004df1cf cmp esi, edi
004df1d1 jne 0x4df428
004df1d7 fstp st(4)
004df1d9 lea eax, [esp + 0x90]
004df1e0 fxch st(2)
004df1e2 push eax
004df1e3 fst dword ptr [esp + 0x94]
004df1ea lea ecx, [esp + 0x88]
004df1f1 fxch st(1)
004df1f3 push ecx
004df1f4 fst dword ptr [esp + 0x9c]
004df1fb fld1
004df1fd fst dword ptr [esp + 0xa0]
004df204 fst dword ptr [esp + 0x5c]
004df208 fst dword ptr [esp + 0xc8]
004df20f fstp dword ptr [esp + 0xd4]
004df216 fxch st(1)
004df218 fstp dword ptr [esp + 0x54]
004df21c fxch st(2)
004df21e fst dword ptr [esp + 0x58]
004df222 fstp dword ptr [esp + 0xd0]
004df229 fst dword ptr [esp + 0xc0]
004df230 fstp dword ptr [esp + 0xcc]
004df237 fstp dword ptr [esp + 0xc4]
004df23e call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df243 fld dword ptr [esp + 0x1c]
004df247 lea edx, [esp + 0x48]
004df24b fchs
004df24d push edx
004df24e fstp dword ptr [esp + 0x4c]
004df252 lea eax, [esp + 0x84]
004df259 fld dword ptr [esp + 0x24]
004df25d push eax
004df25e fchs
004df260 fstp dword ptr [esp + 0x54]
004df264 fld dword ptr [esp + 0x2c]
004df268 fstp dword ptr [esp + 0x58]
004df26c call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df271 push 1
004df273 lea ecx, [esp + 0x4c]
004df277 push ecx
004df278 lea edx, [esp + 0x9c]
004df27f push edx
004df280 lea eax, [esp + 0x94]
004df287 push eax
004df288 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df28d lea ecx, [esp + 0xd8]
004df294 push ecx
004df295 lea edx, [esp + 0xa8]
004df29c mov esi, eax
004df29e push edx
004df29f mov dword ptr [esp + 0x4c], esi
004df2a3 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df2a8 fld dword ptr [esp + 0x3c]
004df2ac fstp dword ptr [esp + 0x68]
004df2b0 lea eax, [esp + 0x68]
004df2b4 fld dword ptr [esp + 0x40]
004df2b8 push eax
004df2b9 fchs
004df2bb lea ecx, [esp + 0xa4]
004df2c2 fstp dword ptr [esp + 0x70]
004df2c6 push ecx
004df2c7 fld dword ptr [esp + 0x4c]
004df2cb fstp dword ptr [esp + 0x78]
004df2cf call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df2d4 push 1
004df2d6 lea edx, [esp + 0x6c]
004df2da push edx
004df2db lea eax, [esp + 0xbc]
004df2e2 push eax
004df2e3 lea ecx, [esp + 0xb4]
004df2ea push ecx
004df2eb call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df2f0 add esp, 0x40
004df2f3 mov edi, eax
004df2f5 lea edx, [esp + 0xc4]
004df2fc push edx
004df2fd lea eax, [esp + 0x88]
004df304 push eax
004df305 mov dword ptr [esp + 0x3c], edi
004df309 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df30e fld dword ptr [esp + 0x1c]
004df312 fstp dword ptr [esp + 0x48]
004df316 fld dword ptr [esp + 0x20]
004df31a lea ecx, [esp + 0x48]
004df31e fstp dword ptr [esp + 0x4c]
004df322 push ecx
004df323 fld dword ptr [esp + 0x28]
004df327 lea edx, [esp + 0x84]
004df32e push edx
004df32f fstp dword ptr [esp + 0x58]
004df333 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df338 push 1
004df33a lea eax, [esp + 0x4c]
004df33e push eax
004df33f lea ecx, [esp + 0x9c]
004df346 push ecx
004df347 lea edx, [esp + 0x94]
004df34e push edx
004df34f call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df354 mov ebx, eax
004df356 lea eax, [esp + 0x6c]
004df35a push eax
004df35b lea ecx, [esp + 0xa8]
004df362 push ecx
004df363 mov dword ptr [esp + 0x38], ebx
004df367 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df36c fld dword ptr [esp + 0x3c]
004df370 fchs
004df372 lea edx, [esp + 0x68]
004df376 fstp dword ptr [esp + 0x68]
004df37a push edx
004df37b fld dword ptr [esp + 0x44]
004df37f lea eax, [esp + 0xa4]
004df386 fstp dword ptr [esp + 0x70]
004df38a push eax
004df38b fld dword ptr [esp + 0x4c]
004df38f fstp dword ptr [esp + 0x78]
004df393 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df398 push 1
004df39a lea ecx, [esp + 0x6c]
004df39e push ecx
004df39f lea edx, [esp + 0xbc]
004df3a6 push edx
004df3a7 lea eax, [esp + 0xb4]
004df3ae push eax
004df3af call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df3b4 add esp, 0x40
004df3b7 lea ecx, [esp + 0x30]
004df3bb push ecx
004df3bc lea edx, [esp + 0x14]
004df3c0 push edx
004df3c1 mov edx, dword ptr [ebp + 0x18]
004df3c4 mov dword ptr [esp + 0x38], eax
004df3c8 lea eax, [esp + 0x3c]
004df3cc push eax
004df3cd lea ecx, [esp + 0x30]
004df3d1 push ecx
004df3d2 mov ecx, dword ptr [edx]
004df3d4 add ecx, 0xc
004df3d7 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004df3dc mov eax, dword ptr [ebp + 0x1c]
004df3df mov ecx, dword ptr [esp + 0x30]
004df3e3 mov dword ptr [eax], esi
004df3e5 mov dword ptr [eax + 4], edi
004df3e8 mov dword ptr [eax + 8], ebx
004df3eb mov dword ptr [eax + 0xc], ecx
004df3ee mov ecx, dword ptr [esp + 0x194]
004df3f5 mov dword ptr fs:[0], ecx
004df3fc pop edi
004df3fd pop esi
004df3fe pop ebx
004df3ff mov esp, ebp
004df401 pop ebp
004df402 ret
004df403 fld dword ptr [0x9727b4]
004df409 fst dword ptr [esp + 0x58]
004df40d fld dword ptr [0x9727b8]
004df413 fst dword ptr [esp + 0x5c]
004df417 fld dword ptr [0x9727ac]
004df41d fld dword ptr [0x9727b0]
004df423 jmp 0x4df1cd
004df428 fld dword ptr [esp + 0x14]
004df42c lea edx, [esp + 0x4c]
004df430 fchs
004df432 push edx
004df433 fstp dword ptr [esp + 0x64]
004df437 lea ecx, [esp + 0x18]
004df43b fxch st(1)
004df43d fsubrp st(3)
004df43f fsubrp st(1)
004df441 fxch st(1)
004df443 fmul st(2)
004df445 fstp dword ptr [esp + 0x14]
004df449 fmulp st(1)
004df44b fstp dword ptr [esp + 0x38]
004df44f call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004df454 fld dword ptr [esp + 0x10]
004df458 mov dword ptr [esp + 0x30], edi
004df45c fdiv dword ptr [eax]
004df45e fstp dword ptr [esp + 0xb0]
004df465 fld dword ptr [esp + 0x34]
004df469 fdiv dword ptr [eax + 4]
004df46c fstp dword ptr [esp + 0xb4]
004df473 fld dword ptr [esp + 0x58]
004df477 fstp dword ptr [esp + 0x4c]
004df47b test byte ptr [0x9727bc], bl
004df481 jne 0x4df4b2
004df483 or dword ptr [0x9727bc], ebx
004df489 mov ecx, 0x972794
004df48e mov dword ptr [esp + 0x19c], edi
004df495 call 0x4293d0 ; ??0?$vector@PBVtrackable@signals@boost@@V?$allocator@PBVtrackable@signals@boost@@@std@@@st
004df49a push 0x7fc4d0
004df49f call 0x6a17af ; _atexit
004df4a4 add esp, 4
004df4a7 mov dword ptr [esp + 0x19c], 0xffffffff
004df4b2 mov ecx, dword ptr [0x9727a4]
004df4b8 mov eax, dword ptr [0x9727a0]
004df4bd mov ebx, ecx
004df4bf cmp eax, ecx
004df4c1 jbe 0x4df4d4
004df4c3 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004df4c9 mov ecx, dword ptr [0x9727a4]
004df4cf mov eax, dword ptr [0x9727a0]
004df4d4 mov esi, dword ptr [0x972794]
004df4da mov edi, eax
004df4dc cmp eax, ecx
004df4de jbe 0x4df4e6
004df4e0 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004df4e6 mov eax, dword ptr [0x972794]
004df4eb push ebx
004df4ec push esi
004df4ed push edi
004df4ee push eax
004df4ef lea ecx, [esp + 0xac]
004df4f6 push ecx
004df4f7 mov ecx, 0x972794
004df4fc call 0x445dc0 ; ?erase@?$vector@PAVLDrawItem@LDraw2Lua@RBX@@V?$allocator@PAVLDrawItem@LDraw2Lua@RBX@@@std@
004df501 fld dword ptr [esp + 0x14]
004df505 fld dword ptr [esp + 0x60]
004df509 fcom st(1)
004df50b fnstsw ax
004df50d test ah, 5
004df510 jp 0x4dfab8
004df516 fld dword ptr [0x826e58]
004df51c fld dword ptr [esp + 0x18]
004df520 fld dword ptr [esp + 0x4c]
004df524 jmp 0x4df52e
004df526 fxch st(3)
004df528 fxch st(4)
004df52a fxch st(1)
004df52c fxch st(3)
004df52e fld dword ptr [esp + 0x28]
004df532 fadd st(4)
004df534 fst dword ptr [esp + 0x10]
004df538 fcomp st(5)
004df53a fnstsw ax
004df53c fstp st(4)
004df53e test ah, 0x41
004df541 lea eax, [esp + 0x14]
004df545 je 0x4df54b
004df547 lea eax, [esp + 0x10]
004df54b fld dword ptr [eax]
004df54d mov dword ptr [esp + 0x24], 0
004df555 fst dword ptr [esp + 0x70]
004df559 fld dword ptr [esp + 0xb0]
004df560 fadd st(5)
004df562 fstp dword ptr [esp + 0x68]
004df566 fld st(1)
004df568 fchs
004df56a fst dword ptr [esp + 0x64]
004df56e fld dword ptr [esp + 0x5c]
004df572 fst dword ptr [esp + 0x50]
004df576 fxch st(1)
004df578 fcom st(3)
004df57a fnstsw ax
004df57c test ah, 5
004df57f jp 0x4dfaae
004df585 fxch st(2)
004df587 fsubrp st(5)
004df589 fxch st(4)
004df58b fmul dword ptr [0x826e54]
004df591 fstp dword ptr [esp + 0xa8]
004df598 jmp 0x4df5b0
004df59a fld dword ptr [0x826e58]
004df5a0 fld dword ptr [esp + 0x4c]
004df5a4 fxch st(4)
004df5a6 fxch st(2)
004df5a8 fxch st(3)
004df5aa fxch st(1)
004df5ac fxch st(2)
004df5ae fxch st(1)
004df5b0 fld dword ptr [esp + 0x2c]
004df5b4 fadd st(1)
004df5b6 fst dword ptr [esp + 0x10]
004df5ba fcomp st(2)
004df5bc fnstsw ax
004df5be fstp st(1)
004df5c0 test ah, 0x41
004df5c3 lea eax, [esp + 0x18]
004df5c7 je 0x4df5cd
004df5c9 lea eax, [esp + 0x10]
004df5cd fld dword ptr [eax]
004df5cf lea edx, [esp + 0x100]
004df5d6 fst dword ptr [esp + 0x74]
004df5da push edx
004df5db fld dword ptr [esp + 0xb8]
004df5e2 lea eax, [esp + 0x14c]
004df5e9 fadd st(4)
004df5eb push eax
004df5ec fstp dword ptr [esp + 0x74]
004df5f0 fld dword ptr [esp + 0x40]
004df5f4 fld st(0)
004df5f6 fadd st(4)
004df5f8 fst dword ptr [esp + 0xd8]
004df5ff fxch st(2)
004df601 fsubrp st(3)
004df603 fxch st(2)
004df605 fmul dword ptr [0x826e50]
004df60b fld dword ptr [esp + 0x44]
004df60f fadd st(1), st(0)
004df611 fxch st(1)
004df613 fst dword ptr [esp + 0xdc]
004df61a fxch st(3)
004df61c fsubrp st(4)
004df61e fxch st(3)
004df620 fadd dword ptr [esp + 0xb0]
004df627 fst dword ptr [esp + 0xe0]
004df62e fstp dword ptr [esp + 0xe8]
004df635 fxch st(1)
004df637 fstp dword ptr [esp + 0xe4]
004df63e fxch st(1)
004df640 fst dword ptr [esp + 0xec]
004df647 fstp dword ptr [esp + 0xa8]
004df64e fstp dword ptr [esp + 0xa4]
004df655 fxch st(1)
004df657 fstp dword ptr [esp + 0x108]
004df65e fstp dword ptr [esp + 0x10c]
004df665 fld1
004df667 fstp dword ptr [esp + 0x110]
004df66e call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df673 fld dword ptr [esp + 0x68]
004df677 fstp dword ptr [esp + 0x114]
004df67e lea ecx, [esp + 0x114]
004df685 fld dword ptr [esp + 0x6c]
004df689 push ecx
004df68a fstp dword ptr [esp + 0x11c]
004df691 lea edx, [esp + 0x13c]
004df698 fld dword ptr [esp + 0x28]
004df69c push edx
004df69d fstp dword ptr [esp + 0x124]
004df6a4 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df6a9 push 1
004df6ab lea eax, [esp + 0xe4]
004df6b2 push eax
004df6b3 lea ecx, [esp + 0x160]
004df6ba push ecx
004df6bb lea edx, [esp + 0x14c]
004df6c2 push edx
004df6c3 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df6c8 fld dword ptr [esp + 0x88]
004df6cf fstp dword ptr [esp + 0x144]
004df6d6 mov esi, eax
004df6d8 fld dword ptr [esp + 0x70]
004df6dc lea eax, [esp + 0x144]
004df6e3 fstp dword ptr [esp + 0x148]
004df6ea push eax
004df6eb fld1
004df6ed lea ecx, [esp + 0x19c]
004df6f4 push ecx
004df6f5 fstp dword ptr [esp + 0x154]
004df6fc mov dword ptr [esp + 0xd4], esi
004df703 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df708 fld dword ptr [esp + 0x98]
004df70f fstp dword ptr [esp + 0x110]
004df716 lea edx, [esp + 0x110]
004df71d fld dword ptr [esp + 0x8c]
004df724 push edx
004df725 fstp dword ptr [esp + 0x118]
004df72c lea eax, [esp + 0x18c]
004df733 fld dword ptr [esp + 0x48]
004df737 push eax
004df738 fstp dword ptr [esp + 0x120]
004df73f call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df744 push 1
004df746 lea ecx, [esp + 0x10c]
004df74d push ecx
004df74e lea edx, [esp + 0x1b0]
004df755 push edx
004df756 lea eax, [esp + 0x19c]
004df75d push eax
004df75e call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df763 fld dword ptr [esp + 0xa8]
004df76a fstp dword ptr [esp + 0x158]
004df771 add esp, 0x40
004df774 fld dword ptr [esp + 0x6c]
004df778 lea ecx, [esp + 0x118]
004df77f fstp dword ptr [esp + 0x11c]
004df786 push ecx
004df787 fld1
004df789 lea edx, [esp + 0x140]
004df790 mov edi, eax
004df792 fstp dword ptr [esp + 0x124]
004df799 push edx
004df79a mov dword ptr [esp + 0xac], edi
004df7a1 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df7a6 fld dword ptr [esp + 0x78]
004df7aa fstp dword ptr [esp + 0xfc]
004df7b1 lea eax, [esp + 0xfc]
004df7b8 fld dword ptr [esp + 0x7c]
004df7bc push eax
004df7bd fstp dword ptr [esp + 0x104]
004df7c4 lea ecx, [esp + 0x160]
004df7cb fld dword ptr [esp + 0x28]
004df7cf push ecx
004df7d0 fstp dword ptr [esp + 0x10c]
004df7d7 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df7dc push 1
004df7de lea edx, [esp + 0xf4]
004df7e5 push edx
004df7e6 lea eax, [esp + 0x154]
004df7ed push eax
004df7ee lea ecx, [esp + 0x170]
004df7f5 push ecx
004df7f6 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df7fb fld dword ptr [esp + 0x6c]
004df7ff fstp dword ptr [esp + 0x98]
004df806 lea edx, [esp + 0x98]
004df80d fld dword ptr [esp + 0x8c]
004df814 mov dword ptr [esp + 0x30], eax
004df818 fstp dword ptr [esp + 0x9c]
004df81f push edx
004df820 fld1
004df822 lea eax, [esp + 0x190]
004df829 push eax
004df82a fstp dword ptr [esp + 0xa8]
004df831 call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df836 fld dword ptr [esp + 0x88]
004df83d fstp dword ptr [esp + 0xac]
004df844 lea ecx, [esp + 0xac]
004df84b fld dword ptr [esp + 0x9c]
004df852 push ecx
004df853 fstp dword ptr [esp + 0xb4]
004df85a lea edx, [esp + 0x1b0]
004df861 fld dword ptr [esp + 0x48]
004df865 push edx
004df866 fstp dword ptr [esp + 0xbc]
004df86d call 0x5ec1c0 ; ??$uvwToObject@$00@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004df872 push 1
004df874 lea eax, [esp + 0xd0]
004df87b push eax
004df87c lea ecx, [esp + 0x1a4]
004df883 push ecx
004df884 lea edx, [esp + 0x1c0]
004df88b push edx
004df88c call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004df891 mov ecx, dword ptr [0x9727a0]
004df897 add esp, 0x40
004df89a mov dword ptr [esp + 0x34], eax
004df89e mov dword ptr [esp + 0x20], esi
004df8a2 test ecx, ecx
004df8a4 jne 0x4df8aa
004df8a6 xor edx, edx
004df8a8 jmp 0x4df8b5
004df8aa mov edx, dword ptr [0x9727a8]
004df8b0 sub edx, ecx
004df8b2 sar edx, 2
004df8b5 mov eax, dword ptr [0x9727a4]
004df8ba mov ebx, eax
004df8bc sub ebx, ecx
004df8be sar ebx, 2
004df8c1 cmp ebx, edx
004df8c3 mov ebx, dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004df8c9 jae 0x4df8d7
004df8cb mov dword ptr [eax], esi
004df8cd add eax, 4
004df8d0 mov dword ptr [0x9727a4], eax
004df8d5 jmp 0x4df902
004df8d7 mov esi, eax
004df8d9 cmp ecx, eax
004df8db jbe 0x4df8df
004df8dd call ebx
004df8df mov eax, dword ptr [0x972794]
004df8e4 lea ecx, [esp + 0x20]
004df8e8 push ecx
004df8e9 push esi
004df8ea push eax
004df8eb lea edx, [esp + 0xd0]
004df8f2 push edx
004df8f3 mov ecx, 0x972794
004df8f8 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004df8fd mov eax, dword ptr [0x9727a4]
004df902 mov edx, dword ptr [0x9727a0]
004df908 mov dword ptr [esp + 0x20], edi
004df90c test edx, edx
004df90e jne 0x4df914
004df910 xor ecx, ecx
004df912 jmp 0x4df91f
004df914 mov ecx, dword ptr [0x9727a8]
004df91a sub ecx, edx
004df91c sar ecx, 2
004df91f mov esi, eax
004df921 sub esi, edx
004df923 sar esi, 2
004df926 cmp esi, ecx
004df928 jae 0x4df936
004df92a mov dword ptr [eax], edi
004df92c add eax, 4
004df92f mov dword ptr [0x9727a4], eax
004df934 jmp 0x4df961
004df936 mov esi, eax
004df938 cmp edx, eax
004df93a jbe 0x4df93e
004df93c call ebx
004df93e mov eax, dword ptr [0x972794]
004df943 lea ecx, [esp + 0x20]
004df947 push ecx
004df948 push esi
004df949 push eax
004df94a lea edx, [esp + 0xc4]
004df951 push edx
004df952 mov ecx, 0x972794
004df957 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004df95c mov eax, dword ptr [0x9727a4]
004df961 mov edx, dword ptr [0x9727a0]
004df967 mov esi, dword ptr [esp + 0x10]
004df96b mov dword ptr [esp + 0x20], esi
004df96f test edx, edx
004df971 jne 0x4df977
004df973 xor ecx, ecx
004df975 jmp 0x4df982
004df977 mov ecx, dword ptr [0x9727a8]
004df97d sub ecx, edx
004df97f sar ecx, 2
004df982 mov edi, eax
004df984 sub edi, edx
004df986 sar edi, 2
004df989 cmp edi, ecx
004df98b jae 0x4df999
004df98d mov dword ptr [eax], esi
004df98f add eax, 4
004df992 mov dword ptr [0x9727a4], eax
004df997 jmp 0x4df9c1
004df999 mov esi, eax
004df99b cmp edx, eax
004df99d jbe 0x4df9a1
004df99f call ebx
004df9a1 mov eax, dword ptr [0x972794]
004df9a6 lea ecx, [esp + 0x20]
004df9aa push ecx
004df9ab push esi
004df9ac push eax
004df9ad lea edx, [esp + 0x4c]
004df9b1 push edx
004df9b2 mov ecx, 0x972794
004df9b7 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004df9bc mov eax, dword ptr [0x9727a4]
004df9c1 mov edx, dword ptr [0x9727a0]
004df9c7 mov esi, dword ptr [esp + 0x34]
004df9cb mov dword ptr [esp + 0x20], esi
004df9cf test edx, edx
004df9d1 jne 0x4df9d7
004df9d3 xor ecx, ecx
004df9d5 jmp 0x4df9e2
004df9d7 mov ecx, dword ptr [0x9727a8]
004df9dd sub ecx, edx
004df9df sar ecx, 2
004df9e2 mov edi, eax
004df9e4 sub edi, edx
004df9e6 sar edi, 2
004df9e9 cmp edi, ecx
004df9eb jae 0x4df9f9
004df9ed mov dword ptr [eax], esi
004df9ef add eax, 4
004df9f2 mov dword ptr [0x9727a4], eax
004df9f7 jmp 0x4dfa1f
004df9f9 mov esi, eax
004df9fb cmp edx, eax
004df9fd jbe 0x4dfa01
004df9ff call ebx
004dfa01 mov eax, dword ptr [0x972794]
004dfa06 lea ecx, [esp + 0x20]
004dfa0a push ecx
004dfa0b push esi
004dfa0c push eax
004dfa0d lea edx, [esp + 0x9c]
004dfa14 push edx
004dfa15 mov ecx, 0x972794
004dfa1a call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004dfa1f lea eax, [esp + 0x34]
004dfa23 push eax
004dfa24 lea ecx, [esp + 0x14]
004dfa28 push ecx
004dfa29 mov ecx, dword ptr [ebp + 0x18]
004dfa2c mov ecx, dword ptr [ecx]
004dfa2e lea edx, [esp + 0xac]
004dfa35 push edx
004dfa36 lea eax, [esp + 0xb8]
004dfa3d push eax
004dfa3e add ecx, 0xc
004dfa41 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004dfa46 fld dword ptr [esp + 0x74]
004dfa4a inc dword ptr [esp + 0x24]
004dfa4e fld st(0)
004dfa50 fst dword ptr [esp + 0x64]
004dfa54 fld dword ptr [esp + 0x6c]
004dfa58 fst dword ptr [esp + 0x50]
004dfa5c fld dword ptr [esp + 0x18]
004dfa60 fcom st(3)
004dfa62 fnstsw ax
004dfa64 fstp st(3)
004dfa66 test ah, 0x41
004dfa69 je 0x4df59a
004dfa6f fstp st(0)
004dfa71 fstp st(0)
004dfa73 fld dword ptr [0x826e58]
004dfa79 fld dword ptr [esp + 0x70]
004dfa7d fxch st(1)
004dfa7f inc dword ptr [esp + 0x30]
004dfa83 fld st(1)
004dfa85 fst dword ptr [esp + 0x60]
004dfa89 fld dword ptr [esp + 0x68]
004dfa8d fst dword ptr [esp + 0x4c]
004dfa91 fld dword ptr [esp + 0x14]
004dfa95 fcom st(4)
004dfa97 fnstsw ax
004dfa99 fstp st(4)
004dfa9b test ah, 0x41
004dfa9e je 0x4df526
004dfaa4 fstp st(4)
004dfaa6 fstp st(1)
004dfaa8 fstp st(1)
004dfaaa fstp st(0)
004dfaac jmp 0x4dfaba
004dfaae fstp st(1)
004dfab0 fstp st(0)
004dfab2 fstp st(3)
004dfab4 fstp st(3)
004dfab6 jmp 0x4dfa7f
004dfab8 fstp st(1)
004dfaba mov edx, dword ptr [0x9727a4]
004dfac0 fstp st(0)
004dfac2 sub edx, dword ptr [0x9727a0]
004dfac8 sar edx, 2
004dfacb test edx, edx
004dfacd ja 0x4dfad5
004dfacf call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004df
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

