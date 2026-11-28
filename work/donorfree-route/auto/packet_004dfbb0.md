You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004dfbb0 at 0x004dfbb0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004dfbb0 push ebp
004dfbb1 mov ebp, esp
004dfbb3 and esp, 0xfffffff8
004dfbb6 push -1
004dfbb8 push 0x7ca31e
004dfbbd mov eax, dword ptr fs:[0]
004dfbc3 push eax
004dfbc4 mov dword ptr fs:[0], esp
004dfbcb sub esp, 0x188
004dfbd1 mov eax, dword ptr [ebp + 8]
004dfbd4 push ebx
004dfbd5 push esi
004dfbd6 mov esi, dword ptr [ebp + 0x10]
004dfbd9 push edi
004dfbda push eax
004dfbdb lea ecx, [esp + 0x94]
004dfbe2 shr esi, 6
004dfbe5 push ecx
004dfbe6 and esi, 7
004dfbe9 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dfbee fld dword ptr [esp + 0xa0]
004dfbf5 fabs
004dfbf7 mov ebx, 4
004dfbfc fld dword ptr [esp + 0x9c]
004dfc03 add esp, 8
004dfc06 fabs
004dfc08 fld dword ptr [esp + 0x90]
004dfc0f fabs
004dfc11 fld dword ptr [ebp + 0xc]
004dfc14 fsub st(1), st(0)
004dfc16 fsubp st(2)
004dfc18 fstp dword ptr [esp + 0x14]
004dfc1c fstp dword ptr [esp + 0x18]
004dfc20 fstp dword ptr [esp + 0x1c]
004dfc24 fldz
004dfc26 fst dword ptr [esp + 0x28]
004dfc2a fst dword ptr [esp + 0x2c]
004dfc2e fld st(0)
004dfc30 fxch st(1)
004dfc32 fst dword ptr [esp + 0x3c]
004dfc36 cmp esi, ebx
004dfc38 ja 0x4dfcea
004dfc3e jmp dword ptr [esi*4 + 0x4e07c0]
004dfc45 fstp st(0)
004dfc47 lea edx, [esp + 0x4c]
004dfc4b fstp st(0)
004dfc4d push edx
004dfc4e fld dword ptr [0x9413c4]
004dfc54 lea ecx, [esp + 0x18]
004dfc58 fstp dword ptr [esp + 0x3c]
004dfc5c fld dword ptr [0x9413c8]
004dfc62 fstp dword ptr [esp + 0x40]
004dfc66 call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004dfc6b fld dword ptr [eax]
004dfc6d fld dword ptr [0x81c434]
004dfc73 fmul st(1), st(0)
004dfc75 fmul dword ptr [eax + 4]
004dfc78 fxch st(1)
004dfc7a fstp dword ptr [esp + 0x28]
004dfc7e fstp dword ptr [esp + 0x2c]
004dfc82 fld dword ptr [esp + 0x38]
004dfc86 fldz
004dfc88 jmp 0x4dfcea
004dfc8a fld dword ptr [0x81c434]
004dfc90 fstp dword ptr [esp + 0x28]
004dfc94 fld dword ptr [0x826e6c]
004dfc9a fstp dword ptr [esp + 0x2c]
004dfc9e jmp 0x4dfcea
004dfca0 fld dword ptr [0x81c434]
004dfca6 fstp dword ptr [esp + 0x28]
004dfcaa fld dword ptr [0x826e6c]
004dfcb0 fstp dword ptr [esp + 0x2c]
004dfcb4 fld dword ptr [0x826e68]
004dfcba jmp 0x4dfce6
004dfcbc fld dword ptr [0x81c434]
004dfcc2 fst dword ptr [esp + 0x28]
004dfcc6 fstp dword ptr [esp + 0x2c]
004dfcca fld dword ptr [0x826e64]
004dfcd0 jmp 0x4dfce6
004dfcd2 fld dword ptr [0x81c434]
004dfcd8 fst dword ptr [esp + 0x28]
004dfcdc fstp dword ptr [esp + 0x2c]
004dfce0 fld dword ptr [0x826e60]
004dfce6 fstp dword ptr [esp + 0x3c]
004dfcea fld dword ptr [ebp + 0x14]
004dfced mov eax, dword ptr [0x9727e8]
004dfcf2 fmul dword ptr [0x826e44]
004dfcf8 faddp st(2)
004dfcfa fxch st(1)
004dfcfc fstp dword ptr [esp + 0x38]
004dfd00 test al, 1
004dfd02 jne 0x4dfd18
004dfd04 or eax, 1
004dfd07 fst dword ptr [0x9727e0]
004dfd0d fst dword ptr [0x9727e4]
004dfd13 mov dword ptr [0x9727e8], eax
004dfd18 test al, 2
004dfd1a jne 0x4dfd32
004dfd1c or eax, 2
004dfd1f fst dword ptr [0x9727d8]
004dfd25 fstp dword ptr [0x9727dc]
004dfd2b mov dword ptr [0x9727e8], eax
004dfd30 jmp 0x4dfd34
004dfd32 fstp st(0)
004dfd34 cmp byte ptr [0x97275c], 0
004dfd3b fld dword ptr [0x819bac]
004dfd41 jne 0x4e0033
004dfd47 mov edi, dword ptr [0x8027b0] ; MSVCR90!rand
004dfd4d fstp st(0)
004dfd4f call edi
004dfd51 mov dword ptr [esp + 0x10], eax
004dfd55 fild dword ptr [esp + 0x10]
004dfd59 fmul dword ptr [0x826e5c]
004dfd5f fsub dword ptr [0x826e3c]
004dfd65 fstp dword ptr [esp + 0x58]
004dfd69 call edi
004dfd6b mov dword ptr [esp + 0x10], eax
004dfd6f fild dword ptr [esp + 0x10]
004dfd73 fmul dword ptr [0x826e5c]
004dfd79 fsub dword ptr [0x826e3c]
004dfd7f fstp dword ptr [esp + 0x5c]
004dfd83 call edi
004dfd85 mov dword ptr [esp + 0x10], eax
004dfd89 fild dword ptr [esp + 0x10]
004dfd8d fmul dword ptr [0x826e40]
004dfd93 fcomp dword ptr [0x819bac]
004dfd99 fnstsw ax
004dfd9b fld dword ptr [esp + 0x58]
004dfd9f test ah, 0x41
004dfda2 je 0x4dfda6
004dfda4 fchs
004dfda6 fstp dword ptr [esp + 0x4c]
004dfdaa call edi
004dfdac mov dword ptr [esp + 0x10], eax
004dfdb0 fild dword ptr [esp + 0x10]
004dfdb4 fmul dword ptr [0x826e40]
004dfdba fld dword ptr [0x819bac]
004dfdc0 fcom st(1)
004dfdc2 fnstsw ax
004dfdc4 fstp st(1)
004dfdc6 fld dword ptr [esp + 0x5c]
004dfdca fld st(0)
004dfdcc test ah, 5
004dfdcf jnp 0x4dfdd3
004dfdd1 fchs
004dfdd3 fld dword ptr [esp + 0x58]
004dfdd7 fst dword ptr [0x9727e0]
004dfddd fxch st(2)
004dfddf fst dword ptr [0x9727e4]
004dfde5 fld dword ptr [esp + 0x4c]
004dfde9 fst dword ptr [0x9727d8]
004dfdef fxch st(2)
004dfdf1 fst dword ptr [0x9727dc]
004dfdf7 fxch st(1)
004dfdf9 fxch st(2)
004dfdfb fxch st(1)
004dfdfd xor edi, edi
004dfdff cmp esi, edi
004dfe01 jne 0x4e0058
004dfe07 fstp st(4)
004dfe09 lea eax, [esp + 0x90]
004dfe10 fxch st(2)
004dfe12 push eax
004dfe13 fst dword ptr [esp + 0x94]
004dfe1a lea ecx, [esp + 0x88]
004dfe21 fxch st(1)
004dfe23 push ecx
004dfe24 fst dword ptr [esp + 0x9c]
004dfe2b fld1
004dfe2d fst dword ptr [esp + 0xa0]
004dfe34 fst dword ptr [esp + 0x5c]
004dfe38 fst dword ptr [esp + 0xc8]
004dfe3f fstp dword ptr [esp + 0xd4]
004dfe46 fxch st(1)
004dfe48 fstp dword ptr [esp + 0x54]
004dfe4c fxch st(2)
004dfe4e fst dword ptr [esp + 0x58]
004dfe52 fstp dword ptr [esp + 0xd0]
004dfe59 fst dword ptr [esp + 0xc0]
004dfe60 fstp dword ptr [esp + 0xcc]
004dfe67 fstp dword ptr [esp + 0xc4]
004dfe6e call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dfe73 fld dword ptr [esp + 0x1c]
004dfe77 lea edx, [esp + 0x48]
004dfe7b fchs
004dfe7d push edx
004dfe7e fstp dword ptr [esp + 0x4c]
004dfe82 lea eax, [esp + 0x84]
004dfe89 fld dword ptr [esp + 0x24]
004dfe8d push eax
004dfe8e fchs
004dfe90 fstp dword ptr [esp + 0x54]
004dfe94 fld dword ptr [esp + 0x2c]
004dfe98 fstp dword ptr [esp + 0x58]
004dfe9c call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dfea1 push 1
004dfea3 lea ecx, [esp + 0x4c]
004dfea7 push ecx
004dfea8 lea edx, [esp + 0x9c]
004dfeaf push edx
004dfeb0 lea eax, [esp + 0x94]
004dfeb7 push eax
004dfeb8 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004dfebd lea ecx, [esp + 0xd8]
004dfec4 push ecx
004dfec5 lea edx, [esp + 0xa8]
004dfecc mov esi, eax
004dfece push edx
004dfecf mov dword ptr [esp + 0x4c], esi
004dfed3 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dfed8 fld dword ptr [esp + 0x3c]
004dfedc fstp dword ptr [esp + 0x68]
004dfee0 lea eax, [esp + 0x68]
004dfee4 fld dword ptr [esp + 0x40]
004dfee8 push eax
004dfee9 fchs
004dfeeb lea ecx, [esp + 0xa4]
004dfef2 fstp dword ptr [esp + 0x70]
004dfef6 push ecx
004dfef7 fld dword ptr [esp + 0x4c]
004dfefb fstp dword ptr [esp + 0x78]
004dfeff call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dff04 push 1
004dff06 lea edx, [esp + 0x6c]
004dff0a push edx
004dff0b lea eax, [esp + 0xbc]
004dff12 push eax
004dff13 lea ecx, [esp + 0xb4]
004dff1a push ecx
004dff1b call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004dff20 add esp, 0x40
004dff23 mov edi, eax
004dff25 lea edx, [esp + 0xc4]
004dff2c push edx
004dff2d lea eax, [esp + 0x88]
004dff34 push eax
004dff35 mov dword ptr [esp + 0x3c], edi
004dff39 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dff3e fld dword ptr [esp + 0x1c]
004dff42 fstp dword ptr [esp + 0x48]
004dff46 fld dword ptr [esp + 0x20]
004dff4a lea ecx, [esp + 0x48]
004dff4e fstp dword ptr [esp + 0x4c]
004dff52 push ecx
004dff53 fld dword ptr [esp + 0x28]
004dff57 lea edx, [esp + 0x84]
004dff5e push edx
004dff5f fstp dword ptr [esp + 0x58]
004dff63 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dff68 push 1
004dff6a lea eax, [esp + 0x4c]
004dff6e push eax
004dff6f lea ecx, [esp + 0x9c]
004dff76 push ecx
004dff77 lea edx, [esp + 0x94]
004dff7e push edx
004dff7f call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004dff84 mov ebx, eax
004dff86 lea eax, [esp + 0x6c]
004dff8a push eax
004dff8b lea ecx, [esp + 0xa8]
004dff92 push ecx
004dff93 mov dword ptr [esp + 0x38], ebx
004dff97 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dff9c fld dword ptr [esp + 0x3c]
004dffa0 fchs
004dffa2 lea edx, [esp + 0x68]
004dffa6 fstp dword ptr [esp + 0x68]
004dffaa push edx
004dffab fld dword ptr [esp + 0x44]
004dffaf lea eax, [esp + 0xa4]
004dffb6 fstp dword ptr [esp + 0x70]
004dffba push eax
004dffbb fld dword ptr [esp + 0x4c]
004dffbf fstp dword ptr [esp + 0x78]
004dffc3 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004dffc8 push 1
004dffca lea ecx, [esp + 0x6c]
004dffce push ecx
004dffcf lea edx, [esp + 0xbc]
004dffd6 push edx
004dffd7 lea eax, [esp + 0xb4]
004dffde push eax
004dffdf call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004dffe4 add esp, 0x40
004dffe7 lea ecx, [esp + 0x30]
004dffeb push ecx
004dffec lea edx, [esp + 0x14]
004dfff0 push edx
004dfff1 mov edx, dword ptr [ebp + 0x18]
004dfff4 mov dword ptr [esp + 0x38], eax
004dfff8 lea eax, [esp + 0x3c]
004dfffc push eax
004dfffd lea ecx, [esp + 0x30]
004e0001 push ecx
004e0002 mov ecx, dword ptr [edx]
004e0004 add ecx, 0xc
004e0007 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e000c mov eax, dword ptr [ebp + 0x1c]
004e000f mov ecx, dword ptr [esp + 0x30]
004e0013 mov dword ptr [eax], esi
004e0015 mov dword ptr [eax + 4], edi
004e0018 mov dword ptr [eax + 8], ebx
004e001b mov dword ptr [eax + 0xc], ecx
004e001e mov ecx, dword ptr [esp + 0x194]
004e0025 mov dword ptr fs:[0], ecx
004e002c pop edi
004e002d pop esi
004e002e pop ebx
004e002f mov esp, ebp
004e0031 pop ebp
004e0032 ret
004e0033 fld dword ptr [0x9727e0]
004e0039 fst dword ptr [esp + 0x58]
004e003d fld dword ptr [0x9727e4]
004e0043 fst dword ptr [esp + 0x5c]
004e0047 fld dword ptr [0x9727d8]
004e004d fld dword ptr [0x9727dc]
004e0053 jmp 0x4dfdfd
004e0058 fld dword ptr [esp + 0x14]
004e005c lea edx, [esp + 0x4c]
004e0060 fchs
004e0062 push edx
004e0063 fstp dword ptr [esp + 0x64]
004e0067 lea ecx, [esp + 0x18]
004e006b fxch st(1)
004e006d fsubrp st(3)
004e006f fsubrp st(1)
004e0071 fxch st(1)
004e0073 fmul st(2)
004e0075 fstp dword ptr [esp + 0x14]
004e0079 fmulp st(1)
004e007b fstp dword ptr [esp + 0x38]
004e007f call 0x5185d0 ; ?x0y0@Rect2D@G3D@@QBE?AVVector2@2@XZ
004e0084 fld dword ptr [esp + 0x10]
004e0088 mov dword ptr [esp + 0x30], edi
004e008c fdiv dword ptr [eax]
004e008e fstp dword ptr [esp + 0xb0]
004e0095 fld dword ptr [esp + 0x34]
004e0099 fdiv dword ptr [eax + 4]
004e009c fstp dword ptr [esp + 0xb4]
004e00a3 fld dword ptr [esp + 0x58]
004e00a7 fstp dword ptr [esp + 0x4c]
004e00ab test byte ptr [0x9727e8], bl
004e00b1 jne 0x4e00e2
004e00b3 or dword ptr [0x9727e8], ebx
004e00b9 mov ecx, 0x9727c0
004e00be mov dword ptr [esp + 0x19c], edi
004e00c5 call 0x4293d0 ; ??0?$vector@PBVtrackable@signals@boost@@V?$allocator@PBVtrackable@signals@boost@@@std@@@st
004e00ca push 0x7fc490
004e00cf call 0x6a17af ; _atexit
004e00d4 add esp, 4
004e00d7 mov dword ptr [esp + 0x19c], 0xffffffff
004e00e2 mov ecx, dword ptr [0x9727d0]
004e00e8 mov eax, dword ptr [0x9727cc]
004e00ed mov ebx, ecx
004e00ef cmp eax, ecx
004e00f1 jbe 0x4e0104
004e00f3 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e00f9 mov ecx, dword ptr [0x9727d0]
004e00ff mov eax, dword ptr [0x9727cc]
004e0104 mov esi, dword ptr [0x9727c0]
004e010a mov edi, eax
004e010c cmp eax, ecx
004e010e jbe 0x4e0116
004e0110 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e0116 mov eax, dword ptr [0x9727c0]
004e011b push ebx
004e011c push esi
004e011d push edi
004e011e push eax
004e011f lea ecx, [esp + 0xac]
004e0126 push ecx
004e0127 mov ecx, 0x9727c0
004e012c call 0x445dc0 ; ?erase@?$vector@PAVLDrawItem@LDraw2Lua@RBX@@V?$allocator@PAVLDrawItem@LDraw2Lua@RBX@@@std@
004e0131 fld dword ptr [esp + 0x14]
004e0135 fld dword ptr [esp + 0x60]
004e0139 fcom st(1)
004e013b fnstsw ax
004e013d test ah, 5
004e0140 jp 0x4e06e8
004e0146 fld dword ptr [0x826e58]
004e014c fld dword ptr [esp + 0x18]
004e0150 fld dword ptr [esp + 0x4c]
004e0154 jmp 0x4e015e
004e0156 fxch st(3)
004e0158 fxch st(4)
004e015a fxch st(1)
004e015c fxch st(3)
004e015e fld dword ptr [esp + 0x28]
004e0162 fadd st(4)
004e0164 fst dword ptr [esp + 0x10]
004e0168 fcomp st(5)
004e016a fnstsw ax
004e016c fstp st(4)
004e016e test ah, 0x41
004e0171 lea eax, [esp + 0x14]
004e0175 je 0x4e017b
004e0177 lea eax, [esp + 0x10]
004e017b fld dword ptr [eax]
004e017d mov dword ptr [esp + 0x24], 0
004e0185 fst dword ptr [esp + 0x70]
004e0189 fld dword ptr [esp + 0xb0]
004e0190 fadd st(5)
004e0192 fstp dword ptr [esp + 0x68]
004e0196 fld st(1)
004e0198 fchs
004e019a fst dword ptr [esp + 0x64]
004e019e fld dword ptr [esp + 0x5c]
004e01a2 fst dword ptr [esp + 0x50]
004e01a6 fxch st(1)
004e01a8 fcom st(3)
004e01aa fnstsw ax
004e01ac test ah, 5
004e01af jp 0x4e06de
004e01b5 fxch st(2)
004e01b7 fsubrp st(5)
004e01b9 fxch st(4)
004e01bb fmul dword ptr [0x826e54]
004e01c1 fstp dword ptr [esp + 0xa8]
004e01c8 jmp 0x4e01e0
004e01ca fld dword ptr [0x826e58]
004e01d0 fld dword ptr [esp + 0x4c]
004e01d4 fxch st(4)
004e01d6 fxch st(2)
004e01d8 fxch st(3)
004e01da fxch st(1)
004e01dc fxch st(2)
004e01de fxch st(1)
004e01e0 fld dword ptr [esp + 0x2c]
004e01e4 fadd st(1)
004e01e6 fst dword ptr [esp + 0x10]
004e01ea fcomp st(2)
004e01ec fnstsw ax
004e01ee fstp st(1)
004e01f0 test ah, 0x41
004e01f3 lea eax, [esp + 0x18]
004e01f7 je 0x4e01fd
004e01f9 lea eax, [esp + 0x10]
004e01fd fld dword ptr [eax]
004e01ff lea edx, [esp + 0x100]
004e0206 fst dword ptr [esp + 0x74]
004e020a push edx
004e020b fld dword ptr [esp + 0xb8]
004e0212 lea eax, [esp + 0x14c]
004e0219 fadd st(4)
004e021b push eax
004e021c fstp dword ptr [esp + 0x74]
004e0220 fld dword ptr [esp + 0x40]
004e0224 fld st(0)
004e0226 fadd st(4)
004e0228 fst dword ptr [esp + 0xd8]
004e022f fxch st(2)
004e0231 fsubrp st(3)
004e0233 fxch st(2)
004e0235 fmul dword ptr [0x826e50]
004e023b fld dword ptr [esp + 0x44]
004e023f fadd st(1), st(0)
004e0241 fxch st(1)
004e0243 fst dword ptr [esp + 0xdc]
004e024a fxch st(3)
004e024c fsubrp st(4)
004e024e fxch st(3)
004e0250 fadd dword ptr [esp + 0xb0]
004e0257 fst dword ptr [esp + 0xe0]
004e025e fstp dword ptr [esp + 0xe8]
004e0265 fxch st(1)
004e0267 fstp dword ptr [esp + 0xe4]
004e026e fxch st(1)
004e0270 fst dword ptr [esp + 0xec]
004e0277 fstp dword ptr [esp + 0xa8]
004e027e fstp dword ptr [esp + 0xa4]
004e0285 fxch st(1)
004e0287 fstp dword ptr [esp + 0x108]
004e028e fstp dword ptr [esp + 0x10c]
004e0295 fld1
004e0297 fstp dword ptr [esp + 0x110]
004e029e call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e02a3 fld dword ptr [esp + 0x68]
004e02a7 fstp dword ptr [esp + 0x114]
004e02ae lea ecx, [esp + 0x114]
004e02b5 fld dword ptr [esp + 0x6c]
004e02b9 push ecx
004e02ba fstp dword ptr [esp + 0x11c]
004e02c1 lea edx, [esp + 0x13c]
004e02c8 fld dword ptr [esp + 0x28]
004e02cc push edx
004e02cd fstp dword ptr [esp + 0x124]
004e02d4 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e02d9 push 1
004e02db lea eax, [esp + 0xe4]
004e02e2 push eax
004e02e3 lea ecx, [esp + 0x160]
004e02ea push ecx
004e02eb lea edx, [esp + 0x14c]
004e02f2 push edx
004e02f3 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e02f8 fld dword ptr [esp + 0x88]
004e02ff fstp dword ptr [esp + 0x144]
004e0306 mov esi, eax
004e0308 fld dword ptr [esp + 0x70]
004e030c lea eax, [esp + 0x144]
004e0313 fstp dword ptr [esp + 0x148]
004e031a push eax
004e031b fld1
004e031d lea ecx, [esp + 0x19c]
004e0324 push ecx
004e0325 fstp dword ptr [esp + 0x154]
004e032c mov dword ptr [esp + 0xd4], esi
004e0333 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0338 fld dword ptr [esp + 0x98]
004e033f fstp dword ptr [esp + 0x110]
004e0346 lea edx, [esp + 0x110]
004e034d fld dword ptr [esp + 0x8c]
004e0354 push edx
004e0355 fstp dword ptr [esp + 0x118]
004e035c lea eax, [esp + 0x18c]
004e0363 fld dword ptr [esp + 0x48]
004e0367 push eax
004e0368 fstp dword ptr [esp + 0x120]
004e036f call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0374 push 1
004e0376 lea ecx, [esp + 0x10c]
004e037d push ecx
004e037e lea edx, [esp + 0x1b0]
004e0385 push edx
004e0386 lea eax, [esp + 0x19c]
004e038d push eax
004e038e call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e0393 fld dword ptr [esp + 0xa8]
004e039a fstp dword ptr [esp + 0x158]
004e03a1 add esp, 0x40
004e03a4 fld dword ptr [esp + 0x6c]
004e03a8 lea ecx, [esp + 0x118]
004e03af fstp dword ptr [esp + 0x11c]
004e03b6 push ecx
004e03b7 fld1
004e03b9 lea edx, [esp + 0x140]
004e03c0 mov edi, eax
004e03c2 fstp dword ptr [esp + 0x124]
004e03c9 push edx
004e03ca mov dword ptr [esp + 0xac], edi
004e03d1 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e03d6 fld dword ptr [esp + 0x78]
004e03da fstp dword ptr [esp + 0xfc]
004e03e1 lea eax, [esp + 0xfc]
004e03e8 fld dword ptr [esp + 0x7c]
004e03ec push eax
004e03ed fstp dword ptr [esp + 0x104]
004e03f4 lea ecx, [esp + 0x160]
004e03fb fld dword ptr [esp + 0x28]
004e03ff push ecx
004e0400 fstp dword ptr [esp + 0x10c]
004e0407 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e040c push 1
004e040e lea edx, [esp + 0xf4]
004e0415 push edx
004e0416 lea eax, [esp + 0x154]
004e041d push eax
004e041e lea ecx, [esp + 0x170]
004e0425 push ecx
004e0426 call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e042b fld dword ptr [esp + 0x6c]
004e042f fstp dword ptr [esp + 0x98]
004e0436 lea edx, [esp + 0x98]
004e043d fld dword ptr [esp + 0x8c]
004e0444 mov dword ptr [esp + 0x30], eax
004e0448 fstp dword ptr [esp + 0x9c]
004e044f push edx
004e0450 fld1
004e0452 lea eax, [esp + 0x190]
004e0459 push eax
004e045a fstp dword ptr [esp + 0xa8]
004e0461 call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e0466 fld dword ptr [esp + 0x88]
004e046d fstp dword ptr [esp + 0xac]
004e0474 lea ecx, [esp + 0xac]
004e047b fld dword ptr [esp + 0x9c]
004e0482 push ecx
004e0483 fstp dword ptr [esp + 0xb4]
004e048a lea edx, [esp + 0x1b0]
004e0491 fld dword ptr [esp + 0x48]
004e0495 push edx
004e0496 fstp dword ptr [esp + 0xbc]
004e049d call 0x6784d0 ; ??$uvwToObject@$01@RBX@@YA?AVVector3@G3D@@ABV12@@Z
004e04a2 push 1
004e04a4 lea eax, [esp + 0xd0]
004e04ab push eax
004e04ac lea ecx, [esp + 0x1a4]
004e04b3 push ecx
004e04b4 lea edx, [esp + 0x1c0]
004e04bb push edx
004e04bc call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e04c1 mov ecx, dword ptr [0x9727cc]
004e04c7 add esp, 0x40
004e04ca mov dword ptr [esp + 0x34], eax
004e04ce mov dword ptr [esp + 0x20], esi
004e04d2 test ecx, ecx
004e04d4 jne 0x4e04da
004e04d6 xor edx, edx
004e04d8 jmp 0x4e04e5
004e04da mov edx, dword ptr [0x9727d4]
004e04e0 sub edx, ecx
004e04e2 sar edx, 2
004e04e5 mov eax, dword ptr [0x9727d0]
004e04ea mov ebx, eax
004e04ec sub ebx, ecx
004e04ee sar ebx, 2
004e04f1 cmp ebx, edx
004e04f3 mov ebx, dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e04f9 jae 0x4e0507
004e04fb mov dword ptr [eax], esi
004e04fd add eax, 4
004e0500 mov dword ptr [0x9727d0], eax
004e0505 jmp 0x4e0532
004e0507 mov esi, eax
004e0509 cmp ecx, eax
004e050b jbe 0x4e050f
004e050d call ebx
004e050f mov eax, dword ptr [0x9727c0]
004e0514 lea ecx, [esp + 0x20]
004e0518 push ecx
004e0519 push esi
004e051a push eax
004e051b lea edx, [esp + 0xd0]
004e0522 push edx
004e0523 mov ecx, 0x9727c0
004e0528 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e052d mov eax, dword ptr [0x9727d0]
004e0532 mov edx, dword ptr [0x9727cc]
004e0538 mov dword ptr [esp + 0x20], edi
004e053c test edx, edx
004e053e jne 0x4e0544
004e0540 xor ecx, ecx
004e0542 jmp 0x4e054f
004e0544 mov ecx, dword ptr [0x9727d4]
004e054a sub ecx, edx
004e054c sar ecx, 2
004e054f mov esi, eax
004e0551 sub esi, edx
004e0553 sar esi, 2
004e0556 cmp esi, ecx
004e0558 jae 0x4e0566
004e055a mov dword ptr [eax], edi
004e055c add eax, 4
004e055f mov dword ptr [0x9727d0], eax
004e0564 jmp 0x4e0591
004e0566 mov esi, eax
004e0568 cmp edx, eax
004e056a jbe 0x4e056e
004e056c call ebx
004e056e mov eax, dword ptr [0x9727c0]
004e0573 lea ecx, [esp + 0x20]
004e0577 push ecx
004e0578 push esi
004e0579 push eax
004e057a lea edx, [esp + 0xc4]
004e0581 push edx
004e0582 mov ecx, 0x9727c0
004e0587 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e058c mov eax, dword ptr [0x9727d0]
004e0591 mov edx, dword ptr [0x9727cc]
004e0597 mov esi, dword ptr [esp + 0x10]
004e059b mov dword ptr [esp + 0x20], esi
004e059f test edx, edx
004e05a1 jne 0x4e05a7
004e05a3 xor ecx, ecx
004e05a5 jmp 0x4e05b2
004e05a7 mov ecx, dword ptr [0x9727d4]
004e05ad sub ecx, edx
004e05af sar ecx, 2
004e05b2 mov edi, eax
004e05b4 sub edi, edx
004e05b6 sar edi, 2
004e05b9 cmp edi, ecx
004e05bb jae 0x4e05c9
004e05bd mov dword ptr [eax], esi
004e05bf add eax, 4
004e05c2 mov dword ptr [0x9727d0], eax
004e05c7 jmp 0x4e05f1
004e05c9 mov esi, eax
004e05cb cmp edx, eax
004e05cd jbe 0x4e05d1
004e05cf call ebx
004e05d1 mov eax, dword ptr [0x9727c0]
004e05d6 lea ecx, [esp + 0x20]
004e05da push ecx
004e05db push esi
004e05dc push eax
004e05dd lea edx, [esp + 0x4c]
004e05e1 push edx
004e05e2 mov ecx, 0x9727c0
004e05e7 call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e05ec mov eax, dword ptr [0x9727d0]
004e05f1 mov edx, dword ptr [0x9727cc]
004e05f7 mov esi, dword ptr [esp + 0x34]
004e05fb mov dword ptr [esp + 0x20], esi
004e05ff test edx, edx
004e0601 jne 0x4e0607
004e0603 xor ecx, ecx
004e0605 jmp 0x4e0612
004e0607 mov ecx, dword ptr [0x9727d4]
004e060d sub ecx, edx
004e060f sar ecx, 2
004e0612 mov edi, eax
004e0614 sub edi, edx
004e0616 sar edi, 2
004e0619 cmp edi, ecx
004e061b jae 0x4e0629
004e061d mov dword ptr [eax], esi
004e061f add eax, 4
004e0622 mov dword ptr [0x9727d0], eax
004e0627 jmp 0x4e064f
004e0629 mov esi, eax
004e062b cmp edx, eax
004e062d jbe 0x4e0631
004e062f call ebx
004e0631 mov eax, dword ptr [0x9727c0]
004e0636 lea ecx, [esp + 0x20]
004e063a push ecx
004e063b push esi
004e063c push eax
004e063d lea edx, [esp + 0x9c]
004e0644 push edx
004e0645 mov ecx, 0x9727c0
004e064a call 0x4c7c60 ; ?insert@?$vector@PAV?$Listener@VServiceProvider@RBX@@UServiceRemoving@2@@RBX@@V?$allocator
004e064f lea eax, [esp + 0x34]
004e0653 push eax
004e0654 lea ecx, [esp + 0x14]
004e0658 push ecx
004e0659 mov ecx, dword ptr [ebp + 0x18]
004e065c mov ecx, dword ptr [ecx]
004e065e lea edx, [esp + 0xac]
004e0665 push edx
004e0666 lea eax, [esp + 0xb8]
004e066d push eax
004e066e add ecx, 0xc
004e0671 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e0676 fld dword ptr [esp + 0x74]
004e067a inc dword ptr [esp + 0x24]
004e067e fld st(0)
004e0680 fst dword ptr [esp + 0x64]
004e0684 fld dword ptr [esp + 0x6c]
004e0688 fst dword ptr [esp + 0x50]
004e068c fld dword ptr [esp + 0x18]
004e0690 fcom st(3)
004e0692 fnstsw ax
004e0694 fstp st(3)
004e0696 test ah, 0x41
004e0699 je 0x4e01ca
004e069f fstp st(0)
004e06a1 fstp st(0)
004e06a3 fld dword ptr [0x826e58]
004e06a9 fld dword ptr [esp + 0x70]
004e06ad fxch st(1)
004e06af inc dword ptr [esp + 0x30]
004e06b3 fld st(1)
004e06b5 fst dword ptr [esp + 0x60]
004e06b9 fld dword ptr [esp + 0x68]
004e06bd fst dword ptr [esp + 0x4c]
004e06c1 fld dword ptr [esp + 0x14]
004e06c5 fcom st(4)
004e06c7 fnstsw ax
004e06c9 fstp st(4)
004e06cb test ah, 0x41
004e06ce je 0x4e0156
004e06d4 fstp st(4)
004e06d6 fstp st(1)
004e06d8 fstp st(1)
004e06da fstp st(0)
004e06dc jmp 0x4e06ea
004e06de fstp st(1)
004e06e0 fstp st(0)
004e06e2 fstp st(3)
004e06e4 fstp st(3)
004e06e6 jmp 0x4e06af
004e06e8 fstp st(1)
004e06ea mov edx, dword ptr [0x9727d0]
004e06f0 fstp st(0)
004e06f2 sub edx, dword ptr [0x9727cc]
004e06f8 sar edx, 2
004e06fb test edx, edx
004e06fd ja 0x4e0705
004e06ff call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004e0
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

