You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0050ddc0 at 0x0050ddc0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0050ddc0 mov eax, dword ptr fs:[0]
0050ddc6 push -1
0050ddc8 push 0x7cc1bb
0050ddcd push eax
0050ddce mov eax, dword ptr [esp + 0x1c]
0050ddd2 mov dword ptr fs:[0], esp
0050ddd9 sub esp, 0x54
0050dddc cmp eax, 8
0050dddf jne 0x50e14c
0050dde5 push ebx
0050dde6 push esi
0050dde7 push edi
0050dde8 lea ecx, [esp + 0xc]
0050ddec call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050ddf2 mov edi, dword ptr [esp + 0x70]
0050ddf6 mov eax, dword ptr [edi + 0x14]
0050ddf9 mov dword ptr [esp + 0x68], 0
0050de01 cmp eax, 5
0050de04 jb 0x50deb0
0050de0a dec eax
0050de0b cmp eax, 5
0050de0e mov ebx, eax
0050de10 jge 0x50de17
0050de12 mov ebx, 5
0050de17 push ebp
0050de18 mov ebp, 1
0050de1d cmp ebx, ebp
0050de1f jl 0x50deaf
0050de25 mov eax, dword ptr [edi + 0x14]
0050de28 mov esi, eax
0050de2a sub esi, ebp
0050de2c cmp esi, eax
0050de2e jbe 0x50de36
0050de30 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
0050de36 cmp dword ptr [edi + 0x18], 0x10
0050de3a jb 0x50de41
0050de3c mov eax, dword ptr [edi + 4]
0050de3f jmp 0x50de44
0050de41 lea eax, [edi + 4]
0050de44 cmp byte ptr [eax + esi], 0x2e
0050de48 je 0x50de51
0050de4a inc ebp
0050de4b cmp ebp, ebx
0050de4d jle 0x50de25
0050de4f jmp 0x50deaf
0050de51 mov ecx, dword ptr [0x8023e8] ; MSVCP90!?npos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@2IB
0050de57 mov eax, dword ptr [edi + 0x14]
0050de5a mov edx, dword ptr [ecx]
0050de5c sub eax, ebp
0050de5e push edx
0050de5f inc eax
0050de60 push eax
0050de61 lea eax, [esp + 0x50]
0050de65 push eax
0050de66 mov ecx, edi
0050de68 call dword ptr [0x8023e0] ; MSVCP90!?substr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBE?AV12@II@Z
0050de6e push eax
0050de6f lea ecx, [esp + 0x30]
0050de73 push ecx
0050de74 mov byte ptr [esp + 0x74], 1
0050de79 call 0x512210 ; ?toUpper@G3D@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z
0050de7e add esp, 8
0050de81 push eax
0050de82 lea ecx, [esp + 0x14]
0050de86 mov byte ptr [esp + 0x70], 2
0050de8b call dword ptr [0x80240c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
0050de91 lea ecx, [esp + 0x2c]
0050de95 mov byte ptr [esp + 0x6c], 1
0050de9a call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050dea0 lea ecx, [esp + 0x48]
0050dea4 mov byte ptr [esp + 0x6c], 0
0050dea9 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050deaf pop ebp
0050deb0 lea edx, [esp + 0xc]
0050deb4 push 0x826b20 ; 'PPM'
0050deb9 push edx
0050deba call dword ptr [0x80236c] ; MSVCP90!??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@PBD@Z
0050dec0 mov edi, dword ptr [esp + 0x80]
0050dec7 add esp, 8
0050deca test al, al
0050decc je 0x50dee7
0050dece cmp edi, 3
0050ded1 jle 0x50dee7
0050ded3 mov eax, dword ptr [esp + 0x74]
0050ded7 cmp byte ptr [eax], 0x50
0050deda jne 0x50df58
0050dedc cmp byte ptr [eax + 1], 0x36
0050dee0 jne 0x50df58
0050dee2 jmp 0x50df8c
0050dee7 lea eax, [esp + 0xc]
0050deeb push eax
0050deec call 0x50d600 ; ?stringToFormat@GImage@G3D@@SA?AW4Format@12@ABV?$basic_string@DU?$char_traits@D@std@@V?$al
0050def1 mov esi, eax
0050def3 add esp, 4
0050def6 cmp esi, 8
0050def9 je 0x50df26
0050defb cmp esi, 9
0050defe je 0x50df26
0050df00 lea ecx, [esp + 0xc]
0050df04 mov dword ptr [esp + 0x68], 0xffffffff
0050df0c call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050df12 pop edi
0050df13 mov eax, esi
0050df15 pop esi
0050df16 pop ebx
0050df17 mov ecx, dword ptr [esp + 0x54]
0050df1b mov dword ptr fs:[0], ecx
0050df22 add esp, 0x60
0050df25 ret
0050df26 cmp edi, 3
0050df29 mov esi, dword ptr [esp + 0x74]
0050df2d jle 0x50dfb5
0050df33 cmp byte ptr [esi], 0x50
0050df36 jne 0x50dfb5
0050df3c cmp byte ptr [esi + 1], 0x33
0050df40 je 0x50df58
0050df42 cmp byte ptr [esi], 0x50
0050df45 jne 0x50dfb5
0050df47 cmp byte ptr [esi + 1], 0x32
0050df4b je 0x50df58
0050df4d cmp byte ptr [esi], 0x50
0050df50 jne 0x50dfb5
0050df52 cmp byte ptr [esi + 1], 0x31
0050df56 jne 0x50df81
0050df58 lea ecx, [esp + 0xc]
0050df5c mov dword ptr [esp + 0x68], 0xffffffff
0050df64 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050df6a pop edi
0050df6b pop esi
0050df6c mov eax, 6
0050df71 pop ebx
0050df72 mov ecx, dword ptr [esp + 0x54]
0050df76 mov dword ptr fs:[0], ecx
0050df7d add esp, 0x60
0050df80 ret
0050df81 cmp byte ptr [esi], 0x50
0050df84 jne 0x50dfb5
0050df86 cmp byte ptr [esi + 1], 0x36
0050df8a jne 0x50dfb5
0050df8c lea ecx, [esp + 0xc]
0050df90 mov dword ptr [esp + 0x68], 0xffffffff
0050df98 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050df9e pop edi
0050df9f pop esi
0050dfa0 mov eax, 7
0050dfa5 pop ebx
0050dfa6 mov ecx, dword ptr [esp + 0x54]
0050dfaa mov dword ptr fs:[0], ecx
0050dfb1 add esp, 0x60
0050dfb4 ret
0050dfb5 cmp edi, 8
0050dfb8 jle 0x50dff4
0050dfba push 8
0050dfbc push 0
0050dfbe push esi
0050dfbf call 0x51dbf0 ; _png_sig_cmp
0050dfc4 add esp, 0xc
0050dfc7 test eax, eax
0050dfc9 jne 0x50dff4
0050dfcb lea ecx, [esp + 0xc]
0050dfcf mov dword ptr [esp + 0x68], 0xffffffff
0050dfd7 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050dfdd pop edi
0050dfde pop esi
0050dfdf mov eax, 5
0050dfe4 pop ebx
0050dfe5 mov ecx, dword ptr [esp + 0x54]
0050dfe9 mov dword ptr fs:[0], ecx
0050dff0 add esp, 0x60
0050dff3 ret
0050dff4 test edi, edi
0050dff6 jle 0x50e026
0050dff8 cmp byte ptr [esi], 0x42
0050dffb jne 0x50e026
0050dffd lea ecx, [esp + 0xc]
0050e001 mov dword ptr [esp + 0x68], 0xffffffff
0050e009 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050e00f pop edi
0050e010 pop esi
0050e011 mov eax, 1
0050e016 pop ebx
0050e017 mov ecx, dword ptr [esp + 0x54]
0050e01b mov dword ptr fs:[0], ecx
0050e022 add esp, 0x60
0050e025 ret
0050e026 cmp edi, 0xa
0050e029 jle 0x50e067
0050e02b cmp edi, 0xb
0050e02e jle 0x50e067
0050e030 cmp byte ptr [esi], 0xff
0050e033 jne 0x50e067
0050e035 cmp byte ptr [esi + 1], 0xd8
0050e039 jne 0x50e067
0050e03b cmp byte ptr [esi + 2], 0xff
0050e03f jne 0x50e067
0050e041 lea ecx, [esp + 0xc]
0050e045 mov dword ptr [esp + 0x68], 0xffffffff
0050e04d call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050e053 pop edi
0050e054 pop esi
0050e055 xor eax, eax
0050e057 pop ebx
0050e058 mov ecx, dword ptr [esp + 0x54]
0050e05c mov dword ptr fs:[0], ecx
0050e063 add esp, 0x60
0050e066 ret
0050e067 cmp edi, 0x28
0050e06a jle 0x50e0bb
0050e06c mov eax, 0x827f8c ; 'TRUEVISION-XFILE'
0050e071 lea edx, [esi + edi - 0x12]
0050e075 mov ecx, 0x10
0050e07a sub edx, eax
0050e07c lea esp, [esp]
0050e080 mov ebx, dword ptr [edx + eax]
0050e083 cmp ebx, dword ptr [eax]
0050e085 jne 0x50e0bb
0050e087 sub ecx, 4
0050e08a add eax, 4
0050e08d cmp ecx, 4
0050e090 jae 0x50e080
0050e092 lea ecx, [esp + 0xc]
0050e096 mov dword ptr [esp + 0x68], 0xffffffff
0050e09e call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050e0a4 pop edi
0050e0a5 pop esi
0050e0a6 mov eax, 2
0050e0ab pop ebx
0050e0ac mov ecx, dword ptr [esp + 0x54]
0050e0b0 mov dword ptr fs:[0], ecx
0050e0b7 add esp, 0x60
0050e0ba ret
0050e0bb cmp edi, 4
0050e0be jle 0x50e100
0050e0c0 cmp byte ptr [esi], 0
0050e0c3 jne 0x50e100
0050e0c5 cmp byte ptr [esi + 1], 0
0050e0c9 jne 0x50e100
0050e0cb cmp byte ptr [esi + 2], 0
0050e0cf jne 0x50e100
0050e0d1 cmp byte ptr [esi + 3], 1
0050e0d5 jne 0x50e100
0050e0d7 lea ecx, [esp + 0xc]
0050e0db mov dword ptr [esp + 0x68], 0xffffffff
0050e0e3 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050e0e9 pop edi
0050e0ea pop esi
0050e0eb mov eax, 4
0050e0f0 pop ebx
0050e0f1 mov ecx, dword ptr [esp + 0x54]
0050e0f5 mov dword ptr fs:[0], ecx
0050e0fc add esp, 0x60
0050e0ff ret
0050e100 test edi, edi
0050e102 jle 0x50e132
0050e104 cmp byte ptr [esi], 0xa
0050e107 jne 0x50e132
0050e109 lea ecx, [esp + 0xc]
0050e10d mov dword ptr [esp + 0x68], 0xffffffff
0050e115 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050e11b pop edi
0050e11c pop esi
0050e11d mov eax, 3
0050e122 pop ebx
0050e123 mov ecx, dword ptr [esp + 0x54]
0050e127 mov dword ptr fs:[0], ecx
0050e12e add esp, 0x60
0050e131 ret
0050e132 lea ecx, [esp + 0xc]
0050e136 mov dword ptr [esp + 0x68], 0xffffffff
0050e13e call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0050e144 pop edi
0050e145 pop esi
0050e146 mov eax, 9
0050e14b pop ebx
0050e14c mov ecx, dword ptr [esp + 0x54]
0050e150 mov dword ptr fs:[0], ecx
0050e157 add esp, 0x60
0050e15a ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

