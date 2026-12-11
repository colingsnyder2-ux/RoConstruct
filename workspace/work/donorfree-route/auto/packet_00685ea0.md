You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_00685ea0 at 0x00685ea0   (demangled: ?)
Target ABI from its own code: __stdcall, 8 argument dword(s) (ret 32)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00685ea0 push -1
00685ea2 mov eax, dword ptr fs:[0]
00685ea8 push 0x7ddf82
00685ead push eax
00685eae mov eax, 0x180c
00685eb3 mov dword ptr fs:[0], esp
00685eba call 0x6a1520 ; __alloca_probe
00685ebf push ebp
00685ec0 push esi
00685ec1 mov esi, dword ptr [esp + 0x182c]
00685ec8 push edi
00685ec9 mov edi, ecx
00685ecb test esi, esi
00685ecd jne 0x685eea
00685ecf mov ecx, dword ptr [esp + 0x1828]
00685ed6 mov eax, dword ptr [ecx]
00685ed8 mov edx, dword ptr [esp + 0x182c]
00685edf mov eax, dword ptr [eax + 0xdc]
00685ee5 push edx
00685ee6 call eax
00685ee8 mov esi, eax
00685eea mov ebp, dword ptr [esp + 0x1840]
00685ef1 cmp ebp, 0xf0
00685ef7 jl 0x685f07
00685ef9 mov ebp, 0xef
00685efe mov dword ptr [esp + 0x1840], ebp
00685f05 jmp 0x685f10
00685f07 cmp ebp, 2
00685f0a jl 0x68782e
00685f10 cmp dword ptr [esp + 0x1844], 1
00685f18 jl 0x68782e
00685f1e fldz
00685f20 fld dword ptr [esp + 0x1834]
00685f27 fcom st(1)
00685f29 fnstsw ax
00685f2b test ah, 5
00685f2e jnp 0x68782a
00685f34 fld dword ptr [esp + 0x1838]
00685f3b fcom st(2)
00685f3d fnstsw ax
00685f3f test ah, 5
00685f42 jnp 0x687828
00685f48 fld dword ptr [esp + 0x183c]
00685f4f fcom st(3)
00685f51 fnstsw ax
00685f53 test ah, 5
00685f56 jnp 0x687826
00685f5c fld st(2)
00685f5e fsubrp st(2)
00685f60 fxch st(1)
00685f62 fst dword ptr [esp + 0x58]
00685f66 fld st(0)
00685f68 fmul st(1)
00685f6a fld st(2)
00685f6c fmul st(3)
00685f6e faddp st(1)
00685f70 fsqrt
00685f72 fucom st(4)
00685f74 fnstsw ax
00685f76 fstp st(4)
00685f78 test ah, 0x44
00685f7b jp 0x685f86
00685f7d fstp st(3)
00685f7f fstp st(2)
00685f81 jmp 0x68782a
00685f86 mov eax, dword ptr [edi]
00685f88 push ebx
00685f89 xor ebx, ebx
00685f8b xor edx, edx
00685f8d test eax, eax
00685f8f jne 0x685f94
00685f91 lea edx, [ebx + 1]
00685f94 cmp eax, 1
00685f97 jne 0x685fac
00685f99 mov eax, dword ptr [edi + 0xc]
00685f9c test eax, eax
00685f9e je 0x685fa5
00685fa0 mov ebx, 1
00685fa5 cmp eax, 1
00685fa8 jne 0x685fac
00685faa mov edx, eax
00685fac fld1
00685fae mov ecx, dword ptr [0x8046e8] ; rgmain!?PI@Math@Ogre@@2MB
00685fb4 fdivrp st(4)
00685fb6 xor eax, eax
00685fb8 mov dword ptr [esp + 0x18], eax
00685fbc fld st(3)
00685fbe fmul st(1)
00685fc0 fstp dword ptr [esp + 0x40]
00685fc4 fxch st(3)
00685fc6 fmul st(1)
00685fc8 fld dword ptr [0x81c434]
00685fce test ebp, ebp
00685fd0 jle 0x686039
00685fd2 fild dword ptr [esp + 0x1844]
00685fd9 fild dword ptr [esp + 0x18]
00685fdd fmul dword ptr [ecx]
00685fdf fmul st(2)
00685fe1 fdiv st(1)
00685fe3 test edx, edx
00685fe5 je 0x68601a
00685fe7 cmp dword ptr [edi + 8], 0
00685feb fld st(0)
00685fed fsin
00685fef fmul st(4)
00685ff1 jne 0x686002
00685ff3 fstp dword ptr [esp + eax*4 + 0x91c]
00685ffa fld st(0)
00685ffc fcos
00685ffe fmul st(4)
00686000 jmp 0x686013
00686002 fchs
00686004 fstp dword ptr [esp + eax*4 + 0x91c]
0068600b fld st(0)
0068600d fcos
0068600f fmul st(4)
00686011 fchs
00686013 fstp dword ptr [esp + eax*4 + 0xcdc]
0068601a fld st(0)
0068601c inc eax
0068601d cmp eax, ebp
0068601f fsin
00686021 mov dword ptr [esp + 0x18], eax
00686025 fstp dword ptr [esp + eax*4 + 0x198]
0068602c fcos
0068602e fstp dword ptr [esp + eax*4 + 0x558]
00686035 jl 0x685fd9
00686037 fstp st(0)
00686039 test ebx, ebx
0068603b je 0x686114
00686041 xor eax, eax
00686043 mov dword ptr [esp + 0x18], eax
00686047 test ebp, ebp
00686049 jle 0x686114
0068604f fmul dword ptr [ecx]
00686051 mov ecx, dword ptr [edi + 8]
00686054 fild dword ptr [esp + 0x1844]
0068605b fild dword ptr [esp + 0x18]
0068605f fsub qword ptr [0x81e738]
00686065 fmul st(2)
00686067 fdiv st(1)
00686069 fld st(0)
0068606b fsin
0068606d fmul st(4)
0068606f test ecx, ecx
00686071 jne 0x686080
00686073 fstp dword ptr [esp + eax*4 + 0x145c]
0068607a fcos
0068607c fmul st(3)
0068607e jmp 0x68608f
00686080 fchs
00686082 fstp dword ptr [esp + eax*4 + 0x145c]
00686089 fcos
0068608b fmul st(3)
0068608d fchs
0068608f fstp dword ptr [esp + eax*4 + 0x109c]
00686096 inc eax
00686097 cmp eax, ebp
00686099 mov dword ptr [esp + 0x18], eax
0068609d jl 0x68605b
0068609f fstp st(2)
006860a1 fstp st(0)
006860a3 fstp st(0)
006860a5 fld dword ptr [esp + 0x19c]
006860ac fstp dword ptr [esp + ebp*4 + 0x19c]
006860b3 fld dword ptr [esp + 0x55c]
006860ba fstp dword ptr [esp + ebp*4 + 0x55c]
006860c1 test edx, edx
006860c3 je 0x6860e1
006860c5 fld dword ptr [esp + 0x91c]
006860cc fstp dword ptr [esp + ebp*4 + 0x91c]
006860d3 fld dword ptr [esp + 0xcdc]
006860da fstp dword ptr [esp + ebp*4 + 0xcdc]
006860e1 test ebx, ebx
006860e3 je 0x686101
006860e5 fld dword ptr [esp + 0x145c]
006860ec fstp dword ptr [esp + ebp*4 + 0x145c]
006860f3 fld dword ptr [esp + 0x109c]
006860fa fstp dword ptr [esp + ebp*4 + 0x109c]
00686101 mov eax, dword ptr [edi + 0xc]
00686104 cmp eax, 3
00686107 ja 0x68781b
0068610d jmp dword ptr [eax*4 + 0x68784c]
00686114 fstp st(1)
00686116 jmp 0x6860a3
00686118 xor eax, eax
0068611a cmp dword ptr [esp + 0x1848], eax
00686121 mov dword ptr [esp + 0x14], eax
00686125 jle 0x68781b
0068612b fild dword ptr [esp + 0x1848]
00686132 fst dword ptr [esp + 0x2c]
00686136 jmp 0x686160
00686138 jmp 0x686140
0068613a lea ebx, [ebx]
00686140 fld dword ptr [esp + 0x2c]
00686144 fld dword ptr [esp + 0x5c]
00686148 fld dword ptr [esp + 0x1838]
0068614f fld dword ptr [esp + 0x1840]
00686156 fxch st(2)
00686158 fxch st(3)
0068615a fxch st(1)
0068615c fxch st(2)
0068615e fxch st(1)
00686160 fild dword ptr [esp + 0x14]
00686164 inc eax
00686165 mov dword ptr [esp + 0x78], eax
00686169 lea ecx, [esp + 0x44]
0068616d fld st(0)
0068616f fmul st(3)
00686171 fdiv st(2)
00686173 fstp dword ptr [esp + 0x1c]
00686177 fild dword ptr [esp + 0x78]
0068617b fld st(0)
0068617d fmulp st(4)
0068617f fxch st(3)
00686181 fdiv st(2)
00686183 fstp dword ptr [esp + 0x28]
00686187 fdiv st(1)
00686189 fst dword ptr [esp + 0x30]
0068618d fmul st(4)
0068618f fsubr st(3)
00686191 fstp dword ptr [esp + 0x20]
00686195 fdivp st(1)
00686197 fst dword ptr [esp + 0x7c]
0068619b fmulp st(2)
0068619d fsubrp st(1)
0068619f fstp dword ptr [esp + 0x24]
006861a3 call 0x4293d0 ; ??0?$vector@PBVtrackable@signals@boost@@V?$allocator@PBVtrackable@signals@boost@@@std@@@st
006861a8 xor ebp, ebp
006861aa lea ecx, [esp + 0x60]
006861ae mov dword ptr [esp + 0x1824], ebp
006861b5 call 0x4293d0 ; ??0?$vector@PBVtrackable@signals@boost@@V?$allocator@PBVtrackable@signals@boost@@@std@@@st
006861ba push 0x80b716
006861bf lea ecx, [esp + 0x114]
006861c6 mov byte ptr [esp + 0x1828], 1
006861ce call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
006861d4 mov edx, dword ptr [esi]
006861d6 mov edx, dword ptr [edx + 0xe0]
006861dc push 4
006861de lea eax, [esp + 0x114]
006861e5 push eax
006861e6 mov ecx, esi
006861e8 mov byte ptr [esp + 0x182c], 2
006861f0 call edx
006861f2 lea ecx, [esp + 0x110]
006861f9 mov byte ptr [esp + 0x1824], 1
00686201 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00686207 fldz
00686209 fcomp dword ptr [edi + 0x10]
0068620c lea ecx, [edi + 0x10]
0068620f fnstsw ax
00686211 test ah, 0x41
00686214 jp 0x686223
00686216 mov eax, dword ptr [esi]
00686218 mov edx, dword ptr [eax + 0x118]
0068621e push ecx
0068621f mov ecx, esi
00686221 call edx
00686223 xor ebx, ebx
00686225 cmp dword ptr [esp + 0x1844], ebx
0068622c mov dword ptr [esp + 0x18], ebx
00686230 jl 0x687084
00686236 mov eax, dword ptr [edi]
00686238 sub eax, 0
0068623b je 0x686252
0068623d sub eax, 1
00686240 jne 0x686270
00686242 fld dword ptr [esp + ebx*4 + 0x109c]
00686249 fld dword ptr [esp + ebx*4 + 0x145c]
00686250 jmp 0x686260
00686252 fld dword ptr [esp + ebx*4 + 0xcdc]
00686259 fld dword ptr [esp + ebx*4 + 0x91c]
00686260 fstp dword ptr [esp + 0x34]
00686264 fstp dword ptr [esp + 0x38]
00686268 fld dword ptr [esp + 0x40]
0068626c fstp dword ptr [esp + 0x3c]
00686270 cmp dword ptr [edi + 8], 0
00686274 jne 0x68696e
0068627a cmp byte ptr [edi + 4], 0
0068627e je 0x6862a9
00686280 fld dword ptr [esp + 0x30]
00686284 mov eax, dword ptr [esi]
00686286 mov edx, dword ptr [eax + 0x10c]
0068628c sub esp, 8
0068628f fstp dword ptr [esp + 4]
00686293 mov ecx, esi
00686295 fild dword ptr [esp + 0x20]
00686299 fidiv dword ptr [esp + 0x184c]
006862a0 fld1
006862a2 fsubrp st(1)
006862a4 fstp dword ptr [esp]
006862a7 call edx
006862a9 mov ecx, dword ptr [esp + 0x54]
006862ad sub ecx, dword ptr [esp + 0x50]
006862b1 mov eax, 0x2aaaaaab
006862b6 imul ecx
006862b8 sar edx, 1
006862ba mov eax, edx
006862bc shr eax, 0x1f
006862bf add eax, edx
006862c1 mov dword ptr [esp + 0x14], eax
006862c5 cmp eax, 2
006862c8 jb 0x6865a1
006862ce and eax, 0x80000001
006862d3 jns 0x6862da
006862d5 dec eax
006862d6 or eax, 0xfffffffe
006862d9 inc eax
006862da mov eax, dword ptr [esi]
006862dc lea ecx, [esp + 0x44]
006862e0 je 0x686444
006862e6 add eax, 0xf4
006862eb mov dword ptr [esp + 0x10], eax
006862ef mov eax, dword ptr [esp + 0x14]
006862f3 dec eax
006862f4 push eax
006862f5 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
006862fa push eax
006862fb mov eax, dword ptr [esp + 0x14]
006862ff mov edx, dword ptr [eax]
00686301 mov ecx, esi
00686303 call edx
00686305 mov eax, dword ptr [esi]
00686307 mov edx, dword ptr [eax + 0x11c]
0068630d push ebp
0068630e mov ecx, esi
00686310 call edx
00686312 mov eax, dword ptr [esi]
00686314 add eax, 0xfc
00686319 mov dword ptr [esp + 0x10], eax
0068631d mov eax, dword ptr [esp + 0x14]
00686321 dec eax
00686322 push eax
00686323 lea ecx, [esp + 0x64]
00686327 inc ebp
00686328 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068632d push eax
0068632e mov eax, dword ptr [esp + 0x14]
00686332 mov edx, dword ptr [eax]
00686334 mov ecx, esi
00686336 call edx
00686338 mov eax, dword ptr [esi]
0068633a add eax, 0xf4
0068633f mov dword ptr [esp + 0x10], eax
00686343 mov eax, dword ptr [esp + 0x14]
00686347 add eax, -2
0068634a push eax
0068634b lea ecx, [esp + 0x48]
0068634f mov dword ptr [esp + 0x18], eax
00686353 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
00686358 push eax
00686359 mov eax, dword ptr [esp + 0x14]
0068635d mov edx, dword ptr [eax]
0068635f mov ecx, esi
00686361 call edx
00686363 mov eax, dword ptr [esi]
00686365 mov edx, dword ptr [eax + 0x11c]
0068636b push ebp
0068636c mov ecx, esi
0068636e call edx
00686370 mov eax, dword ptr [esi]
00686372 add eax, 0xfc
00686377 mov dword ptr [esp + 0x10], eax
0068637b mov eax, dword ptr [esp + 0x14]
0068637f push eax
00686380 lea ecx, [esp + 0x64]
00686384 inc ebp
00686385 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068638a mov edx, dword ptr [esp + 0x10]
0068638e push eax
0068638f mov eax, dword ptr [edx]
00686391 mov ecx, esi
00686393 call eax
00686395 fld dword ptr [esp + 0x20]
00686399 fld st(0)
0068639b mov edx, dword ptr [esi]
0068639d fmul dword ptr [esp + ebx*4 + 0x55c]
006863a4 sub esp, 0xc
006863a7 mov ecx, esi
006863a9 fst dword ptr [esp + 0x20]
006863ad fld dword ptr [esp + ebx*4 + 0x1a8]
006863b4 fmulp st(2)
006863b6 fxch st(1)
006863b8 fst dword ptr [esp + 0x1c]
006863bc fld dword ptr [edi + 0x28]
006863bf fadd dword ptr [esp + 0x28]
006863c3 fstp dword ptr [esp + 8]
006863c7 fxch st(1)
006863c9 fadd dword ptr [edi + 0x24]
006863cc fstp dword ptr [esp + 4]
006863d0 fadd dword ptr [edi + 0x20]
006863d3 fstp dword ptr [esp]
006863d6 mov eax, dword ptr [edx + 0xf0]
006863dc call eax
006863de mov edx, dword ptr [esi]
006863e0 mov eax, dword ptr [edx + 0x11c]
006863e6 push ebp
006863e7 mov ecx, esi
006863e9 call eax
006863eb mov edx, dword ptr [esi]
006863ed mov edx, dword ptr [edx + 0xfc]
006863f3 lea eax, [esp + 0x34]
006863f7 push eax
006863f8 mov ecx, esi
006863fa inc ebp
006863fb call edx
006863fd fld dword ptr [edi + 0x20]
00686400 fadd dword ptr [esp + 0x10]
00686404 lea eax, [esp + 0xb0]
0068640b fld dword ptr [esp + 0x14]
0068640f push eax
00686410 fadd dword ptr [edi + 0x24]
00686413 lea ecx, [esp + 0x48]
00686417 fld dword ptr [edi + 0x28]
0068641a fadd dword ptr [esp + 0x20]
0068641e fxch st(2)
00686420 fstp dword ptr [esp + 0xb4]
00686427 fstp dword ptr [esp + 0xb8]
0068642e fstp dword ptr [esp + 0xbc]
00686435 call 0x4de250 ; func_004de250
0068643a lea ecx, [esp + 0x34]
0068643e push ecx
0068643f jmp 0x6865f3
00686444 add eax, 0xf4
00686449 mov dword ptr [esp + 0x10], eax
0068644d mov eax, dword ptr [esp + 0x14]
00686451 add eax, -2
00686454 push eax
00686455 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068645a mov edx, dword ptr [esp + 0x10]
0068645e push eax
0068645f mov eax, dword ptr [edx]
00686461 mov ecx, esi
00686463 call eax
00686465 mov edx, dword ptr [esi]
00686467 mov eax, dword ptr [edx + 0x11c]
0068646d push ebp
0068646e mov ecx, esi
00686470 call eax
00686472 mov eax, dword ptr [esi]
00686474 add eax, 0xfc
00686479 mov dword ptr [esp + 0x10], eax
0068647d mov eax, dword ptr [esp + 0x14]
00686481 add eax, -2
00686484 push eax
00686485 lea ecx, [esp + 0x64]
00686489 inc ebp
0068648a call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068648f mov edx, dword ptr [esp + 0x10]
00686493 push eax
00686494 mov eax, dword ptr [edx]
00686496 mov ecx, esi
00686498 call eax
0068649a mov eax, dword ptr [esi]
0068649c add eax, 0xf4
006864a1 mov dword ptr [esp + 0x10], eax
006864a5 mov eax, dword ptr [esp + 0x14]
006864a9 dec eax
006864aa push eax
006864ab lea ecx, [esp + 0x48]
006864af mov dword ptr [esp + 0x18], eax
006864b3 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
006864b8 mov edx, dword ptr [esp + 0x10]
006864bc push eax
006864bd mov eax, dword ptr [edx]
006864bf mov ecx, esi
006864c1 call eax
006864c3 mov edx, dword ptr [esi]
006864c5 mov eax, dword ptr [edx + 0x11c]
006864cb push ebp
006864cc mov ecx, esi
006864ce call eax
006864d0 mov eax, dword ptr [esi]
006864d2 mov ecx, dword ptr [esp + 0x14]
006864d6 add eax, 0xfc
006864db push ecx
006864dc lea ecx, [esp + 0x64]
006864e0 inc ebp
006864e1 mov dword ptr [esp + 0x14], eax
006864e5 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
006864ea mov edx, dword ptr [esp + 0x10]
006864ee push eax
006864ef mov eax, dword ptr [edx]
006864f1 mov ecx, esi
006864f3 call eax
006864f5 fld dword ptr [esp + 0x20]
006864f9 fld st(0)
006864fb mov edx, dword ptr [esi]
006864fd fmul dword ptr [esp + ebx*4 + 0x55c]
00686504 sub esp, 0xc
00686507 mov ecx, esi
00686509 fst dword ptr [esp + 0x20]
0068650d fld dword ptr [esp + ebx*4 + 0x1a8]
00686514 fmulp st(2)
00686516 fxch st(1)
00686518 fst dword ptr [esp + 0x1c]
0068651c fld dword ptr [edi + 0x28]
0068651f fadd dword ptr [esp + 0x28]
00686523 fstp dword ptr [esp + 8]
00686527 fxch st(1)
00686529 fadd dword ptr [edi + 0x24]
0068652c fstp dword ptr [esp + 4]
00686530 fadd dword ptr [edi + 0x20]
00686533 fstp dword ptr [esp]
00686536 mov eax, dword ptr [edx + 0xf0]
0068653c call eax
0068653e mov edx, dword ptr [esi]
00686540 mov eax, dword ptr [edx + 0x11c]
00686546 push ebp
00686547 mov ecx, esi
00686549 call eax
0068654b mov edx, dword ptr [esi]
0068654d mov edx, dword ptr [edx + 0xfc]
00686553 lea eax, [esp + 0x34]
00686557 push eax
00686558 mov ecx, esi
0068655a inc ebp
0068655b call edx
0068655d fld dword ptr [edi + 0x20]
00686560 fadd dword ptr [esp + 0x10]
00686564 lea eax, [esp + 0xec]
0068656b fld dword ptr [esp + 0x14]
0068656f push eax
00686570 fadd dword ptr [edi + 0x24]
00686573 lea ecx, [esp + 0x48]
00686577 fld dword ptr [edi + 0x28]
0068657a fadd dword ptr [esp + 0x20]
0068657e fxch st(2)
00686580 fstp dword ptr [esp + 0xf0]
00686587 fstp dword ptr [esp + 0xf4]
0068658e fstp dword ptr [esp + 0xf8]
00686595 call 0x4de250 ; func_004de250
0068659a lea ecx, [esp + 0x34]
0068659e push ecx
0068659f jmp 0x6865f3
006865a1 fld dword ptr [esp + ebx*4 + 0x19c]
006865a8 lea edx, [esp + 0x8c]
006865af fld dword ptr [esp + 0x20]
006865b3 push edx
006865b4 fmul st(1), st(0)
006865b6 lea ecx, [esp + 0x48]
006865ba fxch st(1)
006865bc fadd dword ptr [edi + 0x20]
006865bf fxch st(1)
006865c1 fmul dword ptr [esp + ebx*4 + 0x560]
006865c8 fadd dword ptr [edi + 0x24]
006865cb fld dword ptr [edi + 0x28]
006865ce fadd dword ptr [esp + 0x20]
006865d2 fxch st(2)
006865d4 fstp dword ptr [esp + 0x90]
006865db fstp dword ptr [esp + 0x94]
006865e2 fstp dword ptr [esp + 0x98]
006865e9 call 0x4de250 ; func_004de250
006865ee lea eax, [esp + 0x34]
006865f2 push eax
006865f3 lea ecx, [esp + 0x64]
006865f7 call 0x4de250 ; func_004de250
006865fc cmp byte ptr [edi + 4], 0
00686600 je 0x68662b
00686602 fld dword ptr [esp + 0x7c]
00686606 mov edx, dword ptr [esi]
00686608 mov eax, dword ptr [edx + 0x10c]
0068660e sub esp, 8
00686611 fstp dword ptr [esp + 4]
00686615 mov ecx, esi
00686617 fild dword ptr [esp + 0x20]
0068661b fidiv dword ptr [esp + 0x184c]
00686622 fld1
00686624 fsubrp st(1)
00686626 fstp dword ptr [esp]
00686629 call eax
0068662b mov ecx, dword ptr [esp + 0x54]
0068662f sub ecx, dword ptr [esp + 0x50]
00686633 mov eax, 0x2aaaaaab
00686638 imul ecx
0068663a sar edx, 1
0068663c mov eax, edx
0068663e shr eax, 0x1f
00686641 add eax, edx
00686643 mov dword ptr [esp + 0x14], eax
00686647 cmp eax, 2
0068664a jb 0x686926
00686650 and eax, 0x80000001
00686655 jns 0x68665c
00686657 dec eax
00686658 or eax, 0xfffffffe
0068665b inc eax
0068665c mov eax, dword ptr [esi]
0068665e lea ecx, [esp + 0x44]
00686662 je 0x6867c6
00686668 add eax, 0xf4
0068666d mov dword ptr [esp + 0x10], eax
00686671 mov eax, dword ptr [esp + 0x14]
00686675 dec eax
00686676 push eax
00686677 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068667c mov edx, dword ptr [esp + 0x10]
00686680 push eax
00686681 mov eax, dword ptr [edx]
00686683 mov ecx, esi
00686685 call eax
00686687 mov edx, dword ptr [esi]
00686689 mov eax, dword ptr [edx + 0x11c]
0068668f push ebp
00686690 mov ecx, esi
00686692 call eax
00686694 mov eax, dword ptr [esi]
00686696 add eax, 0xfc
0068669b mov dword ptr [esp + 0x10], eax
0068669f mov eax, dword ptr [esp + 0x14]
006866a3 dec eax
006866a4 push eax
006866a5 lea ecx, [esp + 0x64]
006866a9 inc ebp
006866aa call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
006866af mov edx, dword ptr [esp + 0x10]
006866b3 push eax
006866b4 mov eax, dword ptr [edx]
006866b6 mov ecx, esi
006866b8 call eax
006866ba mov eax, dword ptr [esi]
006866bc add eax, 0xf4
006866c1 mov dword ptr [esp + 0x10], eax
006866c5 mov eax, dword ptr [esp + 0x14]
006866c9 add eax, -2
006866cc push eax
006866cd lea ecx, [esp + 0x48]
006866d1 mov dword ptr [esp + 0x1c], eax
006866d5 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
006866da mov edx, dword ptr [esp + 0x10]
006866de push eax
006866df mov eax, dword ptr [edx]
006866e1 mov ecx, esi
006866e3 call eax
006866e5 mov edx, dword ptr [esi]
006866e7 mov eax, dword ptr [edx + 0x11c]
006866ed push ebp
006866ee mov ecx, esi
006866f0 call eax
006866f2 mov eax, dword ptr [esi]
006866f4 mov ecx, dword ptr [esp + 0x18]
006866f8 add eax, 0xfc
006866fd push ecx
006866fe lea ecx, [esp + 0x64]
00686702 inc ebp
00686703 mov dword ptr [esp + 0x14], eax
00686707 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068670c mov edx, dword ptr [esp + 0x10]
00686710 push eax
00686711 mov eax, dword ptr [edx]
00686713 mov ecx, esi
00686715 call eax
00686717 fld dword ptr [esp + 0x24]
0068671b fld st(0)
0068671d mov edx, dword ptr [esi]
0068671f fmul dword ptr [esp + ebx*4 + 0x55c]
00686726 sub esp, 0xc
00686729 mov ecx, esi
0068672b fst dword ptr [esp + 0x1c]
0068672f fld dword ptr [esp + ebx*4 + 0x1a8]
00686736 fmulp st(2)
00686738 fxch st(1)
0068673a fst dword ptr [esp + 0x20]
0068673e fld dword ptr [edi + 0x28]
00686741 fadd dword ptr [esp + 0x34]
00686745 fstp dword ptr [esp + 8]
00686749 fxch st(1)
0068674b fadd dword ptr [edi + 0x24]
0068674e fstp dword ptr [esp + 4]
00686752 fadd dword ptr [edi + 0x20]
00686755 fstp dword ptr [esp]
00686758 mov eax, dword ptr [edx + 0xf0]
0068675e call eax
00686760 mov edx, dword ptr [esi]
00686762 mov eax, dword ptr [edx + 0x11c]
00686768 push ebp
00686769 mov ecx, esi
0068676b call eax
0068676d mov edx, dword ptr [esi]
0068676f mov edx, dword ptr [edx + 0xfc]
00686775 lea eax, [esp + 0x34]
00686779 push eax
0068677a mov ecx, esi
0068677c inc ebp
0068677d call edx
0068677f fld dword ptr [edi + 0x20]
00686782 fadd dword ptr [esp + 0x14]
00686786 lea eax, [esp + 0x104]
0068678d fld dword ptr [esp + 0x10]
00686791 push eax
00686792 fadd dword ptr [edi + 0x24]
00686795 lea ecx, [esp + 0x48]
00686799 fld dword ptr [edi + 0x28]
0068679c fadd dword ptr [esp + 0x2c]
006867a0 fxch st(2)
006867a2 fstp dword ptr [esp + 0x108]
006867a9 fstp dword ptr [esp + 0x10c]
006867b0 fstp dword ptr [esp + 0x110]
006867b7 call 0x4de250 ; func_004de250
006867bc lea ecx, [esp + 0x34]
006867c0 push ecx
006867c1 jmp 0x687069
006867c6 add eax, 0xf4
006867cb mov dword ptr [esp + 0x10], eax
006867cf mov eax, dword ptr [esp + 0x14]
006867d3 add eax, -2
006867d6 push eax
006867d7 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
006867dc mov edx, dword ptr [esp + 0x10]
006867e0 push eax
006867e1 mov eax, dword ptr [edx]
006867e3 mov ecx, esi
006867e5 call eax
006867e7 mov edx, dword ptr [esi]
006867e9 mov eax, dword ptr [edx + 0x11c]
006867ef push ebp
006867f0 mov ecx, esi
006867f2 call eax
006867f4 mov eax, dword ptr [esi]
006867f6 add eax, 0xfc
006867fb mov dword ptr [esp + 0x10], eax
006867ff mov eax, dword ptr [esp + 0x14]
00686803 add eax, -2
00686806 push eax
00686807 lea ecx, [esp + 0x64]
0068680b inc ebp
0068680c call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
00686811 mov edx, dword ptr [esp + 0x10]
00686815 push eax
00686816 mov eax, dword ptr [edx]
00686818 mov ecx, esi
0068681a call eax
0068681c mov eax, dword ptr [esi]
0068681e add eax, 0xf4
00686823 mov dword ptr [esp + 0x10], eax
00686827 mov eax, dword ptr [esp + 0x14]
0068682b dec eax
0068682c push eax
0068682d lea ecx, [esp + 0x48]
00686831 mov dword ptr [esp + 0x1c], eax
00686835 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068683a mov edx, dword ptr [esp + 0x10]
0068683e push eax
0068683f mov eax, dword ptr [edx]
00686841 mov ecx, esi
00686843 call eax
00686845 mov edx, dword ptr [esi]
00686847 mov eax, dword ptr [edx + 0x11c]
0068684d push ebp
0068684e mov ecx, esi
00686850 call eax
00686852 mov eax, dword ptr [esi]
00686854 mov ecx, dword ptr [esp + 0x18]
00686858 add eax, 0xfc
0068685d push ecx
0068685e lea ecx, [esp + 0x64]
00686862 inc ebp
00686863 mov dword ptr [esp + 0x14], eax
00686867 call 0x68cf80 ; ??A?$vector@UCColorInfo@CRobloxControlColorSelector@@V?$allocator@UCColorInfo@CRobloxContr
0068686c mov edx, dword ptr [esp + 0x10]
00686870 push eax
00686871 mov eax, dword ptr [edx]
00686873 mov ecx, esi
00686875 call eax
00686877 fld dword ptr [esp + 0x24]
0068687b fld st(0)
0068687d mov edx, dword ptr [esi]
0068687f fmul dword ptr [esp + ebx*4 + 0x55c]
00686886 sub esp, 0xc
00686889 mov ecx, esi
0068688b fst dword ptr [esp + 0x1c]
0068688f fld dword ptr [esp + ebx*4 + 0x1a8]
00686896 fmulp st(2)
00686898 fxch st(1)
0068689a fst dword ptr [esp + 0x20]
0068689e fld dword ptr [edi + 0x28]
006868a1 fadd dword ptr [esp + 0x34]
006868a5 fstp dword ptr [esp + 8]
006868a9 fxch st(1)
006868ab fadd dword ptr [edi + 0x24]
006868ae fstp dword ptr [esp + 4]
006868b2 fadd dword ptr [edi + 0x20]
006868b5 fstp dword ptr [esp]
006868b8 mov eax, dword ptr [edx + 0xf0]
006868be call eax
006868c0 mov edx, dword ptr [esi]
006868c2 mov eax
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004de250: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

