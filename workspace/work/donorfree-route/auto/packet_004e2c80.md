You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004e2c80 at 0x004e2c80   (demangled: ?)
Target ABI from its own code: __thiscall, 3 stack argument dword(s) (ret 12). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004e2c80 push -1
004e2c82 push 0x7ca3a9
004e2c87 mov eax, dword ptr fs:[0]
004e2c8d push eax
004e2c8e mov dword ptr fs:[0], esp
004e2c95 sub esp, 0xdc
004e2c9b push esi
004e2c9c push edi
004e2c9d push 0x28
004e2c9f mov edi, ecx
004e2ca1 call 0x6a0920 ; func_006a0920
004e2ca6 add esp, 4
004e2ca9 mov dword ptr [esp + 0xc], eax
004e2cad mov dword ptr [esp + 0xec], 0
004e2cb8 test eax, eax
004e2cba je 0x4e2cc7
004e2cbc push 5
004e2cbe mov ecx, eax
004e2cc0 call 0x4dd2e0 ; ??0Level@Mesh@RenderBase@RBX@@QAE@W4Primitive@RenderDevice@G3D@@@Z
004e2cc5 jmp 0x4e2cc9
004e2cc7 xor eax, eax
004e2cc9 xor esi, esi
004e2ccb mov dword ptr [esp + 8], esi
004e2ccf test eax, eax
004e2cd1 je 0x4e2ce5
004e2cd3 mov dword ptr [esp + 8], eax
004e2cd7 add eax, 4
004e2cda push eax
004e2cdb call dword ptr [0x8021b0] ; KERNEL32!InterlockedIncrement
004e2ce1 mov esi, dword ptr [esp + 8]
004e2ce5 lea eax, [esp + 8]
004e2ce9 push eax
004e2cea lea ecx, [edi + 0xc]
004e2ced mov dword ptr [esp + 0xf0], 1
004e2cf8 call 0x4dcbb0 ; ?append@?$Array@V?$ReferenceCountedPointer@VLevel@Mesh@RenderBase@RBX@@@G3D@@@G3D@@QAEXABV
004e2cfd mov eax, dword ptr [esp + 0xf4]
004e2d04 fld dword ptr [eax]
004e2d06 lea ecx, [esp + 0xfc]
004e2d0d fld dword ptr [0x819bac]
004e2d13 fmul st(1), st(0)
004e2d15 fld dword ptr [eax + 4]
004e2d18 fmul st(1)
004e2d1a fld dword ptr [eax + 8]
004e2d1d fmulp st(2)
004e2d1f fxch st(2)
004e2d21 fstp dword ptr [esp + 0x70]
004e2d25 fxch st(1)
004e2d27 fstp dword ptr [esp + 0x74]
004e2d2b fstp dword ptr [esp + 0x78]
004e2d2f call 0x5b5c90 ; ?getClosestPaletteIndex@BrickColor@RBX@@QBEIXZ
004e2d34 mov dword ptr [esp + 0xc], eax
004e2d38 fild dword ptr [esp + 0xc]
004e2d3c test eax, eax
004e2d3e jge 0x4e2d46
004e2d40 fadd dword ptr [0x819778]
004e2d46 mov eax, dword ptr [esp + 0xf8]
004e2d4d fst dword ptr [esp + 0xc]
004e2d51 lea ecx, [esp + 0x84]
004e2d58 push ecx
004e2d59 lea edx, [esp + 0xc]
004e2d5d push edx
004e2d5e push ecx
004e2d5f fstp dword ptr [esp]
004e2d62 push eax
004e2d63 fld dword ptr [0x972758]
004e2d69 push ecx
004e2d6a lea ecx, [esp + 0x84]
004e2d71 fstp dword ptr [esp]
004e2d74 push ecx
004e2d75 call 0x4de360 ; func_004de360
004e2d7a fld dword ptr [esp + 0x24]
004e2d7e add esp, 0x18
004e2d81 lea edx, [esp + 0x94]
004e2d88 push edx
004e2d89 lea eax, [esp + 0xc]
004e2d8d push eax
004e2d8e push ecx
004e2d8f mov ecx, dword ptr [esp + 0x104]
004e2d96 fstp dword ptr [esp]
004e2d99 fld dword ptr [0x972758]
004e2d9f push ecx
004e2da0 push ecx
004e2da1 lea edx, [esp + 0x84]
004e2da8 fstp dword ptr [esp]
004e2dab push edx
004e2dac call 0x4def80 ; func_004def80
004e2db1 fld dword ptr [esp + 0x24]
004e2db5 mov edx, dword ptr [esp + 0x110]
004e2dbc add esp, 0x18
004e2dbf lea eax, [esp + 0xa4]
004e2dc6 push eax
004e2dc7 lea ecx, [esp + 0xc]
004e2dcb push ecx
004e2dcc push ecx
004e2dcd fstp dword ptr [esp]
004e2dd0 push edx
004e2dd1 fld dword ptr [0x972758]
004e2dd7 push ecx
004e2dd8 lea eax, [esp + 0x84]
004e2ddf fstp dword ptr [esp]
004e2de2 push eax
004e2de3 call 0x4dfbb0 ; func_004dfbb0
004e2de8 fld dword ptr [esp + 0x24]
004e2dec mov eax, dword ptr [esp + 0x110]
004e2df3 add esp, 0x18
004e2df6 lea ecx, [esp + 0xb4]
004e2dfd push ecx
004e2dfe lea edx, [esp + 0xc]
004e2e02 push edx
004e2e03 push ecx
004e2e04 fstp dword ptr [esp]
004e2e07 push eax
004e2e08 fld dword ptr [0x972758]
004e2e0e push ecx
004e2e0f lea ecx, [esp + 0x84]
004e2e16 fstp dword ptr [esp]
004e2e19 push ecx
004e2e1a call 0x4e07e0 ; func_004e07e0
004e2e1f fld dword ptr [esp + 0x24]
004e2e23 add esp, 0x18
004e2e26 lea edx, [esp + 0xc4]
004e2e2d push edx
004e2e2e lea eax, [esp + 0xc]
004e2e32 push eax
004e2e33 push ecx
004e2e34 mov ecx, dword ptr [esp + 0x104]
004e2e3b fstp dword ptr [esp]
004e2e3e fld dword ptr [0x972758]
004e2e44 push ecx
004e2e45 push ecx
004e2e46 lea edx, [esp + 0x84]
004e2e4d fstp dword ptr [esp]
004e2e50 push edx
004e2e51 call 0x4e1410 ; func_004e1410
004e2e56 add esp, 0x18
004e2e59 lea eax, [esp + 0xd4]
004e2e60 fld dword ptr [esp + 0xc]
004e2e64 mov edx, dword ptr [esp + 0xf8]
004e2e6b push eax
004e2e6c lea ecx, [esp + 0xc]
004e2e70 push ecx
004e2e71 push ecx
004e2e72 fstp dword ptr [esp]
004e2e75 push edx
004e2e76 fld dword ptr [0x972758]
004e2e7c push ecx
004e2e7d lea eax, [esp + 0x84]
004e2e84 fstp dword ptr [esp]
004e2e87 push eax
004e2e88 call 0x4e2040 ; func_004e2040
004e2e8d fldz
004e2e8f fcomp dword ptr [0x972758]
004e2e95 add esp, 0x18
004e2e98 fnstsw ax
004e2e9a test ah, 5
004e2e9d jp 0x4e3501
004e2ea3 fld dword ptr [0x9413c8]
004e2ea9 xor edi, edi
004e2eab fstp dword ptr [esp + 0x80]
004e2eb2 fld dword ptr [esp + 0xc]
004e2eb6 fmul dword ptr [0x826e44]
004e2ebc fadd dword ptr [0x9413c4]
004e2ec2 fstp dword ptr [esp + 0x7c]
004e2ec6 jmp 0x4e2ed0
004e2ec8 lea esp, [esp]
004e2ecf nop
004e2ed0 mov eax, dword ptr [esp + edi + 0x84]
004e2ed7 mov ecx, dword ptr [0x9738fc]
004e2edd mov edx, dword ptr [0x9738f0]
004e2ee3 lea eax, [eax + eax*2]
004e2ee6 add eax, eax
004e2ee8 add eax, eax
004e2eea add ecx, eax
004e2eec add eax, edx
004e2eee push 1
004e2ef0 lea edx, [esp + 0x80]
004e2ef7 push edx
004e2ef8 push ecx
004e2ef9 push eax
004e2efa call 0x548000 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIABVVector3@G3D@@0ABVVector2@5@_N@Z
004e2eff mov dword ptr [esp + edi + 0x20], eax
004e2f03 add edi, 4
004e2f06 add esp, 0x10
004e2f09 cmp edi, 0x60
004e2f0c jl 0x4e2ed0
004e2f0e push ebx
004e2f0f push ebp
004e2f10 lea eax, [esp + 0x34]
004e2f14 push eax
004e2f15 lea ecx, [esp + 0x2c]
004e2f19 push ecx
004e2f1a lea edx, [esp + 0x28]
004e2f1e push edx
004e2f1f lea eax, [esp + 0x30]
004e2f23 add esi, 0xc
004e2f26 push eax
004e2f27 mov ecx, esi
004e2f29 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2f2e lea ecx, [esp + 0x30]
004e2f32 push ecx
004e2f33 lea edx, [esp + 0x38]
004e2f37 push edx
004e2f38 lea eax, [esp + 0x48]
004e2f3c push eax
004e2f3d lea ecx, [esp + 0x50]
004e2f41 push ecx
004e2f42 mov ecx, esi
004e2f44 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2f49 lea edx, [esp + 0x50]
004e2f4d push edx
004e2f4e lea eax, [esp + 0x58]
004e2f52 push eax
004e2f53 lea ecx, [esp + 0x34]
004e2f57 push ecx
004e2f58 lea edx, [esp + 0x3c]
004e2f5c push edx
004e2f5d mov ecx, esi
004e2f5f call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2f64 lea eax, [esp + 0x70]
004e2f68 push eax
004e2f69 lea ecx, [esp + 0x78]
004e2f6d push ecx
004e2f6e lea edx, [esp + 0x30]
004e2f72 push edx
004e2f73 lea eax, [esp + 0x38]
004e2f77 push eax
004e2f78 mov ecx, esi
004e2f7a call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2f7f lea ecx, [esp + 0x24]
004e2f83 push ecx
004e2f84 lea edx, [esp + 0x1c]
004e2f88 push edx
004e2f89 lea eax, [esp + 0x44]
004e2f8d push eax
004e2f8e lea ecx, [esp + 0x4c]
004e2f92 push ecx
004e2f93 mov ecx, esi
004e2f95 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2f9a lea edx, [esp + 0x74]
004e2f9e push edx
004e2f9f lea eax, [esp + 0x6c]
004e2fa3 push eax
004e2fa4 lea ecx, [esp + 0x24]
004e2fa8 push ecx
004e2fa9 lea edx, [esp + 0x2c]
004e2fad push edx
004e2fae mov ecx, esi
004e2fb0 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2fb5 lea eax, [esp + 0x6c]
004e2fb9 push eax
004e2fba lea ecx, [esp + 0x74]
004e2fbe push ecx
004e2fbf lea edx, [esp + 0x5c]
004e2fc3 push edx
004e2fc4 lea eax, [esp + 0x54]
004e2fc8 push eax
004e2fc9 mov ecx, esi
004e2fcb call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2fd0 lea ecx, [esp + 0x44]
004e2fd4 push ecx
004e2fd5 lea edx, [esp + 0x3c]
004e2fd9 push edx
004e2fda lea eax, [esp + 0x54]
004e2fde push eax
004e2fdf lea ecx, [esp + 0x5c]
004e2fe3 push ecx
004e2fe4 mov ecx, esi
004e2fe6 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e2feb lea edx, [esp + 0x68]
004e2fef push edx
004e2ff0 lea eax, [esp + 0x70]
004e2ff4 push eax
004e2ff5 lea ecx, [esp + 0x60]
004e2ff9 push ecx
004e2ffa lea edx, [esp + 0x68]
004e2ffe push edx
004e2fff mov ecx, esi
004e3001 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e3006 lea eax, [esp + 0x64]
004e300a push eax
004e300b lea ecx, [esp + 0x5c]
004e300f push ecx
004e3010 lea edx, [esp + 0x50]
004e3014 push edx
004e3015 lea eax, [esp + 0x58]
004e3019 push eax
004e301a mov ecx, esi
004e301c call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e3021 lea ecx, [esp + 0x60]
004e3025 push ecx
004e3026 lea edx, [esp + 0x68]
004e302a push edx
004e302b lea eax, [esp + 0x40]
004e302f push eax
004e3030 lea ecx, [esp + 0x48]
004e3034 push ecx
004e3035 mov ecx, esi
004e3037 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e303c lea edx, [esp + 0x5c]
004e3040 push edx
004e3041 lea eax, [esp + 0x64]
004e3045 push eax
004e3046 lea ecx, [esp + 0x20]
004e304a push ecx
004e304b lea edx, [esp + 0x28]
004e304f push edx
004e3050 mov ecx, esi
004e3052 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e3057 lea eax, [esp + 0x24]
004e305b push eax
004e305c mov ecx, eax
004e305e push ecx
004e305f lea edx, [esp + 0x48]
004e3063 push edx
004e3064 lea eax, [esp + 0x40]
004e3068 push eax
004e3069 mov ecx, esi
004e306b call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e3070 lea ecx, [esp + 0x74]
004e3074 push ecx
004e3075 mov edx, ecx
004e3077 push edx
004e3078 lea eax, [esp + 0x28]
004e307c push eax
004e307d lea ecx, [esp + 0x34]
004e3081 push ecx
004e3082 mov ecx, esi
004e3084 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e3089 lea edx, [esp + 0x54]
004e308d push edx
004e308e mov eax, edx
004e3090 push eax
004e3091 lea ecx, [esp + 0x78]
004e3095 push ecx
004e3096 lea edx, [esp + 0x38]
004e309a push edx
004e309b mov ecx, esi
004e309d call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e30a2 lea eax, [esp + 0x50]
004e30a6 push eax
004e30a7 mov ecx, eax
004e30a9 push ecx
004e30aa lea edx, [esp + 0x38]
004e30ae push edx
004e30af lea eax, [esp + 0x50]
004e30b3 push eax
004e30b4 mov ecx, esi
004e30b6 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e30bb lea ecx, [esp + 0x6c]
004e30bf push ecx
004e30c0 mov edx, ecx
004e30c2 push edx
004e30c3 lea eax, [esp + 0x50]
004e30c7 push eax
004e30c8 lea ecx, [esp + 0x64]
004e30cc push ecx
004e30cd mov ecx, esi
004e30cf call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e30d4 lea edx, [esp + 0x38]
004e30d8 push edx
004e30d9 mov eax, edx
004e30db push eax
004e30dc lea ecx, [esp + 0x6c]
004e30e0 push ecx
004e30e1 lea edx, [esp + 0x58]
004e30e5 push edx
004e30e6 mov ecx, esi
004e30e8 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e30ed lea eax, [esp + 0x60]
004e30f1 push eax
004e30f2 mov ecx, eax
004e30f4 push ecx
004e30f5 lea edx, [esp + 0x44]
004e30f9 push edx
004e30fa lea eax, [esp + 0x24]
004e30fe push eax
004e30ff mov ecx, esi
004e3101 call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e3106 lea ecx, [esp + 0x1c]
004e310a push ecx
004e310b mov edx, ecx
004e310d push edx
004e310e lea eax, [esp + 0x70]
004e3112 push eax
004e3113 lea ecx, [esp + 0x68]
004e3117 push ecx
004e3118 mov ecx, esi
004e311a call 0x4dc6a0 ; ?append@?$Array@I@G3D@@QAEXABI000@Z
004e311f mov esi, dword ptr [esp + 0x24]
004e3123 push 1
004e3125 push esi
004e3126 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e312b mov edx, dword ptr [esp + 0x28]
004e312f push 1
004e3131 push edx
004e3132 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3137 mov ebp, dword ptr [esp + 0x38]
004e313b push 1
004e313d push ebp
004e313e call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3143 mov edi, dword ptr [esp + 0x4c]
004e3147 push 1
004e3149 push edi
004e314a call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e314f mov eax, dword ptr [esp + 0x64]
004e3153 push 1
004e3155 push eax
004e3156 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e315b mov ecx, dword ptr [esp + 0x68]
004e315f push 1
004e3161 push ecx
004e3162 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3167 push 1
004e3169 push edi
004e316a call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e316f mov edi, dword ptr [esp + 0x68]
004e3173 push 1
004e3175 push edi
004e3176 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e317b add esp, 0x40
004e317e push 1
004e3180 push edi
004e3181 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3186 mov edx, dword ptr [esp + 0x34]
004e318a push 1
004e318c push edx
004e318d call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3192 push 1
004e3194 mov edi, dword ptr [esp + 0x68]
004e3198 push edi
004e3199 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e319e mov ebx, dword ptr [esp + 0x68]
004e31a2 push 1
004e31a4 push ebx
004e31a5 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31aa mov eax, dword ptr [esp + 0x4c]
004e31ae push 1
004e31b0 push eax
004e31b1 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31b6 push 1
004e31b8 push ebp
004e31b9 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31be mov ebp, dword ptr [esp + 0xa4]
004e31c5 push 1
004e31c7 push ebp
004e31c8 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31cd mov ecx, dword ptr [esp + 0xa8]
004e31d4 push 1
004e31d6 push ecx
004e31d7 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31dc mov edx, dword ptr [esp + 0x80]
004e31e3 add esp, 0x40
004e31e6 push 1
004e31e8 push edx
004e31e9 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31ee mov eax, dword ptr [esp + 0x44]
004e31f2 push 1
004e31f4 push eax
004e31f5 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e31fa mov ecx, dword ptr [esp + 0x28]
004e31fe push 1
004e3200 push ecx
004e3201 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3206 push 1
004e3208 push esi
004e3209 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e320e mov edx, dword ptr [esp + 0x40]
004e3212 push 1
004e3214 push edx
004e3215 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e321a mov eax, dword ptr [esp + 0x44]
004e321e push 1
004e3220 push eax
004e3221 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3226 mov ecx, dword ptr [esp + 0x98]
004e322d push 1
004e322f push ecx
004e3230 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3235 push 1
004e3237 push ebp
004e3238 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e323d mov edx, dword ptr [esp + 0x88]
004e3244 add esp, 0x40
004e3247 push 1
004e3249 push edx
004e324a call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e324f push 1
004e3251 push edi
004e3252 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3257 mov eax, dword ptr [esp + 0x80]
004e325e push 1
004e3260 push eax
004e3261 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3266 mov ecx, dword ptr [esp + 0x84]
004e326d push 1
004e326f push ecx
004e3270 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3275 push 1
004e3277 push ebx
004e3278 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e327d mov edx, dword ptr [esp + 0x74]
004e3281 push 1
004e3283 push edx
004e3284 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3289 mov eax, dword ptr [esp + 0x68]
004e328d push 1
004e328f push eax
004e3290 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3295 push 1
004e3297 mov ecx, dword ptr [esp + 0x80]
004e329e push ecx
004e329f call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32a4 mov edx, dword ptr [esp + 0x9c]
004e32ab add esp, 0x40
004e32ae push 1
004e32b0 push edx
004e32b1 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32b6 mov eax, dword ptr [esp + 0x60]
004e32ba push 1
004e32bc push eax
004e32bd call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32c2 mov ecx, dword ptr [esp + 0x7c]
004e32c6 push 1
004e32c8 push ecx
004e32c9 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32ce mov edx, dword ptr [esp + 0x80]
004e32d5 push 1
004e32d7 push edx
004e32d8 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32dd mov eax, dword ptr [esp + 0x6c]
004e32e1 push 1
004e32e3 push eax
004e32e4 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32e9 mov ecx, dword ptr [esp + 0x70]
004e32ed push 1
004e32ef push ecx
004e32f0 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e32f5 mov edx, dword ptr [esp + 0x88]
004e32fc push 1
004e32fe push edx
004e32ff call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3304 mov eax, dword ptr [esp + 0x9c]
004e330b push 1
004e330d push eax
004e330e call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3313 mov ecx, dword ptr [esp + 0x7c]
004e3317 add esp, 0x40
004e331a push 1
004e331c push ecx
004e331d call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3322 mov edx, dword ptr [esp + 0x40]
004e3326 push 1
004e3328 push edx
004e3329 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e332e mov eax, dword ptr [esp + 0x74]
004e3332 push 1
004e3334 push eax
004e3335 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e333a mov ecx, dword ptr [esp + 0x78]
004e333e push 1
004e3340 push ecx
004e3341 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3346 mov edx, dword ptr [esp + 0x3c]
004e334a push 1
004e334c push edx
004e334d call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3352 mov eax, dword ptr [esp + 0x40]
004e3356 push 1
004e3358 push eax
004e3359 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e335e mov ecx, dword ptr [esp + 0x90]
004e3365 push 1
004e3367 push ecx
004e3368 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e336d mov edx, dword ptr [esp + 0x94]
004e3374 push 1
004e3376 push edx
004e3377 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e337c mov eax, dword ptr [esp + 0x74]
004e3380 add esp, 0x40
004e3383 push 1
004e3385 push eax
004e3386 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e338b mov ecx, dword ptr [esp + 0x48]
004e338f push 1
004e3391 push ecx
004e3392 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3397 push 1
004e3399 push esi
004e339a call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e339f push 1
004e33a1 push esi
004e33a2 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33a7 mov edx, dword ptr [esp + 0x48]
004e33ab push 1
004e33ad push edx
004e33ae call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33b3 mov eax, dword ptr [esp + 0x48]
004e33b7 push 1
004e33b9 push eax
004e33ba call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33bf push 1
004e33c1 push ebp
004e33c2 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33c7 push 1
004e33c9 push ebp
004e33ca call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33cf mov ecx, dword ptr [esp + 0x6c]
004e33d3 add esp, 0x40
004e33d6 push 1
004e33d8 push ecx
004e33d9 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33de mov edx, dword ptr [esp + 0x78]
004e33e2 push 1
004e33e4 push edx
004e33e5 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33ea push 1
004e33ec push edi
004e33ed call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33f2 push 1
004e33f4 push edi
004e33f5 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e33fa mov eax, dword ptr [esp + 0x64]
004e33fe push 1
004e3400 push eax
004e3401 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3406 mov ecx, dword ptr [esp + 0x58]
004e340a push 1
004e340c push ecx
004e340d call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3412 push 1
004e3414 push ebx
004e3415 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e341a push 1
004e341c push ebx
004e341d call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3422 mov edx, dword ptr [esp + 0x98]
004e3429 add esp, 0x40
004e342c push 1
004e342e push edx
004e342f call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3434 mov eax, dword ptr [esp + 0x50]
004e3438 push 1
004e343a push eax
004e343b call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3440 mov esi, dword ptr [esp + 0x7c]
004e3444 push 1
004e3446 push esi
004e3447 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e344c push 1
004e344e push esi
004e344f call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3454 mov ecx, dword ptr [esp + 0x6c]
004e3458 push 1
004e345a push ecx
004e345b call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3460 mov edx, dword ptr [esp + 0x8c]
004e3467 push 1
004e3469 push edx
004e346a call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e346f mov esi, dword ptr [esp + 0x68]
004e3473 push 1
004e3475 push esi
004e3476 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e347b push 1
004e347d push esi
004e347e call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3483 mov eax, dword ptr [esp + 0x58]
004e3487 add esp, 0x40
004e348a push 1
004e348c push eax
004e348d call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e3492 mov ecx, dword ptr [esp + 0x44]
004e3496 push 1
004e3498 push ecx
004e3499 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e349e mov esi, dword ptr [esp + 0x70]
004e34a2 push 1
004e34a4 push esi
004e34a5 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34aa push 1
004e34ac push esi
004e34ad call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34b2 mov edx, dword ptr [esp + 0x7c]
004e34b6 push 1
004e34b8 push edx
004e34b9 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34be mov eax, dword ptr [esp + 0x90]
004e34c5 push 1
004e34c7 push eax
004e34c8 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34cd mov esi, dword ptr [esp + 0x4c]
004e34d1 push 1
004e34d3 push esi
004e34d4 call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34d9 push 1
004e34db push esi
004e34dc call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34e1 add esp, 0x40
004e34e4 pop ebp
004e34e5 xor esi, esi
004e34e7 pop ebx
004e34e8 mov ecx, dword ptr [esp + esi*4 + 0x10]
004e34ec push -1
004e34ee push ecx
004e34ef call 0x547fc0 ; ?allocVertex@Mesh@RenderBase@RBX@@SAIII@Z
004e34f4 inc esi
004e34f5 add esp, 8
004e34f8 cmp esi, 0x18
004e34fb jl 0x4e34e8
004e34fd mov esi, dword ptr [esp + 8]
004e3501 mov dword ptr [esp + 0xec], 0xffffffff
004e350c test esi, esi
004e350e je 0x4e354a
004e3510 lea edx, [esi + 4]
004e3513 push edx
004e3514 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004e351a test eax, eax
004e351c jne 0x4e354a
004e351e mov edi, dword ptr [esi + 8]
004e3521 test edi, edi
004e3523 je 0x4e3540
004e3525 mov ecx, dword ptr [edi]
004e3527 mov eax, dword ptr [ecx]
004e3529 mov edx, dword ptr [eax + 4]
004e352c call edx
004e352e mov eax, edi
004e3530 mov edi, dword ptr [edi + 4]
004e3533 push eax
004e3534 call 0x6a067a ; ??3@YAXPAX@Z
004e3539 add esp, 4
004e353c test edi, edi
004e353e jne 0x4e3525
004e3540 mov eax, dword ptr [esi]
004e3542 mov edx, dword ptr [eax]
004e3544 push 1
004e3546 mov ecx, esi
004e3548 call edx
004e354a mov ecx, dword ptr [esp + 0xe4]
004e3551 pop edi
004e3552 pop esi
004e3553 mov dword ptr fs:[0], ecx
004e355a add esp, 0xe8
004e3560 ret 0xc
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 6 arg(s): extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5, int a6);
fn_004de360: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004de360(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_004def80: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004def80(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_004dfbb0: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004dfbb0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_004e07e0: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004e07e0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_004e1410: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004e1410(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_004e2040: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004e2040(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

