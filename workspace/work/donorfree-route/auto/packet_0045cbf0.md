You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0045cbf0 at 0x0045cbf0   (demangled: ?)
Target ABI from its own code: __thiscall, 2 stack argument dword(s) (ret 8). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0045cbf0 push ebp
0045cbf1 lea ebp, [esp - 0x6c]
0045cbf5 sub esp, 0x6c
0045cbf8 push -1
0045cbfa push 0x7c2dd5
0045cbff mov eax, dword ptr fs:[0]
0045cc05 push eax
0045cc06 mov dword ptr fs:[0], esp
0045cc0d sub esp, 0xf8
0045cc13 push ebx
0045cc14 push esi
0045cc15 push edi
0045cc16 mov edi, ecx
0045cc18 xor esi, esi
0045cc1a lea ecx, [ebp - 0xdc]
0045cc20 mov dword ptr [ebp - 0x10], esp
0045cc23 mov dword ptr [ebp + 0x60], edi
0045cc26 mov dword ptr [ebp + 0x64], esi
0045cc29 call 0x45ace0 ; ??0Settings@GWindow@G3D@@QAE@XZ
0045cc2e movzx edx, byte ptr [edi + 0x88]
0045cc35 mov eax, dword ptr [ebp + 0x74]
0045cc38 mov ecx, dword ptr [ebp + 0x78]
0045cc3b neg edx
0045cc3d mov dword ptr [ebp - 0xdc], eax
0045cc43 mov eax, 8
0045cc48 sbb edx, edx
0045cc4a and edx, eax
0045cc4c mov dword ptr [ebp - 0xbc], eax
0045cc52 mov dword ptr [ebp - 0xc8], eax
0045cc58 mov eax, dword ptr [0x930668]
0045cc5d mov dword ptr [ebp - 0xd8], ecx
0045cc63 push edi
0045cc64 lea ecx, [ebp - 0x7c]
0045cc67 mov dword ptr [ebp - 4], esi
0045cc6a mov dword ptr [ebp - 0xc0], 0x18
0045cc74 mov dword ptr [ebp - 0xc4], edx
0045cc7a mov dword ptr [ebp - 0xb8], eax
0045cc80 call 0x6a13ee ; ??0CClientDC@@QAE@PAVCWnd@@@Z
0045cc85 mov edx, dword ptr [edi + 0x20]
0045cc88 lea ecx, [ebp - 0x2c]
0045cc8b push ecx
0045cc8c push edx
0045cc8d mov byte ptr [ebp - 4], 1
0045cc91 call dword ptr [0x802d84] ; USER32!GetClientRect
0045cc97 call 0x678510 ; func_00678510
0045cc9c push 0x808
0045cca1 mov dword ptr [ebp + 0x5c], eax
0045cca4 call 0x6a0920 ; func_006a0920
0045cca9 add esp, 4
0045ccac mov dword ptr [ebp + 0x58], eax
0045ccaf mov byte ptr [ebp - 4], 2
0045ccb3 cmp eax, esi
0045ccb5 je 0x45ccc0
0045ccb7 mov ecx, eax
0045ccb9 call 0x6786c0 ; func_006786c0
0045ccbe jmp 0x45ccc2
0045ccc0 xor eax, eax
0045ccc2 mov dword ptr [edi + 0xb8], eax
0045ccc8 lea eax, [ebp + 0xc]
0045cccb push eax
0045cccc mov byte ptr [ebp - 4], 1
0045ccd0 call 0x407be0 ; func_00407be0
0045ccd5 mov ecx, eax
0045ccd7 call 0x5634b0 ; ?gfxcard@DebugSettings@RBX@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@
0045ccdc mov byte ptr [ebp - 4], 3
0045cce0 call 0x412d50 ; ?singleton@?$GlobalSettingsItem@VCRenderSettings@@$1?sRenderSettings@@3PADA@RBX@@SAAAVCRen
0045cce5 mov ecx, dword ptr [eax + 0x13c]
0045cceb mov dword ptr [ebp + 0x58], ecx
0045ccee mov ecx, 0xbebc200
0045ccf3 mov eax, 0x17d78400
0045ccf8 mov dword ptr [ebp - 0x14], eax
0045ccfb mov dword ptr [ebp + 4], eax
0045ccfe mov eax, 0x2faf0800
0045cd03 mov dword ptr [ebp - 0x18], ecx
0045cd06 mov dword ptr [ebp], ecx
0045cd09 mov dword ptr [ebp + 0x48], ecx
0045cd0c push 0x819bf4 ; '*XPRESS*'
0045cd11 lea ecx, [ebp + 0x28]
0045cd14 mov byte ptr [ebp + 0x6a], 0
0045cd18 mov dword ptr [ebp - 0x1c], 0x5f5e100
0045cd1f mov dword ptr [ebp + 8], eax
0045cd22 mov dword ptr [ebp + 0x4c], eax
0045cd25 mov dword ptr [ebp + 0x50], 0x5f5e1000
0045cd2c lea edi, [ebp - 0x1c]
0045cd2f call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045cd35 push esi
0045cd36 mov esi, dword ptr [0x804e94] ; rgmain!?match@StringUtil@Ogre@@SA_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@0_N@Z
0045cd3c lea edx, [ebp + 0x28]
0045cd3f push edx
0045cd40 lea eax, [ebp + 0xc]
0045cd43 mov ebx, 1
0045cd48 push eax
0045cd49 mov byte ptr [ebp - 4], 4
0045cd4d mov dword ptr [ebp + 0x64], ebx
0045cd50 call esi
0045cd52 add esp, 0xc
0045cd55 test al, al
0045cd57 jne 0x45cdbd
0045cd59 push 0x819be8 ; '*Radeon*'
0045cd5e lea ecx, [ebp - 0x68]
0045cd61 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045cd67 push 0
0045cd69 lea ecx, [ebp - 0x68]
0045cd6c push ecx
0045cd6d lea edx, [ebp + 0xc]
0045cd70 mov ebx, 3
0045cd75 push edx
0045cd76 mov dword ptr [ebp - 4], 5
0045cd7d mov dword ptr [ebp + 0x64], ebx
0045cd80 call esi
0045cd82 add esp, 0xc
0045cd85 test al, al
0045cd87 jne 0x45cdbd
0045cd89 push 0x819bd8 ; '*ALL-IN-WONDER*'
0045cd8e lea ecx, [ebp - 0x4c]
0045cd91 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045cd97 push 0
0045cd99 lea eax, [ebp - 0x4c]
0045cd9c push eax
0045cd9d lea ecx, [ebp + 0xc]
0045cda0 mov ebx, 7
0045cda5 push ecx
0045cda6 mov dword ptr [ebp - 4], 6
0045cdad mov dword ptr [ebp + 0x64], ebx
0045cdb0 call esi
0045cdb2 add esp, 0xc
0045cdb5 mov byte ptr [ebp + 0x6b], 0
0045cdb9 test al, al
0045cdbb je 0x45cdc1
0045cdbd mov byte ptr [ebp + 0x6b], 1
0045cdc1 mov dword ptr [ebp - 4], 5
0045cdc8 test bl, 4
0045cdcb je 0x45cddc
0045cdcd and ebx, 0xfffffffb
0045cdd0 lea ecx, [ebp - 0x4c]
0045cdd3 mov dword ptr [ebp + 0x64], ebx
0045cdd6 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045cddc mov dword ptr [ebp - 4], 4
0045cde3 test bl, 2
0045cde6 je 0x45cdf7
0045cde8 and ebx, 0xfffffffd
0045cdeb lea ecx, [ebp - 0x68]
0045cdee mov dword ptr [ebp + 0x64], ebx
0045cdf1 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045cdf7 mov dword ptr [ebp - 4], 3
0045cdfe test bl, 1
0045ce01 je 0x45ce0f
0045ce03 lea ecx, [ebp + 0x28]
0045ce06 and ebx, 0xfffffffe
0045ce09 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045ce0f cmp byte ptr [ebp + 0x6b], 0
0045ce13 je 0x45ce1a
0045ce15 lea edi, [ebp]
0045ce18 jmp 0x45ce54
0045ce1a push 0x819bd0 ; '*Intel*'
0045ce1f lea ecx, [ebp + 0x28]
0045ce22 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045ce28 push 0
0045ce2a lea edx, [ebp + 0x28]
0045ce2d push edx
0045ce2e lea eax, [ebp + 0xc]
0045ce31 push eax
0045ce32 mov byte ptr [ebp - 4], 7
0045ce36 call esi
0045ce38 add esp, 0xc
0045ce3b lea ecx, [ebp + 0x28]
0045ce3e mov byte ptr [ebp + 0x6b], al
0045ce41 mov byte ptr [ebp - 4], 3
0045ce45 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045ce4b cmp byte ptr [ebp + 0x6b], 0
0045ce4f je 0x45ce54
0045ce51 lea edi, [ebp + 0x48]
0045ce54 mov eax, dword ptr [ebp + 0x58]
0045ce57 xor ecx, ecx
0045ce59 cmp eax, ecx
0045ce5b jne 0x45cea4
0045ce5d mov eax, dword ptr [ebp + 0x5c]
0045ce60 cmp eax, dword ptr [edi]
0045ce62 jl 0x45ce75
0045ce64 cmp eax, dword ptr [edi + 4]
0045ce67 jge 0x45ce7a
0045ce69 mov byte ptr [ebp + 0x6a], 1
0045ce6d mov dword ptr [0x962f68], ecx
0045ce73 jmp 0x45ceab
0045ce75 cmp eax, dword ptr [edi + 4]
0045ce78 jl 0x45ce8f
0045ce7a cmp eax, dword ptr [edi + 8]
0045ce7d jge 0x45ce92
0045ce7f mov byte ptr [ebp + 0x6a], 1
0045ce83 mov dword ptr [0x962f68], 1
0045ce8d jmp 0x45ceab
0045ce8f cmp eax, dword ptr [edi + 8]
0045ce92 jle 0x45ceab
0045ce94 mov byte ptr [ebp + 0x6a], 1
0045ce98 mov dword ptr [0x962f68], 2
0045cea2 jmp 0x45ceab
0045cea4 cmp eax, 2
0045cea7 setne byte ptr [ebp + 0x6a]
0045ceab mov al, byte ptr [0x96de64]
0045ceb0 mov dl, byte ptr [ebp + 0x6a]
0045ceb3 cmp dl, al
0045ceb5 je 0x45cebe
0045ceb7 mov al, dl
0045ceb9 mov byte ptr [0x96de64], al
0045cebe test al, al
0045cec0 je 0x45ced1
0045cec2 mov edx, dword ptr [ebp + 0x60]
0045cec5 mov eax, dword ptr [edx + 0xb8]
0045cecb mov dword ptr [eax + 0x7f8], ecx
0045ced1 mov byte ptr [ebp - 4], 8
0045ced5 call 0x412d50 ; ?singleton@?$GlobalSettingsItem@VCRenderSettings@@$1?sRenderSettings@@3PADA@RBX@@SAAAVCRen
0045ceda mov eax, dword ptr [eax + 0x138]
0045cee0 sub eax, 0
0045cee3 je 0x45cf62
0045cee5 sub eax, 1
0045cee8 je 0x45cf5b
0045ceea sub eax, 1
0045ceed je 0x45d054
0045cef3 lea eax, [ebp + 0x54]
0045cef6 push eax
0045cef7 call 0x569620 ; ?singleton@StandardOut@RBX@@SA?AV?$shared_ptr@VStandardOut@RBX@@@boost@@XZ
0045cefc add esp, 4
0045ceff mov eax, dword ptr [eax]
0045cf01 push 0x819bb4 ; 'Unknown antialiasing mode'
0045cf06 push 1
0045cf08 push eax
0045cf09 mov byte ptr [ebp - 4], 0xc
0045cf0d call 0x5693a0 ; ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ
0045cf12 mov esi, dword ptr [ebp + 0x58]
0045cf15 add esp, 0xc
0045cf18 mov byte ptr [ebp - 4], 8
0045cf1c test esi, esi
0045cf1e je 0x45d054
0045cf24 lea ecx, [esi + 4]
0045cf27 or edx, 0xffffffff
0045cf2a lock xadd dword ptr [ecx], edx
0045cf2e jne 0x45d054
0045cf34 mov eax, dword ptr [esi]
0045cf36 mov edx, dword ptr [eax + 4]
0045cf39 mov ecx, esi
0045cf3b call edx
0045cf3d lea eax, [esi + 8]
0045cf40 or ecx, 0xffffffff
0045cf43 lock xadd dword ptr [eax], ecx
0045cf47 jne 0x45d054
0045cf4d mov edx, dword ptr [esi]
0045cf4f mov eax, dword ptr [edx + 8]
0045cf52 mov ecx, esi
0045cf54 call eax
0045cf56 jmp 0x45d054
0045cf5b xor edi, edi
0045cf5d jmp 0x45d059
0045cf62 xor ecx, ecx
0045cf64 cmp dword ptr [ebp + 0x5c], 0xbebc200
0045cf6b push 0x819be8 ; '*Radeon*'
0045cf70 setge cl
0045cf73 dec ecx
0045cf74 and ecx, 2
0045cf77 mov edi, ecx
0045cf79 lea ecx, [ebp - 0x4c]
0045cf7c call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045cf82 push 0
0045cf84 lea edx, [ebp - 0x4c]
0045cf87 push edx
0045cf88 lea eax, [ebp + 0xc]
0045cf8b or ebx, 8
0045cf8e push eax
0045cf8f mov byte ptr [ebp - 4], 9
0045cf93 mov dword ptr [ebp + 0x64], ebx
0045cf96 call esi
0045cf98 add esp, 0xc
0045cf9b test al, al
0045cf9d jne 0x45cfff
0045cf9f push 0x819bd8 ; '*ALL-IN-WONDER*'
0045cfa4 lea ecx, [ebp - 0x68]
0045cfa7 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045cfad push 0
0045cfaf lea ecx, [ebp - 0x68]
0045cfb2 push ecx
0045cfb3 lea edx, [ebp + 0xc]
0045cfb6 or ebx, 0x10
0045cfb9 push edx
0045cfba mov dword ptr [ebp - 4], 0xa
0045cfc1 mov dword ptr [ebp + 0x64], ebx
0045cfc4 call esi
0045cfc6 add esp, 0xc
0045cfc9 test al, al
0045cfcb jne 0x45cfff
0045cfcd push 0x819bd0 ; '*Intel*'
0045cfd2 lea ecx, [ebp + 0x28]
0045cfd5 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045cfdb push 0
0045cfdd lea eax, [ebp + 0x28]
0045cfe0 push eax
0045cfe1 lea ecx, [ebp + 0xc]
0045cfe4 or ebx, 0x20
0045cfe7 push ecx
0045cfe8 mov dword ptr [ebp - 4], 0xb
0045cfef mov dword ptr [ebp + 0x64], ebx
0045cff2 call esi
0045cff4 add esp, 0xc
0045cff7 mov byte ptr [ebp + 0x6b], 0
0045cffb test al, al
0045cffd je 0x45d003
0045cfff mov byte ptr [ebp + 0x6b], 1
0045d003 mov dword ptr [ebp - 4], 0xa
0045d00a test bl, 0x20
0045d00d je 0x45d01e
0045d00f and ebx, 0xffffffdf
0045d012 lea ecx, [ebp + 0x28]
0045d015 mov dword ptr [ebp + 0x64], ebx
0045d018 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045d01e mov dword ptr [ebp - 4], 9
0045d025 test bl, 0x10
0045d028 je 0x45d039
0045d02a and ebx, 0xffffffef
0045d02d lea ecx, [ebp - 0x68]
0045d030 mov dword ptr [ebp + 0x64], ebx
0045d033 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045d039 mov dword ptr [ebp - 4], 8
0045d040 test bl, 8
0045d043 je 0x45d04e
0045d045 lea ecx, [ebp - 0x4c]
0045d048 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045d04e cmp byte ptr [ebp + 0x6b], 0
0045d052 je 0x45d059
0045d054 mov edi, 2
0045d059 call 0x427b60 ; ?assertionHook@G3D@@YAP6A_NPBDABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@s
0045d05e sub esp, 0x1c
0045d061 mov edx, esp
0045d063 mov dword ptr [ebp + 0x58], esp
0045d066 push 0x819bb0 ; 'gfx'
0045d06b push edx
0045d06c mov ecx, eax
0045d06e call 0x428050 ; func_00428050
0045d073 mov eax, dword ptr [ebp - 0x20]
0045d076 sub eax, dword ptr [ebp - 0x28]
0045d079 mov ecx, dword ptr [ebp - 0x24]
0045d07c sub ecx, dword ptr [ebp - 0x2c]
0045d07f push edi
0045d080 mov edi, dword ptr [ebp + 0x60]
0045d083 push eax
0045d084 mov eax, dword ptr [edi + 0x20]
0045d087 push ecx
0045d088 xor ecx, ecx
0045d08a mov esi, 3
0045d08f cmp dword ptr [edi + 0x5c], esi
0045d092 push eax
0045d093 setne cl
0045d096 push ecx
0045d097 mov ecx, dword ptr [edi + 0xb8]
0045d09d call 0x67a7e0 ; func_0067a7e0
0045d0a2 mov dword ptr [ebp - 4], esi
0045d0a5 call 0x412d50 ; ?singleton@?$GlobalSettingsItem@VCRenderSettings@@$1?sRenderSettings@@3PADA@RBX@@SAAAVCRen
0045d0aa cmp dword ptr [eax + 0x140], 2
0045d0b1 setne dl
0045d0b4 mov byte ptr [0x962f64], dl
0045d0ba call 0x412d50 ; ?singleton@?$GlobalSettingsItem@VCRenderSettings@@$1?sRenderSettings@@3PADA@RBX@@SAAAVCRen
0045d0bf mov eax, dword ptr [eax + 0x134]
0045d0c5 sub eax, 0
0045d0c8 je 0x45d0d5
0045d0ca sub eax, 1
0045d0cd jne 0x45d0f1
0045d0cf mov byte ptr [ebp + 0x78], 1
0045d0d3 jmp 0x45d0f5
0045d0d5 cmp dword ptr [ebp + 0x5c], 0x5f5e100
0045d0dc jl 0x45d0f1
0045d0de mov eax, dword ptr [edi + 0xb8]
0045d0e4 cmp byte ptr [eax + 0x804], 0
0045d0eb mov byte ptr [ebp + 0x78], 1
0045d0ef je 0x45d0f5
0045d0f1 mov byte ptr [ebp + 0x78], 0
0045d0f5 mov ecx, dword ptr [ebp + 0x78]
0045d0f8 push ecx
0045d0f9 call 0x4d71a0 ; func_004d71a0
0045d0fe push 0
0045d100 call dword ptr [0x804e98] ; rgmain!?setDefaultInterpolationMode@Animation@Ogre@@SAXW4InterpolationMode@12@@Z
0045d106 push 0
0045d108 call dword ptr [0x804e9c] ; rgmain!?setDefaultRotationInterpolationMode@Animation@Ogre@@SAXW4RotationInterpolationMode@12@@Z
0045d10e fld dword ptr [0x819bac]
0045d114 mov edx, dword ptr [edi + 0xb8]
0045d11a fst dword ptr [ebp + 0x44]
0045d11d mov ecx, dword ptr [edx + 4]
0045d120 fst dword ptr [ebp + 0x48]
0045d123 fstp dword ptr [ebp + 0x4c]
0045d126 add esp, 0xc
0045d129 fld1
0045d12b lea eax, [ebp + 0x44]
0045d12e push eax
0045d12f fstp dword ptr [ebp + 0x50]
0045d132 call dword ptr [0x804ea0] ; rgmain!?setAmbientLight@SceneManager@Ogre@@QAEXABVColourValue@2@@Z
0045d138 fld dword ptr [0x819ba8]
0045d13e mov ecx, dword ptr [edi + 0xb8]
0045d144 mov ecx, dword ptr [ecx + 8]
0045d147 sub esp, 0xc
0045d14a fstp dword ptr [esp + 8]
0045d14e fld dword ptr [0x819ba4]
0045d154 fstp dword ptr [esp + 4]
0045d158 fldz
0045d15a fstp dword ptr [esp]
0045d15d call dword ptr [0x804ea4] ; rgmain!?setPosition@Camera@Ogre@@QAEXMMM@Z
0045d163 fldz
0045d165 mov edx, dword ptr [edi + 0xb8]
0045d16b mov ecx, dword ptr [edx + 8]
0045d16e sub esp, 0xc
0045d171 fst dword ptr [esp + 8]
0045d175 fld dword ptr [0x819ba4]
0045d17b fstp dword ptr [esp + 4]
0045d17f fstp dword ptr [esp]
0045d182 call dword ptr [0x804ea8] ; rgmain!?lookAt@Camera@Ogre@@QAEXMMM@Z
0045d188 lea ecx, [ebp + 0xc]
0045d18b mov byte ptr [ebp - 4], 1
0045d18f call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045d195 lea ecx, [ebp - 0x7c]
0045d198 mov byte ptr [ebp - 4], 0
0045d19c call 0x6a13e8 ; ??1CClientDC@@UAE@XZ
0045d1a1 lea ecx, [ebp - 0x9c]
0045d1a7 mov dword ptr [ebp - 4], 0xffffffff
0045d1ae call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045d1b4 mov ecx, dword ptr [ebp - 0xc]
0045d1b7 pop edi
0045d1b8 pop esi
0045d1b9 mov dword ptr fs:[0], ecx
0045d1c0 pop ebx
0045d1c1 add ebp, 0x6c
0045d1c4 mov esp, ebp
0045d1c6 pop ebp
0045d1c7 ret 8
0045d1ca mov esi, dword ptr [ebp + 0x60]
0045d1cd cmp dword ptr [esi + 0x60], 0
0045d1d1 jne 0x45d243
0045d1d3 call 0x412d50 ; ?singleton@?$GlobalSettingsItem@VCRenderSettings@@$1?sRenderSettings@@3PADA@RBX@@SAAAVCRen
0045d1d8 mov ecx, eax
0045d1da call 0x449440 ; func_00449440
0045d1df cmp eax, 1
0045d1e2 jne 0x45d243
0045d1e4 inc dword ptr [esi + 0x60]
0045d1e7 lea eax, [ebp + 0x54]
0045d1ea push eax
0045d1eb call 0x569620 ; ?singleton@StandardOut@RBX@@SA?AV?$shared_ptr@VStandardOut@RBX@@@boost@@XZ
0045d1f0 add esp, 4
0045d1f3 mov ecx, dword ptr [ebp - 0x30]
0045d1f6 mov edx, dword ptr [ecx]
0045d1f8 mov edi, dword ptr [eax]
0045d1fa mov eax, dword ptr [edx + 4]
0045d1fd mov byte ptr [ebp - 4], 0xe
0045d201 call eax
0045d203 push eax
0045d204 push 0x819b78 ; 'Direct3D error: "%s". Trying OpenGL stable.'
0045d209 push 2
0045d20b push edi
0045d20c call 0x5693a0 ; ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ
0045d211 add esp, 0x10
0045d214 lea ecx, [ebp + 0x54]
0045d217 mov byte ptr [ebp - 4], 0xd
0045d21b call 0x600660 ; ??1?$shared_ptr@VChatEnter@@@boost@@QAE@XZ
0045d220 mov ecx, dword ptr [ebp + 0x78]
0045d223 mov edx, dword ptr [ebp + 0x74]
0045d226 push ecx
0045d227 push edx
0045d228 mov ecx, esi
0045d22a mov dword ptr [esi + 0x5c], 2
0045d231 call 0x45d4c0 ; func_0045d4c0
0045d236 mov dword ptr [ebp - 4], 3
0045d23d mov eax, 0x45d188
0045d242 ret
0045d243 call 0x45b0d0 ; func_0045b0d0
0045d248 push 0x819b58 ; 'Graphics failed to initialize'
0045d24d lea ecx, [ebp + 0x28]
0045d250 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0045d256 lea eax, [ebp + 0x28]
0045d259 push eax
0045d25a lea ecx, [ebp - 0x104]
0045d260 mov byte ptr [ebp - 4], 0xf
0045d264 call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
0045d269 push 0x8d1bc8
0045d26e lea ecx, [ebp - 0x104]
0045d274 push ecx
0045d275 call 0x6a158c ; __CxxThrowException@8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
fn_00428050: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_00428050(void* self, int unusedEdx, int a1, int a2);
fn_004d71a0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004d71a0(void* self, int unusedEdx, int a1);
fn_00449440: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
fn_0045b0d0: cdecl (caller pops), 0 arg(s): extern "C" int fn_0045b0d0(void);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
0x00678510: DWORD getVideoMemory()   (defined in OgreVisualEngine.cpp; headers OgreRbx/VisualEngine2008.h, OgreRbxNode/RbxSceneNode2008.h, OgreRbxNode/TwoDManager2008.h)
0x006786c0: VisualEngine::VisualEngine()   (defined in OgreVisualEngine.cpp; headers OgreRbx/VisualEngine2008.h, OgreRbxNode/RbxSceneNode2008.h, OgreRbxNode/TwoDManager2008.h)
0x00407be0: Class& GlobalSettingsItem<Class, ClassName>::singleton()   (defined in AppUnit404Templates.cpp; headers v8datamodel/DebugSettings.h, v8tree/Instance.h, util/Object.h)
0x0067a7e0: void VisualEngine::initialize(int api, HWND hwnd, int width, int height, int antialiasMode, std::string logFile)   (defined in OgreVisualEngine.cpp; headers OgreRbx/VisualEngine2008.h, OgreRbxNode/RbxSceneNode2008.h, OgreRbxNode/TwoDManager2008.h)
0x0045d4c0: void CRobloxWnd::createRenderer(int width, int height)   (defined in CRobloxWndWindow.cpp; headers CRobloxView.h, util/DxUserInput.h, OgreRbx/VisualEngine2008.h)
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_0045cbf0.cpp(49) : error C2027: use of undefined type 'G3D::GWindow'
AutoRecover_0045cbf0.cpp(49) : error C2065: 'Settings' : undeclared identifier
AutoRecover_0045cbf0.cpp(49) : error C2146: syntax error : missing ';' before identifier 'settings'
AutoRecover_0045cbf0.cpp(49) : error C2065: 'settings' : undeclared identifier
AutoRecover_0045cbf0.cpp(50) : error C2065: 'settings' : undeclared identifier
AutoRecover_0045cbf0.cpp(50) : error C2228: left of '.width' must have class/struct/union
AutoRecover_0045cbf0.cpp(51) : error C2065: 'settings' : undeclared identifier
AutoRecover_0045cbf0.cpp(51) : error C2228: left of '.height' must have class/struct/union
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "CRobloxView.h"
#include <string>
#include <stdexcept>
#include <afxwin.h>

// INFERRED: Ogre imports declared locally (VisualEngine2008.h needs OgrePrerequisites.h, not on the include path).
namespace Ogre {
    struct ColourValue { float r, g, b, a; };
    struct StringUtil {
        static __declspec(dllimport) bool match(const std::string& str, const std::string& pattern, bool caseSensitive);
    };
    struct Animation {
        enum InterpolationMode { IM_LINEAR };
        enum RotationInterpolationMode { RIM_LINEAR };
        static __declspec(dllimport) void setDefaultInterpolationMode(InterpolationMode m);
        static __declspec(dllimport) void setDefaultRotationInterpolationMode(RotationInterpolationMode m);
    };
    struct SceneManager { __declspec(dllimport) void setAmbientLight(const ColourValue& c); };
    struct Camera {
        __declspec(dllimport) void setPosition(float x, float y, float z);
        __declspec(dllimport) void lookAt(float x, float y, float z);
    };
}

extern "C" unsigned long fn_00678510(void);                                   // getVideoMemory
extern "C" void* __fastcall fn_006786c0(void* self, int unusedEdx);           // VisualEngine::VisualEngine
extern "C" void* fn_006a0920(int a1);                                         // operator new
extern "C" void* fn_00407be0(void* out);                                      // DebugSettings singleton
extern "C" void* __fastcall fn_005634b0(void* self, int unusedEdx, std::string* ret); // gfxcard()
extern "C" char* fn_00412d50(void);                                           // CRenderSettings singleton
extern "C" int fn_00427b60(void);                                             // G3D::assertionHook
extern "C" int __fastcall fn_00428050(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0067a7e0(void* ve, int unusedEdx, int api, int hwnd, int width, int height, int aa);
extern "C" int __fastcall fn_004d71a0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" int fn_0045b0d0(void);
extern "C" void __fastcall fn_0045d4c0(CRobloxWnd* self, int unusedEdx, int width, int height);
extern "C" void __fastcall fn_0045cbf0(CRobloxWnd* self, int unusedEdx, int width, int height);

// INFERRED: globals at 0x962f68 (aa tier), 0x962f64, 0x96de64
extern int g_aaTier;
extern bool g_flag962f64;
extern bool g_lowQualityFlag;

extern "C" void __fastcall fn_0045cbf0(CRobloxWnd* self, int unusedEdx, int width, int height)
{
    char* base = (char*)self;
    G3D::GWindow::Settings settings;
    settings.width = width;
    settings.height = height;

    CClientDC dc((CWnd*)self);
    RECT rc;
    GetClientRect(*(HWND*)(base + 0x20), &rc);

    int videoMemory = (int)fn_00678510();
    void* mem = fn_006a0920(0x808);
    void* ve = mem ? fn_006786c0(mem, 0) : 0;
    *(void**)(base + 0xb8) = ve;

    std::string gfx;
    char tmp[4];
    fn_005634b0(fn_00407be0(tmp), 0, &gfx);

    // INFERRED: tier thresholds from disassembly (100MB, 200MB, 400MB, 800MB)
    int aaFixed = *(int*)(fn_00412d50() + 0x13c);
    int tiers[3] = { 0xbebc200, 0x17d78400, 0x2faf0800 };
    int lowTiers[3] = { 0x5f5e100, 0xbebc200, 0x17d78400 };
    bool low = Ogre::StringUtil::match(gfx, "*Radeon*", false)
            || Ogre::StringUtil::match(gfx, "*ALL-IN-WONDER*", false);
    bool intel = Ogre::StringUtil::match(gfx, "*Intel*", false);
    bool useLow = low || intel;
    int* t = useLow ? lowTiers : tiers;
    bool lowFlag = false;
    if (aaFixed == 0) {
        if (videoMemory < t[0]) { lowFlag = true; g_aaTier = 0; }
        else if (videoMemory < t[1]) { lowFlag = true; g_aaTier = 1; }
        else if (videoMemory > t[2]) { lowFlag = true; g_aaTier = 2; }
    } else {
        lowFlag = aaFixed != 2;
    }
    if (lowFlag != g_lowQualityFlag) g_lowQualityFlag = lowFlag;
    if (g_lowQualityFlag) *(int*)(*(char**)(base + 0xb8) + 0x7f8) = 0;

    int aa = 0;
    switch (*(int*)(fn_00412d50() + 0x138)) {
    case 0: aa = (videoMemory >= 0xbebc200) ? 2 : 0; break;
    case 1: aa = 0; break;
    case 2: aa = 2; break;
    default:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "Unknown antialiasing mode");
        aa = 2;
        break;
    }

    fn_00428050((void*)fn_00427b60(), 0, (int)"gfx", 0);
    try {
        fn_0067a7e0(ve, 0, *(int*)(base + 0x5c) != 3, *(int*)(base + 0x20),
                    rc.right - rc.left, rc.bottom - rc.top, aa);
        g_flag962f64 = *(int*)(fn_00412d50() + 0x140) != 2;

        int hq;
        switch (*(int*)(fn_00412d50() + 0x134)) {
        case 0:
            hq = videoMemory >= 0x5f5e100 && *(char*)(*(char**)(base + 0xb8) + 0x804) != 0;
            break;
        case 1: hq = 1; break;
        default: hq = 0; break;
        }
        fn_004d71a0(0, 0, hq);
        Ogre::Animation::setDefaultInterpolationMode(Ogre::Animation::IM_LINEAR);
        Ogre::Animation::setDefaultRotationInterpolationMode(Ogre::Animation::RIM_LINEAR);

        Ogre::ColourValue amb = { 0.5f, 0.5f, 0.5f, 1.0f }; // INFERRED: constant at 0x819bac
        (*(Ogre::SceneManager**)(*(char**)(base + 0xb8) + 4))->setAmbientLight(amb);
        (*(Ogre::Camera**)(*(char**)(base + 0xb8) + 8))->setPosition(0.0f, 1.0f, 1.0f);
        (*(Ogre::Camera**)(*(char**)(base + 0xb8) + 8))->lookAt(0.0f, 1.0f, 0.0f);
    }
    catch (std::exception& e) {
        if (*(int*)(base + 0x60) == 0 &&
            fn_00449440(fn_00412d50(), 0) == 1) {
            ++*(int*)(base + 0x60);
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
                "Direct3D error: \"%s\". Trying OpenGL stable.", e.what());
            *(int*)(base + 0x5c) = 2;
            fn_0045d4c0(self, 0, width, height);
            return;
        }
        fn_0045b0d0();
        throw std::runtime_error(std::string("Graphics failed to initialize"));
    }
}

```
Fix and answer with the full corrected file in one cpp fenced block.