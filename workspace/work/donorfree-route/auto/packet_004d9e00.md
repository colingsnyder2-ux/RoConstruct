You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004d9e00 at 0x004d9e00   (demangled: ?)
Target ABI from its own code: __thiscall, 1 stack argument dword(s) (ret 4). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004d9e00 push ebp
004d9e01 lea ebp, [esp - 0x74]
004d9e05 sub esp, 0x74
004d9e08 push -1
004d9e0a push 0x7ca0bb
004d9e0f mov eax, dword ptr fs:[0]
004d9e15 push eax
004d9e16 mov dword ptr fs:[0], esp
004d9e1d sub esp, 0xf20
004d9e23 mov eax, dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9e28 push ebx
004d9e29 push esi
004d9e2a push edi
004d9e2b mov dword ptr [ebp - 0x10], esp
004d9e2e push eax
004d9e2f mov ebx, ecx
004d9e31 mov ecx, dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9e37 push ecx
004d9e38 push 6
004d9e3a push 0x1c
004d9e3c lea edx, [ebp - 0x1c0]
004d9e42 push edx
004d9e43 call 0x6a1598 ; ??_L@YGXPAXIHP6EX0@Z1@Z
004d9e48 mov ecx, dword ptr [ebx + 0x14]
004d9e4b mov dword ptr [ebp - 4], 0
004d9e52 test ecx, ecx
004d9e54 je 0x4d9e5f
004d9e56 call 0x4b3870 ; func_004b3870
004d9e5b mov esi, eax
004d9e5d jmp 0x4d9e61
004d9e5f xor esi, esi
004d9e61 lea ecx, [ebp - 0x90]
004d9e67 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9e6d mov byte ptr [ebp - 4], 1
004d9e71 call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
004d9e76 mov dword ptr [ebp - 0x74], eax
004d9e79 lea ecx, [ebp - 0xb0]
004d9e7f mov byte ptr [ebp - 4], 2
004d9e83 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9e89 mov byte ptr [ebp - 4], 3
004d9e8d call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
004d9e92 mov dword ptr [ebp - 0x94], eax
004d9e98 lea ecx, [ebp - 0x50]
004d9e9b mov byte ptr [ebp - 4], 4
004d9e9f call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9ea5 mov byte ptr [ebp - 4], 5
004d9ea9 call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
004d9eae mov dword ptr [ebp - 0x34], eax
004d9eb1 lea ecx, [ebp - 0xd0]
004d9eb7 mov byte ptr [ebp - 4], 6
004d9ebb call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9ec1 mov byte ptr [ebp - 4], 7
004d9ec5 call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
004d9eca mov dword ptr [ebp - 0xb4], eax
004d9ed0 lea ecx, [ebp - 0x30]
004d9ed3 mov byte ptr [ebp - 4], 8
004d9ed7 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9edd mov byte ptr [ebp - 4], 9
004d9ee1 call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
004d9ee6 mov dword ptr [ebp - 0x14], eax
004d9ee9 lea ecx, [ebp - 0x70]
004d9eec mov byte ptr [ebp - 4], 0xa
004d9ef0 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9ef6 mov byte ptr [ebp - 4], 0xb
004d9efa call 0x554270 ; ?getNullName@Name@RBX@@SAABV12@XZ
004d9eff mov dword ptr [ebp - 0x54], eax
004d9f02 mov eax, dword ptr [esi + 0x2d4]
004d9f08 mov byte ptr [ebp - 4], 0xc
004d9f0c test eax, eax
004d9f0e jne 0x4da060
004d9f14 lea eax, [ebp + 0x28]
004d9f17 push 0x826d90 ; 'Sky\\null_plainsky512_up.jpg'
004d9f1c push eax
004d9f1d call 0x55bd80 ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
004d9f22 add esp, 8
004d9f25 mov esi, eax
004d9f27 push esi
004d9f28 lea ecx, [ebp - 0x90]
004d9f2e mov byte ptr [ebp - 4], 0xd
004d9f32 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004d9f38 mov ecx, dword ptr [esi + 0x1c]
004d9f3b mov dword ptr [ebp - 0x74], ecx
004d9f3e lea ecx, [ebp + 0x28]
004d9f41 mov byte ptr [ebp - 4], 0xc
004d9f45 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9f4b lea edx, [ebp + 0x28]
004d9f4e push 0x826d74 ; 'Sky\\null_plainsky512_lf.jpg'
004d9f53 push edx
004d9f54 call 0x55bd80 ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
004d9f59 add esp, 8
004d9f5c mov esi, eax
004d9f5e push esi
004d9f5f lea ecx, [ebp - 0xb0]
004d9f65 mov byte ptr [ebp - 4], 0xe
004d9f69 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004d9f6f mov eax, dword ptr [esi + 0x1c]
004d9f72 lea ecx, [ebp + 0x28]
004d9f75 mov dword ptr [ebp - 0x94], eax
004d9f7b mov byte ptr [ebp - 4], 0xc
004d9f7f call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9f85 lea ecx, [ebp + 0x28]
004d9f88 push 0x826d58 ; 'Sky\\null_plainsky512_rt.jpg'
004d9f8d push ecx
004d9f8e call 0x55bd80 ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
004d9f93 add esp, 8
004d9f96 mov esi, eax
004d9f98 push esi
004d9f99 lea ecx, [ebp - 0x50]
004d9f9c mov byte ptr [ebp - 4], 0xf
004d9fa0 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004d9fa6 mov edx, dword ptr [esi + 0x1c]
004d9fa9 lea ecx, [ebp + 0x28]
004d9fac mov dword ptr [ebp - 0x34], edx
004d9faf mov byte ptr [ebp - 4], 0xc
004d9fb3 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9fb9 lea eax, [ebp + 0x28]
004d9fbc push 0x826d3c ; 'Sky\\null_plainsky512_bk.jpg'
004d9fc1 push eax
004d9fc2 call 0x55bd80 ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
004d9fc7 add esp, 8
004d9fca mov esi, eax
004d9fcc push esi
004d9fcd lea ecx, [ebp - 0xd0]
004d9fd3 mov byte ptr [ebp - 4], 0x10
004d9fd7 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004d9fdd mov ecx, dword ptr [esi + 0x1c]
004d9fe0 mov dword ptr [ebp - 0xb4], ecx
004d9fe6 lea ecx, [ebp + 0x28]
004d9fe9 mov byte ptr [ebp - 4], 0xc
004d9fed call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004d9ff3 lea edx, [ebp + 0x28]
004d9ff6 push 0x826d20 ; 'Sky\\null_plainsky512_ft.jpg'
004d9ffb push edx
004d9ffc call 0x55bd80 ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
004da001 add esp, 8
004da004 mov esi, eax
004da006 push esi
004da007 lea ecx, [ebp - 0x30]
004da00a mov byte ptr [ebp - 4], 0x11
004da00e call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da014 mov eax, dword ptr [esi + 0x1c]
004da017 lea ecx, [ebp + 0x28]
004da01a mov dword ptr [ebp - 0x14], eax
004da01d mov byte ptr [ebp - 4], 0xc
004da021 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da027 push 0x826d04 ; 'Sky\\null_plainsky512_dn.jpg'
004da02c lea ecx, [ebp + 0x28]
004da02f push ecx
004da030 call 0x55bd80 ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
004da035 add esp, 8
004da038 mov esi, eax
004da03a push esi
004da03b lea ecx, [ebp - 0x70]
004da03e mov byte ptr [ebp - 4], 0x12
004da042 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da048 mov edx, dword ptr [esi + 0x1c]
004da04b lea ecx, [ebp + 0x28]
004da04e mov dword ptr [ebp - 0x54], edx
004da051 mov byte ptr [ebp - 4], 0xc
004da055 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da05b jmp 0x4da111
004da060 lea edi, [eax + 0x130]
004da066 push edi
004da067 lea ecx, [ebp - 0x90]
004da06d call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da073 mov eax, dword ptr [edi + 0x1c]
004da076 mov dword ptr [ebp - 0x74], eax
004da079 mov eax, dword ptr [esi + 0x2d4]
004da07f lea edi, [eax + 0x1d0]
004da085 push edi
004da086 lea ecx, [ebp - 0x70]
004da089 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da08f mov ecx, dword ptr [edi + 0x1c]
004da092 mov dword ptr [ebp - 0x54], ecx
004da095 mov eax, dword ptr [esi + 0x2d4]
004da09b lea edi, [eax + 0x150]
004da0a1 push edi
004da0a2 lea ecx, [ebp - 0xb0]
004da0a8 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da0ae mov edx, dword ptr [edi + 0x1c]
004da0b1 mov dword ptr [ebp - 0x94], edx
004da0b7 mov eax, dword ptr [esi + 0x2d4]
004da0bd lea edi, [eax + 0x170]
004da0c3 push edi
004da0c4 lea ecx, [ebp - 0x50]
004da0c7 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da0cd mov eax, dword ptr [edi + 0x1c]
004da0d0 mov dword ptr [ebp - 0x34], eax
004da0d3 mov eax, dword ptr [esi + 0x2d4]
004da0d9 lea edi, [eax + 0x1b0]
004da0df push edi
004da0e0 lea ecx, [ebp - 0x30]
004da0e3 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da0e9 mov ecx, dword ptr [edi + 0x1c]
004da0ec mov dword ptr [ebp - 0x14], ecx
004da0ef mov esi, dword ptr [esi + 0x2d4]
004da0f5 add esi, 0x190
004da0fb push esi
004da0fc lea ecx, [ebp - 0xd0]
004da102 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da108 mov edx, dword ptr [esi + 0x1c]
004da10b mov dword ptr [ebp - 0xb4], edx
004da111 sub esp, 0x20
004da114 mov esi, esp
004da116 lea eax, [ebp - 0x30]
004da119 mov dword ptr [ebp + 0x70], esp
004da11c push eax
004da11d mov ecx, esi
004da11f mov byte ptr [ebp - 4], 0x13
004da123 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
004da129 mov ecx, dword ptr [ebp - 0x14]
004da12c mov dword ptr [esi + 0x1c], ecx
004da12f mov ecx, dword ptr [ebx + 0x14]
004da132 mov byte ptr [ebp - 4], 0x14
004da136 test ecx, ecx
004da138 je 0x4da143
004da13a call 0x41eea0 ; ??$create@VContentProvider@RBX@@@ServiceProvider@RBX@@QBEPAVContentProvider@1@XZ
004da13f mov ecx, eax
004da141 jmp 0x4da145
004da143 xor ecx, ecx
004da145 lea edx, [ebp + 0x54]
004da148 push edx
004da149 mov byte ptr [ebp - 4], 0x13
004da14d call 0x561e30 ; ?getFile@ContentProvider@RBX@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da152 push eax
004da153 lea ecx, [ebp - 0x1c0]
004da159 mov byte ptr [ebp - 4], 0x15
004da15d call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da163 lea ecx, [ebp + 0x54]
004da166 mov byte ptr [ebp - 4], 0x13
004da16a call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da170 sub esp, 0x20
004da173 mov esi, esp
004da175 lea eax, [ebp - 0xd0]
004da17b mov dword ptr [ebp + 0x70], esp
004da17e push eax
004da17f mov ecx, esi
004da181 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
004da187 mov ecx, dword ptr [ebp - 0xb4]
004da18d mov dword ptr [esi + 0x1c], ecx
004da190 mov ecx, dword ptr [ebx + 0x14]
004da193 mov byte ptr [ebp - 4], 0x16
004da197 test ecx, ecx
004da199 je 0x4da1a4
004da19b call 0x41eea0 ; ??$create@VContentProvider@RBX@@@ServiceProvider@RBX@@QBEPAVContentProvider@1@XZ
004da1a0 mov ecx, eax
004da1a2 jmp 0x4da1a6
004da1a4 xor ecx, ecx
004da1a6 lea edx, [ebp + 0x54]
004da1a9 push edx
004da1aa mov byte ptr [ebp - 4], 0x13
004da1ae call 0x561e30 ; ?getFile@ContentProvider@RBX@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da1b3 push eax
004da1b4 lea ecx, [ebp - 0x1a4]
004da1ba mov byte ptr [ebp - 4], 0x17
004da1be call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da1c4 lea ecx, [ebp + 0x54]
004da1c7 mov byte ptr [ebp - 4], 0x13
004da1cb call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da1d1 sub esp, 0x20
004da1d4 mov esi, esp
004da1d6 lea eax, [ebp - 0xb0]
004da1dc mov dword ptr [ebp + 0x70], esp
004da1df push eax
004da1e0 mov ecx, esi
004da1e2 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
004da1e8 mov ecx, dword ptr [ebp - 0x94]
004da1ee mov dword ptr [esi + 0x1c], ecx
004da1f1 mov ecx, dword ptr [ebx + 0x14]
004da1f4 mov byte ptr [ebp - 4], 0x18
004da1f8 test ecx, ecx
004da1fa je 0x4da205
004da1fc call 0x41eea0 ; ??$create@VContentProvider@RBX@@@ServiceProvider@RBX@@QBEPAVContentProvider@1@XZ
004da201 mov ecx, eax
004da203 jmp 0x4da207
004da205 xor ecx, ecx
004da207 lea edx, [ebp + 0x54]
004da20a push edx
004da20b mov byte ptr [ebp - 4], 0x13
004da20f call 0x561e30 ; ?getFile@ContentProvider@RBX@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da214 push eax
004da215 lea ecx, [ebp - 0x188]
004da21b mov byte ptr [ebp - 4], 0x19
004da21f call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da225 lea ecx, [ebp + 0x54]
004da228 mov byte ptr [ebp - 4], 0x13
004da22c call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da232 sub esp, 0x20
004da235 mov esi, esp
004da237 lea eax, [ebp - 0x50]
004da23a mov dword ptr [ebp + 0x70], esp
004da23d push eax
004da23e mov ecx, esi
004da240 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
004da246 mov ecx, dword ptr [ebp - 0x34]
004da249 mov dword ptr [esi + 0x1c], ecx
004da24c mov ecx, dword ptr [ebx + 0x14]
004da24f mov byte ptr [ebp - 4], 0x1a
004da253 test ecx, ecx
004da255 je 0x4da260
004da257 call 0x41eea0 ; ??$create@VContentProvider@RBX@@@ServiceProvider@RBX@@QBEPAVContentProvider@1@XZ
004da25c mov ecx, eax
004da25e jmp 0x4da262
004da260 xor ecx, ecx
004da262 lea edx, [ebp + 0x54]
004da265 push edx
004da266 mov byte ptr [ebp - 4], 0x13
004da26a call 0x561e30 ; ?getFile@ContentProvider@RBX@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da26f push eax
004da270 lea ecx, [ebp - 0x16c]
004da276 mov byte ptr [ebp - 4], 0x1b
004da27a call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da280 lea ecx, [ebp + 0x54]
004da283 mov byte ptr [ebp - 4], 0x13
004da287 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da28d sub esp, 0x20
004da290 mov esi, esp
004da292 lea eax, [ebp - 0x90]
004da298 mov dword ptr [ebp + 0x70], esp
004da29b push eax
004da29c mov ecx, esi
004da29e call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
004da2a4 mov ecx, dword ptr [ebp - 0x74]
004da2a7 mov dword ptr [esi + 0x1c], ecx
004da2aa mov ecx, dword ptr [ebx + 0x14]
004da2ad mov byte ptr [ebp - 4], 0x1c
004da2b1 test ecx, ecx
004da2b3 je 0x4da2be
004da2b5 call 0x41eea0 ; ??$create@VContentProvider@RBX@@@ServiceProvider@RBX@@QBEPAVContentProvider@1@XZ
004da2ba mov ecx, eax
004da2bc jmp 0x4da2c0
004da2be xor ecx, ecx
004da2c0 lea edx, [ebp + 0x54]
004da2c3 push edx
004da2c4 mov byte ptr [ebp - 4], 0x13
004da2c8 call 0x561e30 ; ?getFile@ContentProvider@RBX@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da2cd push eax
004da2ce lea ecx, [ebp - 0x150]
004da2d4 mov byte ptr [ebp - 4], 0x1d
004da2d8 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da2de lea ecx, [ebp + 0x54]
004da2e1 mov byte ptr [ebp - 4], 0x13
004da2e5 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da2eb sub esp, 0x20
004da2ee mov esi, esp
004da2f0 lea eax, [ebp - 0x70]
004da2f3 mov dword ptr [ebp + 0x70], esp
004da2f6 push eax
004da2f7 mov ecx, esi
004da2f9 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
004da2ff mov ecx, dword ptr [ebp - 0x54]
004da302 mov dword ptr [esi + 0x1c], ecx
004da305 mov ecx, dword ptr [ebx + 0x14]
004da308 mov byte ptr [ebp - 4], 0x1e
004da30c test ecx, ecx
004da30e je 0x4da319
004da310 call 0x41eea0 ; ??$create@VContentProvider@RBX@@@ServiceProvider@RBX@@QBEPAVContentProvider@1@XZ
004da315 mov ecx, eax
004da317 jmp 0x4da31b
004da319 xor ecx, ecx
004da31b lea edx, [ebp + 0x54]
004da31e push edx
004da31f mov byte ptr [ebp - 4], 0x13
004da323 call 0x561e30 ; ?getFile@ContentProvider@RBX@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da328 push eax
004da329 lea ecx, [ebp - 0x134]
004da32f mov byte ptr [ebp - 4], 0x1f
004da333 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da339 lea ecx, [ebp + 0x54]
004da33c mov byte ptr [ebp - 4], 0x13
004da340 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da346 mov dword ptr [ebp - 4], 0xc
004da34d mov eax, dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da352 mov ecx, dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da358 push eax
004da359 push ecx
004da35a push 6
004da35c push 0x1c
004da35e lea edx, [ebp - 0x32c]
004da364 push edx
004da365 call 0x6a1598 ; ??_L@YGXPAXIHP6EX0@Z1@Z
004da36a lea ecx, [ebp - 0x118]
004da370 mov byte ptr [ebp - 4], 0x27
004da374 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da37a lea ecx, [ebp - 0x284]
004da380 mov byte ptr [ebp - 4], 0x28
004da384 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da38a lea eax, [ebp - 0x284]
004da390 push eax
004da391 lea ecx, [ebp - 0x118]
004da397 push ecx
004da398 lea edx, [ebp - 0x1c0]
004da39e push edx
004da39f mov byte ptr [ebp - 4], 0x29
004da3a3 call dword ptr [0x804e58] ; rgmain!?splitFilename@StringUtil@Ogre@@SAXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAV34@1@Z
004da3a9 add esp, 0xc
004da3ac push 1
004da3ae push 0
004da3b0 push 0x81ca8c
004da3b5 lea ecx, [ebp - 0x118]
004da3bb call dword ptr [0x802498] ; MSVCP90!?find@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDII@Z
004da3c1 mov ecx, dword ptr [0x8023e8] ; MSVCP90!?npos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@2IB
004da3c7 cmp eax, dword ptr [ecx]
004da3c9 jne 0x4da626
004da3cf lea edx, [ebp - 0x1c0]
004da3d5 push edx
004da3d6 call 0x50edb0 ; ?resolveFormat@GImage@G3D@@SA?AW4Format@12@ABV?$basic_string@DU?$char_traits@D@std@@V?$all
004da3db add esp, 4
004da3de lea ecx, [ebp + 0x54]
004da3e1 mov esi, eax
004da3e3 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da3e9 mov byte ptr [ebp - 4], 0x2a
004da3ed test esi, esi
004da3ef jl 0x4da57c
004da3f5 cmp esi, 8
004da3f8 jae 0x4da57c
004da3fe push 0x81ca8c
004da403 lea ecx, [ebp + 0x2c]
004da406 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
004da40c mov ecx, dword ptr [esi*4 + 0x940718]
004da413 push ecx
004da414 push eax
004da415 lea edx, [ebp - 0xf0]
004da41b mov bl, 0x2b
004da41d push edx
004da41e mov byte ptr [ebp - 4], bl
004da421 call dword ptr [0x8023e4] ; MSVCP90!??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z
004da427 add esp, 0xc
004da42a push eax
004da42b lea ecx, [ebp + 0x54]
004da42e mov byte ptr [ebp - 4], 0x2c
004da432 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da438 lea ecx, [ebp - 0xf0]
004da43e mov byte ptr [ebp - 4], bl
004da441 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da447 lea ecx, [ebp + 0x2c]
004da44a mov byte ptr [ebp - 4], 0x2a
004da44e call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da454 jmp 0x4da58a
004da459 lea eax, [ebp + 0x54]
004da45c push 0x826d20 ; 'Sky\\null_plainsky512_ft.jpg'
004da461 push eax
004da462 call 0x55d0b0 ; ?resolveMapPath@LDraw2Lua@RBX@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da467 add esp, 8
004da46a push eax
004da46b lea ecx, [ebp - 0x1c0]
004da471 mov byte ptr [ebp - 4], 0x21
004da475 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da47b mov bl, 0x20
004da47d lea ecx, [ebp + 0x54]
004da480 mov byte ptr [ebp - 4], bl
004da483 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da489 lea ecx, [ebp + 0x54]
004da48c push 0x826d3c ; 'Sky\\null_plainsky512_bk.jpg'
004da491 push ecx
004da492 call 0x55d0b0 ; ?resolveMapPath@LDraw2Lua@RBX@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da497 add esp, 8
004da49a push eax
004da49b lea ecx, [ebp - 0x1a4]
004da4a1 mov byte ptr [ebp - 4], 0x22
004da4a5 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da4ab lea ecx, [ebp + 0x54]
004da4ae mov byte ptr [ebp - 4], bl
004da4b1 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da4b7 lea edx, [ebp + 0x54]
004da4ba push 0x826d74 ; 'Sky\\null_plainsky512_lf.jpg'
004da4bf push edx
004da4c0 call 0x55d0b0 ; ?resolveMapPath@LDraw2Lua@RBX@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da4c5 add esp, 8
004da4c8 push eax
004da4c9 lea ecx, [ebp - 0x188]
004da4cf mov byte ptr [ebp - 4], 0x23
004da4d3 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da4d9 lea ecx, [ebp + 0x54]
004da4dc mov byte ptr [ebp - 4], bl
004da4df call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da4e5 lea eax, [ebp + 0x54]
004da4e8 push 0x826d58 ; 'Sky\\null_plainsky512_rt.jpg'
004da4ed push eax
004da4ee call 0x55d0b0 ; ?resolveMapPath@LDraw2Lua@RBX@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da4f3 add esp, 8
004da4f6 push eax
004da4f7 lea ecx, [ebp - 0x16c]
004da4fd mov byte ptr [ebp - 4], 0x24
004da501 call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da507 lea ecx, [ebp + 0x54]
004da50a mov byte ptr [ebp - 4], bl
004da50d call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da513 lea ecx, [ebp + 0x54]
004da516 push 0x826d90 ; 'Sky\\null_plainsky512_up.jpg'
004da51b push ecx
004da51c call 0x55d0b0 ; ?resolveMapPath@LDraw2Lua@RBX@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da521 add esp, 8
004da524 push eax
004da525 lea ecx, [ebp - 0x150]
004da52b mov byte ptr [ebp - 4], 0x25
004da52f call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da535 lea ecx, [ebp + 0x54]
004da538 mov byte ptr [ebp - 4], bl
004da53b call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da541 lea edx, [ebp + 0x54]
004da544 push 0x826d04 ; 'Sky\\null_plainsky512_dn.jpg'
004da549 push edx
004da54a call 0x55d0b0 ; ?resolveMapPath@LDraw2Lua@RBX@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2
004da54f add esp, 8
004da552 push eax
004da553 lea ecx, [ebp - 0x134]
004da559 mov byte ptr [ebp - 4], 0x26
004da55d call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
004da563 lea ecx, [ebp + 0x54]
004da566 mov byte ptr [ebp - 4], bl
004da569 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
004da56f mov dword ptr [ebp - 4], 0xc
004da576 mov eax, 0x4da34d
004da57b ret
004da57c push 0x826cfc ; '.raw'
004da581 lea ecx, [ebp + 0x54]
004da584 call dword ptr [0x80244c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QA
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004b3870: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004b3870(void* self, int unusedEdx);
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

