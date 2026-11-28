You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0067daf0 at 0x0067daf0   (demangled: ?)
Target ABI from its own code: __thiscall, 1 stack argument dword(s) (ret 4). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0067daf0 push -1
0067daf2 push 0x7de9a0
0067daf7 mov eax, dword ptr fs:[0]
0067dafd push eax
0067dafe mov dword ptr fs:[0], esp
0067db05 sub esp, 0x60
0067db08 push ebx
0067db09 push ebp
0067db0a push esi
0067db0b push edi
0067db0c xor edi, edi
0067db0e push edi
0067db0f push 0x932d04
0067db14 mov esi, ecx
0067db16 mov eax, dword ptr [esi]
0067db18 mov edx, dword ptr [eax + 0x48]
0067db1b push 0x932cec
0067db20 push edi
0067db21 call edx
0067db23 push eax
0067db24 call 0x6a17c6 ; ___RTDynamicCast
0067db29 push 4
0067db2b mov dword ptr [esp + 0x34], eax
0067db2f call 0x6a0920 ; func_006a0920
0067db34 add esp, 0x18
0067db37 cmp eax, edi
0067db39 je 0x67db43
0067db3b lea ecx, [esp + 0x58]
0067db3f mov dword ptr [eax], ecx
0067db41 jmp 0x67db45
0067db43 xor eax, eax
0067db45 mov dword ptr [esp + 0x58], eax
0067db49 xor ebp, ebp
0067db4b mov dword ptr [esp + 0x64], ebp
0067db4f mov dword ptr [esp + 0x68], edi
0067db53 mov dword ptr [esp + 0x6c], edi
0067db57 cmp byte ptr [0x962f64], 0
0067db5e mov dword ptr [esp + 0x78], 1
0067db66 je 0x67dd87
0067db6c cmp dword ptr [esi + 0x274], edi
0067db72 je 0x67dd87
0067db78 mov edx, dword ptr [esi + 0xe8]
0067db7e sub edx, dword ptr [esi + 0xe4]
0067db84 xor eax, eax
0067db86 push eax
0067db87 push eax
0067db88 sar edx, 2
0067db8b push edx
0067db8c lea ecx, [esp + 0x64]
0067db90 mov byte ptr [esp + 0x1f], 1
0067db95 call 0x65b430 ; func_0065b430
0067db9a mov eax, dword ptr [esp + 0x68]
0067db9e mov ecx, dword ptr [esp + 0x64]
0067dba2 mov ebp, eax
0067dba4 cmp ecx, eax
0067dba6 jbe 0x67dbb6
0067dba8 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067dbae mov eax, dword ptr [esp + 0x68]
0067dbb2 mov ecx, dword ptr [esp + 0x64]
0067dbb6 mov edi, dword ptr [esp + 0x58]
0067dbba mov ebx, ecx
0067dbbc cmp ecx, eax
0067dbbe jbe 0x67dbc6
0067dbc0 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067dbc6 mov eax, dword ptr [esp + 0x58]
0067dbca push ebp
0067dbcb push edi
0067dbcc push ebx
0067dbcd push eax
0067dbce lea ecx, [esp + 0x34]
0067dbd2 push ecx
0067dbd3 lea ecx, [esp + 0x6c]
0067dbd7 call 0x65aee0 ; func_0065aee0
0067dbdc mov edi, dword ptr [esp + 0x68]
0067dbe0 mov ebp, dword ptr [esp + 0x64]
0067dbe4 mov edx, dword ptr [esi + 0xe8]
0067dbea sub edx, dword ptr [esi + 0xe4]
0067dbf0 test edx, 0xfffffffc
0067dbf6 je 0x67dc42
0067dbf8 mov eax, dword ptr [esi + 0xe8]
0067dbfe sub eax, dword ptr [esi + 0xe4]
0067dc04 push 0
0067dc06 sar eax, 2
0067dc09 lea edi, [esi + 0x2a4]
0067dc0f push eax
0067dc10 mov ecx, edi
0067dc12 call 0x516280 ; ?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIE@Z
0067dc17 mov ebx, dword ptr [edi + 0x10]
0067dc1a mov ecx, dword ptr [edi + 0x10]
0067dc1d sub ebx, dword ptr [edi + 0xc]
0067dc20 sub ecx, dword ptr [edi + 0xc]
0067dc23 jne 0x67dc2b
0067dc25 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067dc2b mov edx, dword ptr [edi + 0xc]
0067dc2e push ebx
0067dc2f push 0
0067dc31 push edx
0067dc32 call 0x6a1704 ; _memset
0067dc37 mov edi, dword ptr [esp + 0x74]
0067dc3b mov ebp, dword ptr [esp + 0x70]
0067dc3f add esp, 0xc
0067dc42 mov eax, dword ptr [esi + 0xe8]
0067dc48 sub eax, dword ptr [esi + 0xe4]
0067dc4e xor ebx, ebx
0067dc50 test eax, 0xfffffffc
0067dc55 jle 0x67de4a
0067dc5b mov ebp, dword ptr [0x804450] ; rgmain!?getSubMesh@SubEntity@Ogre@@QAEPAVSubMesh@2@XZ
0067dc61 mov ecx, dword ptr [esi + 0xe8]
0067dc67 sub ecx, dword ptr [esi + 0xe4]
0067dc6d sar ecx, 2
0067dc70 cmp ebx, ecx
0067dc72 jb 0x67dc7a
0067dc74 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067dc7a mov edx, dword ptr [esi + 0xe4]
0067dc80 push 0
0067dc82 push 0x96301c
0067dc87 lea eax, [edx + ebx*4]
0067dc8a mov eax, dword ptr [eax]
0067dc8c push 0x962ffc
0067dc91 push 0
0067dc93 push eax
0067dc94 call 0x6a17c6 ; ___RTDynamicCast
0067dc99 mov edi, eax
0067dc9b fld dword ptr [edi + 0xfc]
0067dca1 add esp, 0x14
0067dca4 fstp dword ptr [esp + 0x2c]
0067dca8 mov ecx, edi
0067dcaa fld dword ptr [edi + 0x10c]
0067dcb0 mov byte ptr [esp + 0x14], 1
0067dcb5 fstp dword ptr [esp + 0x30]
0067dcb9 fld dword ptr [edi + 0x11c]
0067dcbf fstp dword ptr [esp + 0x34]
0067dcc3 call ebp
0067dcc5 test eax, eax
0067dcc7 jne 0x67dcd2
0067dcc9 push 1
0067dccb mov ecx, edi
0067dccd call 0x6850d0 ; ?getSubMesh@RbxSubEntity@Ogre@@QAEPAVSubMesh@2@H@Z
0067dcd2 mov ecx, dword ptr [esp + 0x1c]
0067dcd6 mov edx, dword ptr [ecx]
0067dcd8 push eax
0067dcd9 mov eax, dword ptr [edx + 0x1c8]
0067dcdf call eax
0067dce1 fld dword ptr [eax]
0067dce3 add eax, 4
0067dce6 fstp dword ptr [esp + 0x44]
0067dcea push eax
0067dceb lea ecx, [esp + 0x4c]
0067dcef call dword ptr [0x804498] ; rgmain!??0Vector3@Ogre@@QAE@ABV01@@Z
0067dcf5 fld dword ptr [esp + 0x48]
0067dcf9 fadd dword ptr [esp + 0x2c]
0067dcfd lea ecx, [esp + 0x38]
0067dd01 push ecx
0067dd02 lea ecx, [esp + 0x4c]
0067dd06 fstp dword ptr [esp + 0x3c]
0067dd0a fld dword ptr [esp + 0x50]
0067dd0e fadd dword ptr [esp + 0x34]
0067dd12 fstp dword ptr [esp + 0x40]
0067dd16 fld dword ptr [esp + 0x54]
0067dd1a fadd dword ptr [esp + 0x38]
0067dd1e fstp dword ptr [esp + 0x44]
0067dd22 call dword ptr [0x8045a0] ; rgmain!??4Vector3@Ogre@@QAEAAV01@ABV01@@Z
0067dd28 cmp byte ptr [esi + 0x278], 0
0067dd2f je 0x67dd4d
0067dd31 mov ecx, dword ptr [esp + 0x80]
0067dd38 mov edx, dword ptr [ecx]
0067dd3a mov edx, dword ptr [edx + 0x174]
0067dd40 push 0
0067dd42 lea eax, [esp + 0x48]
0067dd46 push eax
0067dd47 call edx
0067dd49 mov byte ptr [esp + 0x14], al
0067dd4d mov ecx, dword ptr [esp + 0x14]
0067dd51 mov eax, dword ptr [edi]
0067dd53 mov edx, dword ptr [eax + 0x40]
0067dd56 push ecx
0067dd57 mov ecx, edi
0067dd59 call edx
0067dd5b cmp byte ptr [esp + 0x14], 0
0067dd60 jne 0x67dd91
0067dd62 mov eax, dword ptr [esi + 0x2b4]
0067dd68 sub eax, dword ptr [esi + 0x2b0]
0067dd6e cmp ebx, eax
0067dd70 jb 0x67dd78
0067dd72 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067dd78 mov ecx, dword ptr [esi + 0x2b0]
0067dd7e mov byte ptr [ebx + ecx], 2
0067dd82 jmp 0x67de2a
0067dd87 mov byte ptr [esp + 0x13], 0
0067dd8c jmp 0x67dbe4
0067dd91 mov edx, dword ptr [esi + 0x2b4]
0067dd97 sub edx, dword ptr [esi + 0x2b0]
0067dd9d cmp ebx, edx
0067dd9f jb 0x67dda7
0067dda1 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067dda7 cmp byte ptr [esp + 0x13], 0
0067ddac mov eax, dword ptr [esi + 0x2b0]
0067ddb2 mov byte ptr [ebx + eax], 1
0067ddb6 je 0x67de2a
0067ddb8 mov edx, dword ptr [edi]
0067ddba mov eax, dword ptr [esp + 0x80]
0067ddc1 mov edx, dword ptr [edx + 0x20]
0067ddc4 push eax
0067ddc5 mov ecx, edi
0067ddc7 mov dword ptr [esp + 0x28], ebx
0067ddcb call edx
0067ddcd push ecx
0067ddce fstp dword ptr [esp]
0067ddd1 call dword ptr [0x80459c] ; rgmain!?Sqrt@Math@Ogre@@SAMM@Z
0067ddd7 mov eax, dword ptr [edi]
0067ddd9 fstp dword ptr [esp + 0x24]
0067dddd mov edx, dword ptr [eax + 0x4c]
0067dde0 add esp, 4
0067dde3 mov ecx, edi
0067dde5 call edx
0067dde7 fcomp dword ptr [0x827494]
0067dded mov dword ptr [esp + 0x18], 1
0067ddf5 fnstsw ax
0067ddf7 test ah, 0x44
0067ddfa jnp 0x67de04
0067ddfc mov dword ptr [esp + 0x18], 0
0067de04 fld dword ptr [esp + 0x20]
0067de08 lea eax, [esp + 0x24]
0067de0c fsub dword ptr [esp + 0x44]
0067de10 push eax
0067de11 fild dword ptr [esp + 0x1c]
0067de15 lea ecx, [esp + 0x5c]
0067de19 fmul qword ptr [0x81eef0]
0067de1f fsubp st(1)
0067de21 fstp dword ptr [esp + 0x2c]
0067de25 call 0x6740e0 ; func_006740e0
0067de2a mov ecx, dword ptr [esi + 0xe8]
0067de30 sub ecx, dword ptr [esi + 0xe4]
0067de36 inc ebx
0067de37 sar ecx, 2
0067de3a cmp ebx, ecx
0067de3c jl 0x67dc61
0067de42 mov edi, dword ptr [esp + 0x68]
0067de46 mov ebp, dword ptr [esp + 0x64]
0067de4a cmp byte ptr [esp + 0x13], 0
0067de4f je 0x67e2aa
0067de55 mov ecx, dword ptr [esi + 0x274]
0067de5b sub edi, ebp
0067de5d sar edi, 3
0067de60 mov dword ptr [esp + 0x80], edi
0067de67 call 0x71f210 ; ?GetWriteOffset@BitStream@RakNet@@QBEHXZ
0067de6c cmp eax, 0x1e
0067de6f jle 0x67e122
0067de75 mov ecx, dword ptr [esi + 0x274]
0067de7b push 0
0067de7d call 0x678630 ; func_00678630
0067de82 mov ecx, dword ptr [esi + 0x274]
0067de88 push 0x14
0067de8a mov edi, eax
0067de8c call 0x679990 ; func_00679990
0067de91 fst dword ptr [esp + 0x80]
0067de98 fld1
0067de9a push ecx
0067de9b fdiv st(1)
0067de9d fst dword ptr [esp + 0x24]
0067dea1 fxch st(1)
0067dea3 fsub dword ptr [edi]
0067dea5 fmulp st(1)
0067dea7 fstp dword ptr [esp]
0067deaa call dword ptr [0x804598] ; rgmain!?Abs@Math@Ogre@@SAMM@Z
0067deb0 fcomp dword ptr [0x8249f8]
0067deb6 add esp, 4
0067deb9 fnstsw ax
0067debb test ah, 0x41
0067debe jnp 0x67df1f
0067dec0 fld dword ptr [edi + 4]
0067dec3 mov ebx, dword ptr [esp + 0x68]
0067dec7 fcomp dword ptr [edi + 8]
0067deca mov ebp, dword ptr [esp + 0x64]
0067dece fnstsw ax
0067ded0 test ah, 0x41
0067ded3 jne 0x67df0c
0067ded5 mov edx, ebx
0067ded7 sub edx, ebp
0067ded9 sar edx, 3
0067dedc mov dword ptr [esp + 0x80], edx
0067dee3 fild dword ptr [esp + 0x80]
0067deea fcom dword ptr [edi + 8]
0067deed fnstsw ax
0067deef test ah, 0x41
0067def2 jne 0x67def9
0067def4 fstp st(0)
0067def6 fld dword ptr [edi + 8]
0067def9 call 0x6a17f0 ; __ftol2_sse
0067defe mov edi, eax
0067df00 mov dword ptr [esp + 0x80], edi
0067df07 jmp 0x67e12a
0067df0c mov edi, ebx
0067df0e sub edi, ebp
0067df10 sar edi, 3
0067df13 mov dword ptr [esp + 0x80], edi
0067df1a jmp 0x67e12a
0067df1f fld dword ptr [0x962f6c]
0067df25 fld dword ptr [esp + 0x80]
0067df2c fcom st(1)
0067df2e fnstsw ax
0067df30 test ah, 0x41
0067df33 jne 0x67e092
0067df39 fld dword ptr [esi + 0x29c]
0067df3f fmul dword ptr [0x82748c]
0067df45 call 0x6a17f0 ; __ftol2_sse
0067df4a fld dword ptr [0x962f70]
0067df50 fld st(0)
0067df52 mov dword ptr [esp + 0x80], eax
0067df59 fxch st(1)
0067df5b fcomp st(2)
0067df5d fnstsw ax
0067df5f test ah, 5
0067df62 jp 0x67df88
0067df64 fstp st(2)
0067df66 lea ebx, [edi + 8]
0067df69 fstp st(1)
0067df6b fstp st(0)
0067df6d fild dword ptr [esp + 0x80]
0067df74 fld st(0)
0067df76 fmul dword ptr [ebx]
0067df78 call 0x6a17f0 ; __ftol2_sse
0067df7d mov edi, eax
0067df7f mov dword ptr [esp + 0x80], edi
0067df86 jmp 0x67dfdc
0067df88 fild dword ptr [esp + 0x80]
0067df8f mov eax, dword ptr [0x804594] ; rgmain!?HALF_PI@Math@Ogre@@2MB
0067df94 push 0
0067df96 push ecx
0067df97 fstp dword ptr [esp + 0x88]
0067df9e fxch st(1)
0067dfa0 fsub st(2)
0067dfa2 fmul dword ptr [eax]
0067dfa4 fxch st(1)
0067dfa6 fsubrp st(2)
0067dfa8 fdivrp st(1)
0067dfaa fstp dword ptr [esp]
0067dfad call dword ptr [0x804590] ; rgmain!?Sin@Math@Ogre@@SAMM_N@Z
0067dfb3 fld1
0067dfb5 fld st(0)
0067dfb7 lea ebx, [edi + 8]
0067dfba fld dword ptr [esp + 0x88]
0067dfc1 add esp, 8
0067dfc4 fsub st(1), st(0)
0067dfc6 fxch st(3)
0067dfc8 fmulp st(1)
0067dfca fsubp st(1)
0067dfcc fmul dword ptr [ebx]
0067dfce call 0x6a17f0 ; __ftol2_sse
0067dfd3 mov edi, eax
0067dfd5 mov dword ptr [esp + 0x80], eax
0067dfdc mov ecx, dword ptr [esi + 0xe8]
0067dfe2 fild dword ptr [esp + 0x80]
0067dfe9 sub ecx, dword ptr [esi + 0xe4]
0067dfef sar ecx, 2
0067dff2 mov dword ptr [esp + 0x20], ecx
0067dff6 fild dword ptr [esp + 0x20]
0067dffa test ecx, ecx
0067dffc jge 0x67e004
0067dffe fadd dword ptr [0x819778]
0067e004 fmul st(2)
0067e006 fcompp
0067e008 fnstsw ax
0067e00a test ah, 0x41
0067e00d jne 0x67e048
0067e00f mov edx, dword ptr [esi + 0xe8]
0067e015 sub edx, dword ptr [esi + 0xe4]
0067e01b sar edx, 2
0067e01e mov dword ptr [esp + 0x80], edx
0067e025 fild dword ptr [esp + 0x80]
0067e02c test edx, edx
0067e02e jge 0x67e036
0067e030 fadd dword ptr [0x819778]
0067e036 fmulp st(1)
0067e038 call 0x6a17f0 ; __ftol2_sse
0067e03d mov edi, eax
0067e03f mov dword ptr [esp + 0x80], edi
0067e046 jmp 0x67e04a
0067e048 fstp st(0)
0067e04a fild dword ptr [esp + 0x80]
0067e051 push ecx
0067e052 fsubr dword ptr [ebx]
0067e054 fstp dword ptr [esp]
0067e057 call dword ptr [0x804598] ; rgmain!?Abs@Math@Ogre@@SAMM@Z
0067e05d fcomp dword ptr [0x84c1e0]
0067e063 add esp, 4
0067e066 fnstsw ax
0067e068 test ah, 5
0067e06b jp 0x67e07d
0067e06d fld dword ptr [ebx]
0067e06f call 0x6a17f0 ; __ftol2_sse
0067e074 mov edi, eax
0067e076 mov dword ptr [esp + 0x80], edi
0067e07d mov eax, dword ptr [esi + 0x2a0]
0067e083 cmp edi, eax
0067e085 jge 0x67e0e8
0067e087 mov edi, eax
0067e089 mov dword ptr [esp + 0x80], edi
0067e090 jmp 0x67e0e8
0067e092 fld dword ptr [edi + 4]
0067e095 lea ecx, [edi + 8]
0067e098 fcomp dword ptr [ecx]
0067e09a fnstsw ax
0067e09c test ah, 0x41
0067e09f jne 0x67e106
0067e0a1 fld dword ptr [ecx]
0067e0a3 call 0x6a17f0 ; __ftol2_sse
0067e0a8 fsubp st(1)
0067e0aa mov edi, eax
0067e0ac mov dword ptr [esp + 0x80], edi
0067e0b3 fmul dword ptr [esp + 0x20]
0067e0b7 fld dword ptr [0x827278]
0067e0bd fcom st(1)
0067e0bf fnstsw ax
0067e0c1 test ah, 5
0067e0c4 jp 0x67e0ca
0067e0c6 fstp st(1)
0067e0c8 jmp 0x67e0cc
0067e0ca fstp st(0)
0067e0cc fimul dword ptr [esp + 0x80]
0067e0d3 call 0x6a17f0 ; __ftol2_sse
0067e0d8 lea ecx, [edi + 0x28]
0067e0db cmp eax, ecx
0067e0dd jl 0x67e0e8
0067e0df mov edi, eax
0067e0e1 mov dword ptr [esp + 0x80], eax
0067e0e8 mov ebx, dword ptr [esp + 0x68]
0067e0ec mov ebp, dword ptr [esp + 0x64]
0067e0f0 mov eax, ebx
0067e0f2 sub eax, ebp
0067e0f4 sar eax, 3
0067e0f7 cmp edi, eax
0067e0f9 jle 0x67e12a
0067e0fb mov edi, eax
0067e0fd mov dword ptr [esp + 0x80], edi
0067e104 jmp 0x67e12a
0067e106 mov ebx, dword ptr [esp + 0x68]
0067e10a fstp st(0)
0067e10c mov ebp, dword ptr [esp + 0x64]
0067e110 fstp st(0)
0067e112 mov edi, ebx
0067e114 sub edi, ebp
0067e116 sar edi, 3
0067e119 mov dword ptr [esp + 0x80], edi
0067e120 jmp 0x67e12a
0067e122 mov ebx, dword ptr [esp + 0x68]
0067e126 mov ebp, dword ptr [esp + 0x64]
0067e12a mov edx, ebx
0067e12c sub edx, ebp
0067e12e sar edx, 3
0067e131 cmp edi, edx
0067e133 jge 0x67e237
0067e139 mov dword ptr [esp + 0x20], ebx
0067e13d cmp ebp, ebx
0067e13f jbe 0x67e14f
0067e141 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067e147 mov ebx, dword ptr [esp + 0x68]
0067e14b mov ebp, dword ptr [esp + 0x64]
0067e14f mov eax, dword ptr [esp + 0x58]
0067e153 cmp ebp, ebx
0067e155 mov ebx, dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0067e15b mov dword ptr [esp + 0x24], eax
0067e15f jbe 0x67e167
0067e161 call ebx
0067e163 mov eax, dword ptr [esp + 0x24]
0067e167 test eax, eax
0067e169 je 0x67e171
0067e16b cmp eax, dword ptr [esp + 0x58]
0067e16f je 0x67e173
0067e171 call ebx
0067e173 mov eax, dword ptr [esp + 0x20]
0067e177 mov ecx, eax
0067e179 sub ecx, ebp
0067e17b sar ecx, 3
0067e17e push ecx
0067e17f push eax
0067e180 push ebp
0067e181 call 0x67d820 ; ??$_Sort@PANH@std@@YAXPAN0H@Z
0067e186 mov eax, dword ptr [esp + 0x74]
0067e18a mov ebp, dword ptr [esp + 0x70]
0067e18e sub eax, ebp
0067e190 sar eax, 3
0067e193 add esp, 0xc
0067e196 cmp edi, eax
0067e198 jge 0x67e237
0067e19e jb 0x67e1a6
0067e1a0 call ebx
0067e1a2 mov ebp, dword ptr [esp + 0x64]
0067e1a6 mov edx, dword ptr [esi + 0xe8]
0067e1ac sub edx, dword ptr [esi + 0xe4]
0067e1b2 mov ebp, dword ptr [ebp + edi*8]
0067e1b6 sar edx, 2
0067e1b9 cmp ebp, edx
0067e1bb jb 0x67e1bf
0067e1bd call ebx
0067e1bf mov eax, dword ptr [esi + 0xe4]
0067e1c5 mov ecx, dword ptr [eax + ebp*4]
0067e1c8 push 0
0067e1ca push 0x96301c
0067e1cf lea eax, [eax + ebp*4]
0067e1d2 push 0x962ffc
0067e1d7 push 0
0067e1d9 push ecx
0067e1da call 0x6a17c6 ; ___RTDynamicCast
0067e1df mov edx, dword ptr [eax]
0067e1e1 add esp, 0x14
0067e1e4 mov ecx, eax
0067e1e6 mov eax, dword ptr [edx + 0x40]
0067e1e9 push 0
0067e1eb call eax
0067e1ed mov ecx, dword ptr [esp + 0x68]
0067e1f1 sub ecx, dword ptr [esp + 0x64]
0067e1f5 sar ecx, 3
0067e1f8 cmp edi, ecx
0067e1fa jb 0x67e1fe
0067e1fc call ebx
0067e1fe mov eax, dword ptr [esi + 0x2b4]
0067e204 mov edx, dword ptr [esp + 0x64]
0067e208 sub eax, dword ptr [esi + 0x2b0]
0067e20e mov ebp, dword ptr [edx + edi*8]
0067e211 cmp ebp, eax
0067e213 jb 0x67e217
0067e215 call ebx
0067e217 mov ecx, dword ptr [esi + 0x2b0]
0067e21d mov byte ptr [ecx + ebp], 3
0067e221 mov eax, dword ptr [esp + 0x68]
0067e225 mov ebp, dword ptr [esp + 0x64]
0067e229 sub eax, ebp
0067e22b inc edi
0067e22c sar eax, 3
0067e22f cmp edi, eax
0067e231 jl 0x67e19e
0067e237 cmp byte ptr [esi + 0x27a], 0
0067e23e je 0x67e2aa
0067e240 fld dword ptr [0x81c3b8]
0067e246 mov ecx, dword ptr [esi + 0x274]
0067e24c mov eax, 0xbf800000
0067e251 fstp dword ptr [esp + 0x44]
0067e255 lea edx, [esp + 0x44]
0067e259 push edx
0067e25a mov dword ptr [esp + 0x4c], eax
0067e25e mov dword ptr [esp + 0x50], eax
0067e262 mov dword ptr [esp + 0x54], eax
0067e266 mov dword ptr [esp + 0x58], eax
0067e26a call 0x6785f0 ; func_006785f0
0067e26f mov ecx, dword ptr [esi + 0x274]
0067e275 push 0
0067e277 call 0x678630 ; func_00678630
0067e27c mov ecx, dword ptr [esp + 0x68]
0067e280 sub ecx, dword ptr [esp + 0x64]
0067e284 sar ecx, 3
0067e287 mov dword ptr [esp + 0x20], ecx
0067e28b fild dword ptr [esp + 0x20]
0067e28f test ecx, ecx
0067e291 jge 0x67e299
0067e293 fadd dword ptr [0x819778]
0067e299 fstp dword ptr [eax + 4]
0067e29c fild dword ptr [esp + 0x80]
0067e2a3 fstp dword ptr [eax + 8]
0067e2a6 mov ebp, dword ptr [esp + 0x64]
0067e2aa xor esi, esi
0067e2ac cmp ebp, esi
0067e2ae je 0x67e2b9
0067e2b0 push ebp
0067e2b1 call 0x6a067a ; ??3@YAXPAX@Z
0067e2b6 add esp, 4
0067e2b9 mov edx, dword ptr [esp + 0x58]
0067e2bd push edx
0067e2be mov dword ptr [esp + 0x68], esi
0067e2c2 mov dword ptr [esp + 0x6c], esi
0067e2c6 mov dword ptr [esp + 0x70], esi
0067e2ca call 0x6a067a ; ??3@YAXPAX@Z
0067e2cf mov ecx, dword ptr [esp + 0x74]
0067e2d3 add esp, 4
0067e2d6 pop edi
0067e2d7 pop esi
0067e2d8 pop ebp
0067e2d9 pop ebx
0067e2da mov dword ptr fs:[0], ecx
0067e2e1 add esp, 0x6c
0067e2e4 ret 4
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
fn_0065b430: __thiscall member helper (ecx = object) taking 3 stack arg(s): extern "C" int __fastcall fn_0065b430(void* self, int unusedEdx, int a1, int a2, int a3);
fn_0065aee0: __thiscall member helper (ecx = object) taking 5 stack arg(s): extern "C" int __fastcall fn_0065aee0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
fn_006740e0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_006740e0(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
0x00678630: FrameHistory::Frame* FrameHistory::get(int ago)   (defined in OgreVisualEngine.cpp; headers OgreRbx/VisualEngine2008.h, OgreRbxNode/RbxSceneNode2008.h, OgreRbxNode/TwoDManager2008.h)
0x00679990: float FrameHistory::median(int n)   (defined in OgreVisualEngine.cpp; headers OgreRbx/VisualEngine2008.h, OgreRbxNode/RbxSceneNode2008.h, OgreRbxNode/TwoDManager2008.h)
0x006785f0: void FrameHistory::push(const Frame& frame)   (defined in OgreVisualEngine.cpp; headers OgreRbx/VisualEngine2008.h, OgreRbxNode/RbxSceneNode2008.h, OgreRbxNode/TwoDManager2008.h)
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_0067daf0.cpp(25) : error C2148: total size of array must not exceed 0x7fffffff bytes
AutoRecover_0067daf0.cpp(25) : error C2148: total size of array must not exceed 0x7fffffff bytes
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: best-effort draft. Class and header layouts are unknown, so everything is declared locally with extern "C" fn_ names.
#include <vector>
#include <algorithm>
#include <math.h>

struct Obj;
struct Vec3 { float x, y, z; };

// INFERRED: 0x278 flag selects the visibility query, 0x27a flag selects the "mark selected" output.
struct Self {
    void** vtbl;
    char pad0[0xe0];
    Obj** itemsBegin;                       // 0xe4
    Obj** itemsEnd;                         // 0xe8
    char pad1[0x274 - 0xec];
    void* history;                          // 0x274 FrameHistory*
    bool flag278;
    char pad2;
    bool flag27a;
    char pad3[0x29c - 0x27b];
    float ratio;                            // 0x29c
    int minCount;                           // 0x2a0
    std::vector<unsigned char> scratch;     // 0x2a4
    char pad4[0x2b0 - 0x2a4 - sizeof(std::vector<unsigned char>)];
    std::vector<char> state;                // 0x2b0
};

struct Frame { float a, b, c; };

extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_0065b430(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_0065aee0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006740e0(void* self, int unusedEdx, int a1);
extern "C" Frame* __fastcall fn_00678630(void* self, int unusedEdx, int ago);
extern "C" float __fastcall fn_00679990(void* self, int unusedEdx, int n);
extern "C" void __fastcall fn_006785f0(void* self, int unusedEdx, const void* frame);

extern bool g_enabled;  // 0x962f64
extern float g_k0;      // 0x962f6c
extern float g_k1;      // 0x962f70

extern "C" void __fastcall fn_0067daf0(Self* self, int unusedEdx, void* arg1)
{
    std::vector<std::pair<int, double> > order;
    std::vector<double> dists;
    bool enabled = g_enabled && self->history;
    size_t n = self->itemsEnd - self->itemsBegin;

    if (enabled) {
        dists.resize(n);
    }
    if (n) {
        self->scratch.resize(n, 0);
        memset(&self->scratch[0], 0, self->scratch.size());
    }
    // INFERRED: per-item visibility pass; decompiled control flow incomplete.
    for (size_t i = 0; i < n; ++i) {
        self->state[i] = 2;
    }
    if (enabled) {
        int count = (int)dists.size();
        std::sort(dists.begin(), dists.end());
        for (int i = 0; i < count; ++i) {
            self->state[i] = 3;
        }
    }
}

```
Fix and answer with the full corrected file in one cpp fenced block.