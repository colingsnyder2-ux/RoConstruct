You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004e07e0 at 0x004e07e0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004e07e0 push ebp
004e07e1 mov ebp, esp
004e07e3 and esp, 0xfffffff8
004e07e6 push -1
004e07e8 push 0x7ca33e
004e07ed mov eax, dword ptr fs:[0]
004e07f3 push eax
004e07f4 mov dword ptr fs:[0], esp
004e07fb sub esp, 0x188
004e0801 mov eax, dword ptr [ebp + 8]
004e0804 push ebx
004e0805 push esi
004e0806 mov esi, dword ptr [ebp + 0x10]
004e0809 push edi
004e080a push eax
004e080b lea ecx, [esp + 0x94]
004e0812 shr esi, 9
004e0815 push ecx
004e0816 and esi, 7
004e0819 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e081e fld dword ptr [esp + 0xa0]
004e0825 fabs
004e0827 mov ebx, 4
004e082c fld dword ptr [esp + 0x9c]
004e0833 add esp, 8
004e0836 fabs
004e0838 fld dword ptr [esp + 0x90]
004e083f fabs
004e0841 fld dword ptr [ebp + 0xc]
004e0844 fsub st(1), st(0)
004e0846 fsubp st(2)
004e0848 fstp dword ptr [esp + 0x14]
004e084c fstp dword ptr [esp + 0x18]
004e0850 fstp dword ptr [esp + 0x1c]
004e0854 fldz
004e0856 fst dword ptr [esp + 0x28]
004e085a fst dword ptr [esp + 0x2c]
004e085e fld st(0)
004e0860 fxch st(1)
004e0862 fst dword ptr [esp + 0x3c]
004e0866 cmp esi, ebx
004e0868 ja 0x4e091a
004e086e jmp dword ptr [esi*4 + 0x4e13f0]
004e0875 fstp st(0)
004e0877 lea edx, [esp + 0x4c]
004e087b fstp st(0)
004e087d push edx
004e087e fld dword ptr [0x9413c4]
004e0884 lea ecx, [esp + 0x18]
004e0888 fstp dword ptr [esp + 0x3c]
004e088c fld dword ptr [0x9413c8]
004e0892 fstp dword ptr [esp + 0x40]
004e0896 call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004e089b fld dword ptr [eax]
004e089d fld dword ptr [0x81c434]
004e08a3 fmul st(1), st(0)
004e08a5 fmul dword ptr [eax + 4]
004e08a8 fxch st(1)
004e08aa fstp dword ptr [esp + 0x28]
004e08ae fstp dword ptr [esp + 0x2c]
004e08b2 fld dword ptr [esp + 0x38]
004e08b6 fldz
004e08b8 jmp 0x4e091a
004e08ba fld dword ptr [0x81c434]
004e08c0 fstp dword ptr [esp + 0x28]
004e08c4 fld dword ptr [0x826e6c]
004e08ca fstp dword ptr [esp + 0x2c]
004e08ce jmp 0x4e091a
004e08d0 fld dword ptr [0x81c434]
004e08d6 fstp dword ptr [esp + 0x28]
004e08da fld dword ptr [0x826e6c]
004e08e0 fstp dword ptr [esp + 0x2c]
004e08e4 fld dword ptr [0x826e68]
004e08ea jmp 0x4e0916
004e08ec fld dword ptr [0x81c434]
004e08f2 fst dword ptr [esp + 0x28]
004e08f6 fstp dword ptr [esp + 0x2c]
004e08fa fld dword ptr [0x826e64]
004e0900 jmp 0x4e0916
004e0902 fld dword ptr [0x81c434]
004e0908 fst dword ptr [esp + 0x28]
004e090c fstp dword ptr [esp + 0x2c]
004e0910 fld dword ptr [0x826e60]
004e0916 fstp dword ptr [esp + 0x3c]
004e091a fld dword ptr [ebp + 0x14]
004e091d mov eax, dword ptr [0x972814]
004e0922 fmul dword ptr [0x826e44]
004e0928 faddp st(2)
004e092a fxch st(1)
004e092c fstp dword ptr [esp + 0x38]
004e0930 test al, 1
004e0932 jne 0x4e0948
004e0934 or eax, 1
004e0937 fst dword ptr [0x97280c]
004e093d fst dword ptr [0x972810]
004e0943 mov dword ptr [0x972814], eax
004e0948 test al, 2
004e094a jne 0x4e0962
004e094c or eax, 2
004e094f fst dword ptr [0x972804]
004e0955 fstp dword ptr [0x972808]
004e095b mov dword ptr [0x972814], eax
004e0960 jmp 0x4e0964
004e0962 fstp st(0)
004e0964 cmp byte ptr [0x97275c], 0
004e096b fld dword ptr [0x819bac]
004e0971 jne 0x4e0c63
004e0977 mov edi, dword ptr [0x8027b0] ; MSVCR90!rand
004e097d fstp st(0)
004e097f call edi
004e0981 mov dword ptr [esp + 0x10], eax
004e0985 fild dword ptr [esp + 0x10]
004e0989 fmul dword ptr [0x826e5c]
004e098f fsub dword ptr [0x826e3c]
004e0995 fstp dword ptr [esp + 0x58]
004e0999 call edi
004e099b mov dword ptr [esp + 0x10], eax
004e099f fild dword ptr [esp + 0x10]
004e09a3 fmul dword ptr [0x826e5c]
004e09a9 fsub dword ptr [0x826e3c]
004e09af fstp dword ptr [esp + 0x5c]
004e09b3 call edi
004e09b5 mov dword ptr [esp + 0x10], eax
004e09b9 fild dword ptr [esp + 0x10]
004e09bd fmul dword ptr [0x826e40]
004e09c3 fcomp dword ptr [0x819bac]
004e09c9 fnstsw ax
004e09cb fld dword ptr [esp + 0x58]
004e09cf test ah, 0x41
004e09d2 je 0x4e09d6
004e09d4 fchs
004e09d6 fstp dword ptr [esp + 0x4c]
004e09da call edi
004e09dc mov dword ptr [esp + 0x10], eax
004e09e0 fild dword ptr [esp + 0x10]
004e09e4 fmul dword ptr [0x826e40]
004e09ea fld dword ptr [0x819bac]
004e09f0 fcom st(1)
004e09f2 fnstsw ax
004e09f4 fstp st(1)
004e09f6 fld dword ptr [esp + 0x5c]
004e09fa fld st(0)
004e09fc test ah, 5
004e09ff jnp 0x4e0a03
004e0a01 fchs
004e0a03 fld dword ptr [esp + 0x58]
004e0a07 fst dword ptr [0x97280c]
004e0a0d fxch st(2)
004e0a0f fst dword ptr [0x972810]
004e0a15 fld dword ptr [esp + 0x4c]
004e0a19 fst dword ptr [0x972804]
004e0a1f fxch st(2)
004e0a21 fst dword ptr [0x972808]
004e0a27 fxch st(1)
004e0a29 fxch st(2)
004e0a2b fxch st(1)
004e0a2d xor edi, edi
004e0a2f cmp esi, edi
004e0a31 jne 0x4e0c88
004e0a37 fstp st(4)
004e0a39 lea eax, [esp + 0x90]
004e0a40 fxch st(2)
004e0a42 push eax
004e0a43 fst dword ptr [esp + 0x94]
004e0a4a lea ecx, [esp + 0x88]
004e0a51 fxch st(1)
004e0a53 push ecx
004e0a54 fst dword ptr [esp + 0x9c]
004e0a5b fld1
004e0a5d fst dword ptr [esp + 0xa0]
004e0a64 fst dword ptr [esp + 0x5c]
004e0a68 fst dword ptr [esp + 0xc8]
004e0a6f fstp dword ptr [esp + 0xd4]
004e0a76 fxch st(1)
004e0a78 fstp dword ptr [esp + 0x54]
004e0a7c fxch st(2)
004e0a7e fst dword ptr [esp + 0x58]
004e0a82 fstp dword ptr [esp + 0xd0]
004e0a89 fst dword ptr [esp + 0xc0]
004e0a90 fstp dword ptr [esp + 0xcc]
004e0a97 fstp dword ptr [esp + 0xc4]
004e0a9e call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0aa3 fld dword ptr [esp + 0x1c]
004e0aa7 lea edx, [esp + 0x48]
004e0aab fchs
004e0aad push edx
004e0aae fstp dword ptr [esp + 0x4c]
004e0ab2 lea eax, [esp + 0x84]
004e0ab9 fld dword ptr [esp + 0x24]
004e0abd push eax
004e0abe fchs
004e0ac0 fstp dword ptr [esp + 0x54]
004e0ac4 fld dword ptr [esp + 0x2c]
004e0ac8 fstp dword ptr [esp + 0x58]
004e0acc call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0ad1 push 1
004e0ad3 lea ecx, [esp + 0x4c]
004e0ad7 push ecx
004e0ad8 lea edx, [esp + 0x9c]
004e0adf push edx
004e0ae0 lea eax, [esp + 0x94]
004e0ae7 push eax
004e0ae8 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0aed lea ecx, [esp + 0xd8]
004e0af4 push ecx
004e0af5 lea edx, [esp + 0xa8]
004e0afc mov esi, eax
004e0afe push edx
004e0aff mov dword ptr [esp + 0x4c], esi
004e0b03 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0b08 fld dword ptr [esp + 0x3c]
004e0b0c fstp dword ptr [esp + 0x68]
004e0b10 lea eax, [esp + 0x68]
004e0b14 fld dword ptr [esp + 0x40]
004e0b18 push eax
004e0b19 fchs
004e0b1b lea ecx, [esp + 0xa4]
004e0b22 fstp dword ptr [esp + 0x70]
004e0b26 push ecx
004e0b27 fld dword ptr [esp + 0x4c]
004e0b2b fstp dword ptr [esp + 0x78]
004e0b2f call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0b34 push 1
004e0b36 lea edx, [esp + 0x6c]
004e0b3a push edx
004e0b3b lea eax, [esp + 0xbc]
004e0b42 push eax
004e0b43 lea ecx, [esp + 0xb4]
004e0b4a push ecx
004e0b4b call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0b50 add esp, 0x40
004e0b53 mov edi, eax
004e0b55 lea edx, [esp + 0xc4]
004e0b5c push edx
004e0b5d lea eax, [esp + 0x88]
004e0b64 push eax
004e0b65 mov dword ptr [esp + 0x3c], edi
004e0b69 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0b6e fld dword ptr [esp + 0x1c]
004e0b72 fstp dword ptr [esp + 0x48]
004e0b76 fld dword ptr [esp + 0x20]
004e0b7a lea ecx, [esp + 0x48]
004e0b7e fstp dword ptr [esp + 0x4c]
004e0b82 push ecx
004e0b83 fld dword ptr [esp + 0x28]
004e0b87 lea edx, [esp + 0x84]
004e0b8e push edx
004e0b8f fstp dword ptr [esp + 0x58]
004e0b93 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0b98 push 1
004e0b9a lea eax, [esp + 0x4c]
004e0b9e push eax
004e0b9f lea ecx, [esp + 0x9c]
004e0ba6 push ecx
004e0ba7 lea edx, [esp + 0x94]
004e0bae push edx
004e0baf call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0bb4 mov ebx, eax
004e0bb6 lea eax, [esp + 0x6c]
004e0bba push eax
004e0bbb lea ecx, [esp + 0xa8]
004e0bc2 push ecx
004e0bc3 mov dword ptr [esp + 0x38], ebx
004e0bc7 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0bcc fld dword ptr [esp + 0x3c]
004e0bd0 fchs
004e0bd2 lea edx, [esp + 0x68]
004e0bd6 fstp dword ptr [esp + 0x68]
004e0bda push edx
004e0bdb fld dword ptr [esp + 0x44]
004e0bdf lea eax, [esp + 0xa4]
004e0be6 fstp dword ptr [esp + 0x70]
004e0bea push eax
004e0beb fld dword ptr [esp + 0x4c]
004e0bef fstp dword ptr [esp + 0x78]
004e0bf3 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0bf8 push 1
004e0bfa lea ecx, [esp + 0x6c]
004e0bfe push ecx
004e0bff lea edx, [esp + 0xbc]
004e0c06 push edx
004e0c07 lea eax, [esp + 0xb4]
004e0c0e push eax
004e0c0f call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0c14 add esp, 0x40
004e0c17 lea ecx, [esp + 0x30]
004e0c1b push ecx
004e0c1c lea edx, [esp + 0x14]
004e0c20 push edx
004e0c21 mov edx, dword ptr [ebp + 0x18]
004e0c24 mov dword ptr [esp + 0x38], eax
004e0c28 lea eax, [esp + 0x3c]
004e0c2c push eax
004e0c2d lea ecx, [esp + 0x30]
004e0c31 push ecx
004e0c32 mov ecx, dword ptr [edx]
004e0c34 add ecx, 0xc
004e0c37 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e0c3c mov eax, dword ptr [ebp + 0x1c]
004e0c3f mov ecx, dword ptr [esp + 0x30]
004e0c43 mov dword ptr [eax], esi
004e0c45 mov dword ptr [eax + 4], edi
004e0c48 mov dword ptr [eax + 8], ebx
004e0c4b mov dword ptr [eax + 0xc], ecx
004e0c4e mov ecx, dword ptr [esp + 0x194]
004e0c55 mov dword ptr fs:[0], ecx
004e0c5c pop edi
004e0c5d pop esi
004e0c5e pop ebx
004e0c5f mov esp, ebp
004e0c61 pop ebp
004e0c62 ret
004e0c63 fld dword ptr [0x97280c]
004e0c69 fst dword ptr [esp + 0x58]
004e0c6d fld dword ptr [0x972810]
004e0c73 fst dword ptr [esp + 0x5c]
004e0c77 fld dword ptr [0x972804]
004e0c7d fld dword ptr [0x972808]
004e0c83 jmp 0x4e0a2d
004e0c88 fld dword ptr [esp + 0x14]
004e0c8c lea edx, [esp + 0x4c]
004e0c90 fchs
004e0c92 push edx
004e0c93 fstp dword ptr [esp + 0x64]
004e0c97 lea ecx, [esp + 0x18]
004e0c9b fxch st(1)
004e0c9d fsubrp st(3)
004e0c9f fsubrp st(1)
004e0ca1 fxch st(1)
004e0ca3 fmul st(2)
004e0ca5 fstp dword ptr [esp + 0x14]
004e0ca9 fmulp st(1)
004e0cab fstp dword ptr [esp + 0x38]
004e0caf call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004e0cb4 fld dword ptr [esp + 0x10]
004e0cb8 mov dword ptr [esp + 0x30], edi
004e0cbc fdiv dword ptr [eax]
004e0cbe fstp dword ptr [esp + 0xb0]
004e0cc5 fld dword ptr [esp + 0x34]
004e0cc9 fdiv dword ptr [eax + 4]
004e0ccc fstp dword ptr [esp + 0xb4]
004e0cd3 fld dword ptr [esp + 0x58]
004e0cd7 fstp dword ptr [esp + 0x4c]
004e0cdb test byte ptr [0x972814], bl
004e0ce1 jne 0x4e0d12
004e0ce3 or dword ptr [0x972814], ebx
004e0ce9 mov ecx, 0x9727ec
004e0cee mov dword ptr [esp + 0x19c], edi
004e0cf5 call 0x4293d0 ; ??0?$vector@PBVtrackable@signals@boost@@V?$allocator@PBVtrackable@signals@boost@@@std@@@st
004e0cfa push 0x7fc450
004e0cff call 0x6a17af ; _atexit
004e0d04 add esp, 4
004e0d07 mov dword ptr [esp + 0x19c], 0xffffffff
004e0d12 mov ecx, dword ptr [0x9727fc]
004e0d18 mov eax, dword ptr [0x9727f8]
004e0d1d mov ebx, ecx
004e0d1f cmp eax, ecx
004e0d21 jbe 0x4e0d34
004e0d23 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e0d29 mov ecx, dword ptr [0x9727fc]
004e0d2f mov eax, dword ptr [0x9727f8]
004e0d34 mov esi, dword ptr [0x9727ec]
004e0d3a mov edi, eax
004e0d3c cmp eax, ecx
004e0d3e jbe 0x4e0d46
004e0d40 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e0d46 mov eax, dword ptr [0x9727ec]
004e0d4b push ebx
004e0d4c push esi
004e0d4d push edi
004e0d4e push eax
004e0d4f lea ecx, [esp + 0xac]
004e0d56 push ecx
004e0d57 mov ecx, 0x9727ec
004e0d5c call 0x445dc0 ; ?erase@?$vector@PAVLDrawItem@LDraw2Lua@RBX@@V?$allocator@PAVLDrawItem@LDraw2Lua@RBX@@@std@
004e0d61 fld dword ptr [esp + 0x14]
004e0d65 fld dword ptr [esp + 0x60]
004e0d69 fcom st(1)
004e0d6b fnstsw ax
004e0d6d test ah, 5
004e0d70 jp 0x4e1318
004e0d76 fld dword ptr [0x826e58]
004e0d7c fld dword ptr [esp + 0x18]
004e0d80 fld dword ptr [esp + 0x4c]
004e0d84 jmp 0x4e0d8e
004e0d86 fxch st(3)
004e0d88 fxch st(4)
004e0d8a fxch st(1)
004e0d8c fxch st(3)
004e0d8e fld dword ptr [esp + 0x28]
004e0d92 fadd st(4)
004e0d94 fst dword ptr [esp + 0x10]
004e0d98 fcomp st(5)
004e0d9a fnstsw ax
004e0d9c fstp st(4)
004e0d9e test ah, 0x41
004e0da1 lea eax, [esp + 0x14]
004e0da5 je 0x4e0dab
004e0da7 lea eax, [esp + 0x10]
004e0dab fld dword ptr [eax]
004e0dad mov dword ptr [esp + 0x24], 0
004e0db5 fst dword ptr [esp + 0x70]
004e0db9 fld dword ptr [esp + 0xb0]
004e0dc0 fadd st(5)
004e0dc2 fstp dword ptr [esp + 0x68]
004e0dc6 fld st(1)
004e0dc8 fchs
004e0dca fst dword ptr [esp + 0x64]
004e0dce fld dword ptr [esp + 0x5c]
004e0dd2 fst dword ptr [esp + 0x50]
004e0dd6 fxch st(1)
004e0dd8 fcom st(3)
004e0dda fnstsw ax
004e0ddc test ah, 5
004e0ddf jp 0x4e130e
004e0de5 fxch st(2)
004e0de7 fsubrp st(5)
004e0de9 fxch st(4)
004e0deb fmul dword ptr [0x826e54]
004e0df1 fstp dword ptr [esp + 0xa8]
004e0df8 jmp 0x4e0e10
004e0dfa fld dword ptr [0x826e58]
004e0e00 fld dword ptr [esp + 0x4c]
004e0e04 fxch st(4)
004e0e06 fxch st(2)
004e0e08 fxch st(3)
004e0e0a fxch st(1)
004e0e0c fxch st(2)
004e0e0e fxch st(1)
004e0e10 fld dword ptr [esp + 0x2c]
004e0e14 fadd st(1)
004e0e16 fst dword ptr [esp + 0x10]
004e0e1a fcomp st(2)
004e0e1c fnstsw ax
004e0e1e fstp st(1)
004e0e20 test ah, 0x41
004e0e23 lea eax, [esp + 0x18]
004e0e27 je 0x4e0e2d
004e0e29 lea eax, [esp + 0x10]
004e0e2d fld dword ptr [eax]
004e0e2f lea edx, [esp + 0x100]
004e0e36 fst dword ptr [esp + 0x74]
004e0e3a push edx
004e0e3b fld dword ptr [esp + 0xb8]
004e0e42 lea eax, [esp + 0x14c]
004e0e49 fadd st(4)
004e0e4b push eax
004e0e4c fstp dword ptr [esp + 0x74]
004e0e50 fld dword ptr [esp + 0x40]
004e0e54 fld st(0)
004e0e56 fadd st(4)
004e0e58 fst dword ptr [esp + 0xd8]
004e0e5f fxch st(2)
004e0e61 fsubrp st(3)
004e0e63 fxch st(2)
004e0e65 fmul dword ptr [0x826e50]
004e0e6b fld dword ptr [esp + 0x44]
004e0e6f fadd st(1), st(0)
004e0e71 fxch st(1)
004e0e73 fst dword ptr [esp + 0xdc]
004e0e7a fxch st(3)
004e0e7c fsubrp st(4)
004e0e7e fxch st(3)
004e0e80 fadd dword ptr [esp + 0xb0]
004e0e87 fst dword ptr [esp + 0xe0]
004e0e8e fstp dword ptr [esp + 0xe8]
004e0e95 fxch st(1)
004e0e97 fstp dword ptr [esp + 0xe4]
004e0e9e fxch st(1)
004e0ea0 fst dword ptr [esp + 0xec]
004e0ea7 fstp dword ptr [esp + 0xa8]
004e0eae fstp dword ptr [esp + 0xa4]
004e0eb5 fxch st(1)
004e0eb7 fstp dword ptr [esp + 0x108]
004e0ebe fstp dword ptr [esp + 0x10c]
004e0ec5 fld1
004e0ec7 fstp dword ptr [esp + 0x110]
004e0ece call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0ed3 fld dword ptr [esp + 0x68]
004e0ed7 fstp dword ptr [esp + 0x114]
004e0ede lea ecx, [esp + 0x114]
004e0ee5 fld dword ptr [esp + 0x6c]
004e0ee9 push ecx
004e0eea fstp dword ptr [esp + 0x11c]
004e0ef1 lea edx, [esp + 0x13c]
004e0ef8 fld dword ptr [esp + 0x28]
004e0efc push edx
004e0efd fstp dword ptr [esp + 0x124]
004e0f04 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0f09 push 1
004e0f0b lea eax, [esp + 0xe4]
004e0f12 push eax
004e0f13 lea ecx, [esp + 0x160]
004e0f1a push ecx
004e0f1b lea edx, [esp + 0x14c]
004e0f22 push edx
004e0f23 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0f28 fld dword ptr [esp + 0x88]
004e0f2f fstp dword ptr [esp + 0x144]
004e0f36 mov esi, eax
004e0f38 fld dword ptr [esp + 0x70]
004e0f3c lea eax, [esp + 0x144]
004e0f43 fstp dword ptr [esp + 0x148]
004e0f4a push eax
004e0f4b fld1
004e0f4d lea ecx, [esp + 0x19c]
004e0f54 push ecx
004e0f55 fstp dword ptr [esp + 0x154]
004e0f5c mov dword ptr [esp + 0xd4], esi
004e0f63 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0f68 fld dword ptr [esp + 0x98]
004e0f6f fstp dword ptr [esp + 0x110]
004e0f76 lea edx, [esp + 0x110]
004e0f7d fld dword ptr [esp + 0x8c]
004e0f84 push edx
004e0f85 fstp dword ptr [esp + 0x118]
004e0f8c lea eax, [esp + 0x18c]
004e0f93 fld dword ptr [esp + 0x48]
004e0f97 push eax
004e0f98 fstp dword ptr [esp + 0x120]
004e0f9f call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0fa4 push 1
004e0fa6 lea ecx, [esp + 0x10c]
004e0fad push ecx
004e0fae lea edx, [esp + 0x1b0]
004e0fb5 push edx
004e0fb6 lea eax, [esp + 0x19c]
004e0fbd push eax
004e0fbe call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0fc3 fld dword ptr [esp + 0xa8]
004e0fca fstp dword ptr [esp + 0x158]
004e0fd1 add esp, 0x40
004e0fd4 fld dword ptr [esp + 0x6c]
004e0fd8 lea ecx, [esp + 0x118]
004e0fdf fstp dword ptr [esp + 0x11c]
004e0fe6 push ecx
004e0fe7 fld1
004e0fe9 lea edx, [esp + 0x140]
004e0ff0 mov edi, eax
004e0ff2 fstp dword ptr [esp + 0x124]
004e0ff9 push edx
004e0ffa mov dword ptr [esp + 0xac], edi
004e1001 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e1006 fld dword ptr [esp + 0x78]
004e100a fstp dword ptr [esp + 0xfc]
004e1011 lea eax, [esp + 0xfc]
004e1018 fld dword ptr [esp + 0x7c]
004e101c push eax
004e101d fstp dword ptr [esp + 0x104]
004e1024 lea ecx, [esp + 0x160]
004e102b fld dword ptr [esp + 0x28]
004e102f push ecx
004e1030 fstp dword ptr [esp + 0x10c]
004e1037 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e103c push 1
004e103e lea edx, [esp + 0xf4]
004e1045 push edx
004e1046 lea eax, [esp + 0x154]
004e104d push eax
004e104e lea ecx, [esp + 0x170]
004e1055 push ecx
004e1056 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e105b fld dword ptr [esp + 0x6c]
004e105f fstp dword ptr [esp + 0x98]
004e1066 lea edx, [esp + 0x98]
004e106d fld dword ptr [esp + 0x8c]
004e1074 mov dword ptr [esp + 0x30], eax
004e1078 fstp dword ptr [esp + 0x9c]
004e107f push edx
004e1080 fld1
004e1082 lea eax, [esp + 0x190]
004e1089 push eax
004e108a fstp dword ptr [esp + 0xa8]
004e1091 call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e1096 fld dword ptr [esp + 0x88]
004e109d fstp dword ptr [esp + 0xac]
004e10a4 lea ecx, [esp + 0xac]
004e10ab fld dword ptr [esp + 0x9c]
004e10b2 push ecx
004e10b3 fstp dword ptr [esp + 0xb4]
004e10ba lea edx, [esp + 0x1b0]
004e10c1 fld dword ptr [esp + 0x48]
004e10c5 push edx
004e10c6 fstp dword ptr [esp + 0xbc]
004e10cd call 0x5ec1e0 ; ??$uvwToObject@$02@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e10d2 push 1
004e10d4 lea eax, [esp + 0xd0]
004e10db push eax
004e10dc lea ecx, [esp + 0x1a4]
004e10e3 push ecx
004e10e4 lea edx, [esp + 0x1c0]
004e10eb push edx
004e10ec call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e10f1 mov ecx, dword ptr [0x9727f8]
004e10f7 add esp, 0x40
004e10fa mov dword ptr [esp + 0x34], eax
004e10fe mov dword ptr [esp + 0x20], esi
004e1102 test ecx, ecx
004e1104 jne 0x4e110a
004e1106 xor edx, edx
004e1108 jmp 0x4e1115
004e110a mov edx, dword ptr [0x972800]
004e1110 sub edx, ecx
004e1112 sar edx, 2
004e1115 mov eax, dword ptr [0x9727fc]
004e111a mov ebx, eax
004e111c sub ebx, ecx
004e111e sar ebx, 2
004e1121 cmp ebx, edx
004e1123 mov ebx, dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e1129 jae 0x4e1137
004e112b mov dword ptr [eax], esi
004e112d add eax, 4
004e1130 mov dword ptr [0x9727fc], eax
004e1135 jmp 0x4e1162
004e1137 mov esi, eax
004e1139 cmp ecx, eax
004e113b jbe 0x4e113f
004e113d call ebx
004e113f mov eax, dword ptr [0x9727ec]
004e1144 lea ecx, [esp + 0x20]
004e1148 push ecx
004e1149 push esi
004e114a push eax
004e114b lea edx, [esp + 0xd0]
004e1152 push edx
004e1153 mov ecx, 0x9727ec
004e1158 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e115d mov eax, dword ptr [0x9727fc]
004e1162 mov edx, dword ptr [0x9727f8]
004e1168 mov dword ptr [esp + 0x20], edi
004e116c test edx, edx
004e116e jne 0x4e1174
004e1170 xor ecx, ecx
004e1172 jmp 0x4e117f
004e1174 mov ecx, dword ptr [0x972800]
004e117a sub ecx, edx
004e117c sar ecx, 2
004e117f mov esi, eax
004e1181 sub esi, edx
004e1183 sar esi, 2
004e1186 cmp esi, ecx
004e1188 jae 0x4e1196
004e118a mov dword ptr [eax], edi
004e118c add eax, 4
004e118f mov dword ptr [0x9727fc], eax
004e1194 jmp 0x4e11c1
004e1196 mov esi, eax
004e1198 cmp edx, eax
004e119a jbe 0x4e119e
004e119c call ebx
004e119e mov eax, dword ptr [0x9727ec]
004e11a3 lea ecx, [esp + 0x20]
004e11a7 push ecx
004e11a8 push esi
004e11a9 push eax
004e11aa lea edx, [esp + 0xc4]
004e11b1 push edx
004e11b2 mov ecx, 0x9727ec
004e11b7 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e11bc mov eax, dword ptr [0x9727fc]
004e11c1 mov edx, dword ptr [0x9727f8]
004e11c7 mov esi, dword ptr [esp + 0x10]
004e11cb mov dword ptr [esp + 0x20], esi
004e11cf test edx, edx
004e11d1 jne 0x4e11d7
004e11d3 xor ecx, ecx
004e11d5 jmp 0x4e11e2
004e11d7 mov ecx, dword ptr [0x972800]
004e11dd sub ecx, edx
004e11df sar ecx, 2
004e11e2 mov edi, eax
004e11e4 sub edi, edx
004e11e6 sar edi, 2
004e11e9 cmp edi, ecx
004e11eb jae 0x4e11f9
004e11ed mov dword ptr [eax], esi
004e11ef add eax, 4
004e11f2 mov dword ptr [0x9727fc], eax
004e11f7 jmp 0x4e1221
004e11f9 mov esi, eax
004e11fb cmp edx, eax
004e11fd jbe 0x4e1201
004e11ff call ebx
004e1201 mov eax, dword ptr [0x9727ec]
004e1206 lea ecx, [esp + 0x20]
004e120a push ecx
004e120b push esi
004e120c push eax
004e120d lea edx, [esp + 0x4c]
004e1211 push edx
004e1212 mov ecx, 0x9727ec
004e1217 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e121c mov eax, dword ptr [0x9727fc]
004e1221 mov edx, dword ptr [0x9727f8]
004e1227 mov esi, dword ptr [esp + 0x34]
004e122b mov dword ptr [esp + 0x20], esi
004e122f test edx, edx
004e1231 jne 0x4e1237
004e1233 xor ecx, ecx
004e1235 jmp 0x4e1242
004e1237 mov ecx, dword ptr [0x972800]
004e123d sub ecx, edx
004e123f sar ecx, 2
004e1242 mov edi, eax
004e1244 sub edi, edx
004e1246 sar edi, 2
004e1249 cmp edi, ecx
004e124b jae 0x4e1259
004e124d mov dword ptr [eax], esi
004e124f add eax, 4
004e1252 mov dword ptr [0x9727fc], eax
004e1257 jmp 0x4e127f
004e1259 mov esi, eax
004e125b cmp edx, eax
004e125d jbe 0x4e1261
004e125f call ebx
004e1261 mov eax, dword ptr [0x9727ec]
004e1266 lea ecx, [esp + 0x20]
004e126a push ecx
004e126b push esi
004e126c push eax
004e126d lea edx, [esp + 0x9c]
004e1274 push edx
004e1275 mov ecx, 0x9727ec
004e127a call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e127f lea eax, [esp + 0x34]
004e1283 push eax
004e1284 lea ecx, [esp + 0x14]
004e1288 push ecx
004e1289 mov ecx, dword ptr [ebp + 0x18]
004e128c mov ecx, dword ptr [ecx]
004e128e lea edx, [esp + 0xac]
004e1295 push edx
004e1296 lea eax, [esp + 0xb8]
004e129d push eax
004e129e add ecx, 0xc
004e12a1 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e12a6 fld dword ptr [esp + 0x74]
004e12aa inc dword ptr [esp + 0x24]
004e12ae fld st(0)
004e12b0 fst dword ptr [esp + 0x64]
004e12b4 fld dword ptr [esp + 0x6c]
004e12b8 fst dword ptr [esp + 0x50]
004e12bc fld dword ptr [esp + 0x18]
004e12c0 fcom st(3)
004e12c2 fnstsw ax
004e12c4 fstp st(3)
004e12c6 test ah, 0x41
004e12c9 je 0x4e0dfa
004e12cf fstp st(0)
004e12d1 fstp st(0)
004e12d3 fld dword ptr [0x826e58]
004e12d9 fld dword ptr [esp + 0x70]
004e12dd fxch st(1)
004e12df inc dword ptr [esp + 0x30]
004e12e3 fld st(1)
004e12e5 fst dword ptr [esp + 0x60]
004e12e9 fld dword ptr [esp + 0x68]
004e12ed fst dword ptr [esp + 0x4c]
004e12f1 fld dword ptr [esp + 0x14]
004e12f5 fcom st(4)
004e12f7 fnstsw ax
004e12f9 fstp st(4)
004e12fb test ah, 0x41
004e12fe je 0x4e0d86
004e1304 fstp st(4)
004e1306 fstp st(1)
004e1308 fstp st(1)
004e130a fstp st(0)
004e130c jmp 0x4e131a
004e130e fstp st(1)
004e1310 fstp st(0)
004e1312 fstp st(3)
004e1314 fstp st(3)
004e1316 jmp 0x4e12df
004e1318 fstp st(1)
004e131a mov edx, dword ptr [0x9727fc]
004e1320 fstp st(0)
004e1322 sub edx, dword ptr [0x9727f8]
004e1328 sar edx, 2
004e132b test edx, edx
004e132d ja 0x4e1335
004e132f call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e1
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
AutoRecover_004e07e0.cpp(48) : error C3861: 'fabsf': identifier not found
AutoRecover_004e07e0.cpp(49) : error C3861: 'fabsf': identifier not found
AutoRecover_004e07e0.cpp(50) : error C3861: 'fabsf': identifier not found
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: This is a best-effort reconstruction. The disassembly was truncated
// near its end, and no native headers were provided, so the types below are
// minimal local stand-ins. It does not match the original machine code
// instruction for instruction.
#include <stdlib.h>
#include <vector>

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Rect2D  { float x0, y0, x1, y1; };

struct UIntArray;   // G3D::Array<unsigned int>

// Callees use the fixed fn_<addr> naming convention because no headers were provided.
extern "C" Vector3* fn_005ec1e0(Vector3* ret, const Vector3* in);                  // RBX::uvwToObject<2>
extern "C" Vector2* __fastcall fn_005185d0(const Rect2D* self, int, Vector2* ret); // Rect2D::x0y0
extern "C" unsigned fn_00548000(const Vector3* pos, const Vector3* nrm,
                                const Vector2* uv, bool flag);                      // Mesh::allocVertex
extern "C" void __fastcall fn_004dc6a0(UIntArray* self, int, const unsigned* a,
                                       const unsigned* b, const unsigned* c,
                                       const unsigned* d);                          // Array<uint>::append

struct MeshTarget { int pad[3]; UIntArray* indices; };  // INFERRED: array lives at +0xC of *arg

// Tuning constants (values live in .rdata in the original).
// INFERRED: exact values unknown.
static const float kHalf     = 0.5f;
static const float kRandScale = 2.0f / 32767.0f;
static const float kRandBias  = 1.0f;
static const float kRandThr   = 1.0f / 32767.0f;
static const float kStep      = 1.0f;

// Statics from the original (0x97275c, 0x97280c..0x972810, 0x972804..0x972808, 0x9727ec).
static bool  s_randInit = false;
static float s_jx0, s_jy0, s_jx1, s_jy1;
static std::vector<unsigned> s_verts;

extern "C" void fn_004e07e0(const Vector3* uvw, float size, unsigned flags,
                            float bias, MeshTarget** target, unsigned* outQuad)
{
    unsigned face = (flags >> 9) & 7;

    Vector3 obj;
    fn_005ec1e0(&obj, uvw);

    Rect2D r;
    r.x0 = fabsf(obj.x) - size;
    r.y0 = fabsf(obj.y) - size;
    r.x1 = fabsf(obj.z);
    r.y1 = 0.0f;

    float ox = 0.0f, oy = 0.0f, oz = 0.0f;
    switch (face) {
    case 0: {
        Vector2 o;
        fn_005185d0(&r, 0, &o);
        ox = o.x * kHalf;
        oy = o.y * kHalf;
        break;
    }
    case 1: ox = kHalf; oy = kHalf; break;
    case 2: ox = kHalf; oy = kHalf; oz = kHalf; break;
    case 3: ox = kHalf; oy = kHalf; oz = kHalf; break;
    case 4: ox = kHalf; oy = kHalf; oz = kHalf; break;
    default: break;
    }

    float base = oz + bias * kStep;

    float jx, jy, kx, ky;
    if (!s_randInit) {
        jx = (float)rand() * kRandScale - kRandBias;
        jy = (float)rand() * kRandScale - kRandBias;
        kx = (float)rand() * kRandThr > 0.0f ? -jx : jx;
        ky = (float)rand() * kRandThr > 0.0f ? -jy : jy;
        s_jx0 = jx; s_jy0 = jy; s_jx1 = kx; s_jy1 = ky;
        s_randInit = true;
    } else {
        jx = s_jx0; jy = s_jy0; kx = s_jx1; ky = s_jy1;
    }

    if (face == 0) {
        // Single quad: four vertices, append the indices.
        Vector3 p, n;
        Vector2 uv;
        unsigned v[4];

        uv.x = jx; uv.y = jy;
        fn_005ec1e0(&n, &obj);
        p.x = -r.x0; p.y = -r.y0; p.z = oy;
        fn_005ec1e0(&p, &p);
        v[0] = fn_00548000(&p, &n, &uv, true);

        uv.x = kx; uv.y = jy;
        fn_005ec1e0(&n, &obj);
        v[1] = fn_00548000(&p, &n, &uv, true);

        uv.x = kx; uv.y = ky;
        v[2] = fn_00548000(&p, &n, &uv, true);

        uv.x = jx; uv.y = ky;
        v[3] = fn_00548000(&p, &n, &uv, true);

        unsigned extra = 0;
        fn_004dc6a0((*target)->indices, 0, &v[0], &v[1], &v[2], &extra);

        outQuad[0] = v[0];
        outQuad[1] = v[1];
        outQuad[2] = v[2];
        outQuad[3] = extra;
        return;
    }

    // Tiled quads for the other faces.
    // INFERRED: grid walk over [x0..x1] x [y0..y1] with a vertex cache vector.
    r.x0 = -r.x0 * kHalf;
    r.y0 = -r.y0 * kHalf;
    Vector2 o;
    fn_005185d0(&r, 0, &o);
    float du = r.x0 / o.x;
    float dv = r.y0 / o.y;

    s_verts.clear();

    int row = 0;
    for (float y = ox; y < r.y1; y += kStep, ++row) {
        for (float x = oy; x < r.x1; x += kStep) {
            Vector3 p, n, q;
            Vector2 uv;
            unsigned a, b, c, d;

            uv.x = du + x; uv.y = dv;
            q.x = x; q.y = y; q.z = 1.0f;
            fn_005ec1e0(&n, &q);
            fn_005ec1e0(&p, &q);
            a = fn_00548000(&p, &n, &uv, true);
            b = fn_00548000(&p, &n, &uv, true);
            c = fn_00548000(&p, &n, &uv, true);
            d = fn_00548000(&p, &n, &uv, true);

            s_verts.push_back(a);
            s_verts.push_back(b);
            s_verts.push_back(c);
            s_verts.push_back(d);

            fn_004dc6a0((*target)->indices, 0, &a, &b, &c, &d);
        }
    }

    // INFERRED: the disassembly is cut off here; the remainder (writing the
    // result quad to outQuad from the last cached vertices) is assumed.
    if (s_verts.size() >= 4) {
        outQuad[0] = s_verts[s_verts.size() - 4];
        outQuad[1] = s_verts[s_verts.size() - 3];
        outQuad[2] = s_verts[s_verts.size() - 2];
        outQuad[3] = s_verts[s_verts.size() - 1];
    }
}

```
Fix and answer with the full corrected file in one cpp fenced block.