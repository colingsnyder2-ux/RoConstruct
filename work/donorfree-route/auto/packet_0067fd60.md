You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0067fd60 at 0x0067fd60   (demangled: ?)
Target ABI from its own code: __thiscall, 3 stack argument dword(s) (ret 12). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0067fd60 push -1
0067fd62 push 0x7ddba1
0067fd67 mov eax, dword ptr fs:[0]
0067fd6d push eax
0067fd6e mov dword ptr fs:[0], esp
0067fd75 sub esp, 0x120
0067fd7b push ebx
0067fd7c push ebp
0067fd7d push esi
0067fd7e mov esi, ecx
0067fd80 push edi
0067fd81 lea ecx, [esi + 4]
0067fd84 mov dword ptr [esp + 0xd8], esi
0067fd8b mov dword ptr [esi], 0x84e56c
0067fd91 call dword ptr [0x804c88] ; rgmain!??0TexturePtr@Ogre@@QAE@XZ
0067fd97 xor ebx, ebx
0067fd99 lea ecx, [esi + 0x10]
0067fd9c mov dword ptr [esp + 0x138], ebx
0067fda3 call dword ptr [0x804c88] ; rgmain!??0TexturePtr@Ogre@@QAE@XZ
0067fda9 lea ecx, [esi + 0x1c]
0067fdac mov byte ptr [esp + 0x138], 1
0067fdb4 call dword ptr [0x804c88] ; rgmain!??0TexturePtr@Ogre@@QAE@XZ
0067fdba lea ecx, [esi + 0x28]
0067fdbd mov byte ptr [esp + 0x138], 2
0067fdc5 call dword ptr [0x804c88] ; rgmain!??0TexturePtr@Ogre@@QAE@XZ
0067fdcb lea ecx, [esi + 0x54]
0067fdce mov byte ptr [esp + 0x138], 3
0067fdd6 call dword ptr [0x804300] ; rgmain!??0MaterialPtr@Ogre@@QAE@XZ
0067fddc lea ecx, [esi + 0x60]
0067fddf mov byte ptr [esp + 0x138], 4
0067fde7 call dword ptr [0x804300] ; rgmain!??0MaterialPtr@Ogre@@QAE@XZ
0067fded lea ecx, [esi + 0x6c]
0067fdf0 mov byte ptr [esp + 0x138], 5
0067fdf8 call dword ptr [0x804300] ; rgmain!??0MaterialPtr@Ogre@@QAE@XZ
0067fdfe lea ecx, [esi + 0x78]
0067fe01 mov byte ptr [esp + 0x138], 6
0067fe09 call dword ptr [0x804300] ; rgmain!??0MaterialPtr@Ogre@@QAE@XZ
0067fe0f push 4
0067fe11 mov byte ptr [esp + 0x13c], 7
0067fe19 mov byte ptr [esi + 0x84], bl
0067fe1f lea edi, [esi + 0x88]
0067fe25 call 0x6a0920 ; func_006a0920
0067fe2a add esp, 4
0067fe2d cmp eax, ebx
0067fe2f je 0x67fe35
0067fe31 mov dword ptr [eax], edi
0067fe33 jmp 0x67fe37
0067fe35 xor eax, eax
0067fe37 mov dword ptr [edi], eax
0067fe39 mov dword ptr [edi + 0xc], ebx
0067fe3c mov dword ptr [edi + 0x10], ebx
0067fe3f mov dword ptr [edi + 0x14], ebx
0067fe42 push 4
0067fe44 mov byte ptr [esp + 0x13c], 9
0067fe4c lea edi, [esi + 0xa0]
0067fe52 call 0x6a0920 ; func_006a0920
0067fe57 add esp, 4
0067fe5a cmp eax, ebx
0067fe5c je 0x67fe62
0067fe5e mov dword ptr [eax], edi
0067fe60 jmp 0x67fe64
0067fe62 xor eax, eax
0067fe64 mov dword ptr [edi], eax
0067fe66 mov dword ptr [edi + 0xc], ebx
0067fe69 mov dword ptr [edi + 0x10], ebx
0067fe6c mov dword ptr [edi + 0x14], ebx
0067fe6f mov al, byte ptr [esp + 0x148]
0067fe76 mov byte ptr [esp + 0x138], 0xb
0067fe7e mov byte ptr [esi + 0xb8], al
0067fe84 test al, al
0067fe86 je 0x681143
0067fe8c push 0x8163c4 ; 'General'
0067fe91 lea ecx, [esp + 0x74]
0067fe95 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0067fe9b mov ebp, dword ptr [0x804c44] ; rgmain!?getSingleton@TextureManager@Ogre@@SAAAV12@XZ
0067fea1 mov byte ptr [esp + 0x138], 0xc
0067fea9 call ebp
0067feab mov edi, dword ptr [0x8023e4] ; MSVCP90!??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z
0067feb1 mov ebx, eax
0067feb3 mov eax, dword ptr [esp + 0x144]
0067feba push 0x84e764 ; 'moon.jpg'
0067febf push eax
0067fec0 lea ecx, [esp + 0x58]
0067fec4 push ecx
0067fec5 call edi
0067fec7 add esp, 0xc
0067feca fld1
0067fecc mov edx, dword ptr [ebx]
0067fece mov edx, dword ptr [edx + 0x7c]
0067fed1 push 0
0067fed3 push 0
0067fed5 push ecx
0067fed6 fstp dword ptr [esp]
0067fed9 push -1
0067fedb push 2
0067fedd lea ecx, [esp + 0x84]
0067fee4 push ecx
0067fee5 push eax
0067fee6 lea eax, [esp + 0x5c]
0067feea push eax
0067feeb mov ecx, ebx
0067feed mov byte ptr [esp + 0x158], 0xd
0067fef5 call edx
0067fef7 push eax
0067fef8 lea ecx, [esi + 0x10]
0067fefb mov byte ptr [esp + 0x13c], 0xe
0067ff03 call dword ptr [0x804614] ; rgmain!??4TexturePtr@Ogre@@QAEAAV01@ABV01@@Z
0067ff09 lea ecx, [esp + 0x40]
0067ff0d mov byte ptr [esp + 0x138], 0xd
0067ff15 call dword ptr [0x804c8c] ; rgmain!??1TexturePtr@Ogre@@UAE@XZ
0067ff1b lea ecx, [esp + 0x50]
0067ff1f mov byte ptr [esp + 0x138], 0xc
0067ff27 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0067ff2d lea ecx, [esp + 0x70]
0067ff31 mov byte ptr [esp + 0x138], 0xb
0067ff39 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0067ff3f push 0x8163c4 ; 'General'
0067ff44 lea ecx, [esp + 0x74]
0067ff48 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0067ff4e mov byte ptr [esp + 0x138], 0xf
0067ff56 call ebp
0067ff58 mov ebx, eax
0067ff5a mov eax, dword ptr [esp + 0x144]
0067ff61 push 0x84e75c ; 'sun.jpg'
0067ff66 push eax
0067ff67 lea ecx, [esp + 0x58]
0067ff6b push ecx
0067ff6c call edi
0067ff6e add esp, 0xc
0067ff71 fld1
0067ff73 mov edx, dword ptr [ebx]
0067ff75 mov edx, dword ptr [edx + 0x7c]
0067ff78 push 0
0067ff7a push 0
0067ff7c push ecx
0067ff7d fstp dword ptr [esp]
0067ff80 push -1
0067ff82 push 2
0067ff84 lea ecx, [esp + 0x84]
0067ff8b push ecx
0067ff8c push eax
0067ff8d lea eax, [esp + 0x5c]
0067ff91 push eax
0067ff92 mov ecx, ebx
0067ff94 mov byte ptr [esp + 0x158], 0x10
0067ff9c call edx
0067ff9e push eax
0067ff9f lea ecx, [esi + 4]
0067ffa2 mov byte ptr [esp + 0x13c], 0x11
0067ffaa call dword ptr [0x804614] ; rgmain!??4TexturePtr@Ogre@@QAEAAV01@ABV01@@Z
0067ffb0 lea ecx, [esp + 0x40]
0067ffb4 mov byte ptr [esp + 0x138], 0x10
0067ffbc call dword ptr [0x804c8c] ; rgmain!??1TexturePtr@Ogre@@UAE@XZ
0067ffc2 lea ecx, [esp + 0x50]
0067ffc6 mov byte ptr [esp + 0x138], 0xf
0067ffce call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0067ffd4 lea ecx, [esp + 0x70]
0067ffd8 mov byte ptr [esp + 0x138], 0xb
0067ffe0 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0067ffe6 push 0x8163c4 ; 'General'
0067ffeb lea ecx, [esp + 0x74]
0067ffef call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
0067fff5 mov byte ptr [esp + 0x138], 0x12
0067fffd call ebp
0067ffff mov ebp, eax
00680001 mov eax, dword ptr [esp + 0x144]
00680008 push 0x84e74c ; 'sun-rays.jpg'
0068000d push eax
0068000e lea ecx, [esp + 0x58]
00680012 push ecx
00680013 call edi
00680015 add esp, 0xc
00680018 fld1
0068001a mov edx, dword ptr [ebp]
0068001d mov edx, dword ptr [edx + 0x7c]
00680020 push 0
00680022 push 0
00680024 push ecx
00680025 fstp dword ptr [esp]
00680028 push -1
0068002a push 2
0068002c lea ecx, [esp + 0x84]
00680033 push ecx
00680034 push eax
00680035 lea eax, [esp + 0x5c]
00680039 mov bl, 0x13
0068003b push eax
0068003c mov ecx, ebp
0068003e mov byte ptr [esp + 0x158], bl
00680045 call edx
00680047 push eax
00680048 lea ecx, [esi + 0x28]
0068004b mov byte ptr [esp + 0x13c], 0x14
00680053 call dword ptr [0x804614] ; rgmain!??4TexturePtr@Ogre@@QAEAAV01@ABV01@@Z
00680059 lea ecx, [esp + 0x40]
0068005d mov byte ptr [esp + 0x138], bl
00680064 call dword ptr [0x804c8c] ; rgmain!??1TexturePtr@Ogre@@UAE@XZ
0068006a lea ecx, [esp + 0x50]
0068006e mov byte ptr [esp + 0x138], 0x12
00680076 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0068007c lea ecx, [esp + 0x70]
00680080 mov byte ptr [esp + 0x138], 0xb
00680088 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0068008e mov ebx, dword ptr [esp + 0x140]
00680095 push 0x8163c4 ; 'General'
0068009a lea ecx, [esp + 0x74]
0068009e lea ebp, [ebx + 4]
006800a1 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
006800a7 mov byte ptr [esp + 0x138], 0x15
006800af call dword ptr [0x804e60] ; rgmain!?getSingleton@MaterialManager@Ogre@@SAAAV12@XZ
006800b5 push 0x84e744 ; 'sunMatl'
006800ba mov dword ptr [esp + 0x20], eax
006800be lea eax, [esp + 0x54]
006800c2 push ebp
006800c3 push eax
006800c4 call edi
006800c6 add esp, 0xc
006800c9 mov ecx, dword ptr [esp + 0x1c]
006800cd mov edx, dword ptr [ecx]
006800cf push 0
006800d1 mov byte ptr [esp + 0x13c], 0x16
006800d9 push 0
006800db mov edx, dword ptr [edx + 0x10]
006800de push 0
006800e0 lea ecx, [esp + 0x7c]
006800e4 push ecx
006800e5 mov ecx, dword ptr [esp + 0x2c]
006800e9 push eax
006800ea lea eax, [esp + 0x3c]
006800ee push eax
006800ef call edx
006800f1 push eax
006800f2 lea ecx, [esi + 0x54]
006800f5 mov byte ptr [esp + 0x13c], 0x17
006800fd call dword ptr [0x804268] ; rgmain!??4MaterialPtr@Ogre@@QAEAAV01@ABV?$SharedPtr@VResource@Ogre@@@1@@Z
00680103 mov eax, dword ptr [esp + 0x30]
00680107 mov byte ptr [esp + 0x138], 0x16
0068010f mov dword ptr [esp + 0x28], 0x826bc4
00680117 test eax, eax
00680119 je 0x680133
0068011b dec dword ptr [eax]
0068011d mov eax, dword ptr [esp + 0x30]
00680121 cmp dword ptr [eax], 0
00680124 jne 0x680133
00680126 mov edx, dword ptr [esp + 0x28]
0068012a mov eax, dword ptr [edx + 4]
0068012d lea ecx, [esp + 0x28]
00680131 call eax
00680133 lea ecx, [esp + 0x50]
00680137 mov byte ptr [esp + 0x138], 0x15
0068013f call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680145 lea ecx, [esp + 0x70]
00680149 mov byte ptr [esp + 0x138], 0xb
00680151 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680157 mov ecx, dword ptr [esi + 0x58]
0068015a push 0
0068015c push 0
0068015e call dword ptr [0x8045e0] ; rgmain!?setSceneBlending@Material@Ogre@@QAEXW4SceneBlendFactor@2@0@Z
00680164 mov ecx, dword ptr [esi + 0x58]
00680167 push 0
00680169 push 0
0068016b call dword ptr [0x80426c] ; rgmain!?getTechnique@Material@Ogre@@QAEPAVTechnique@2@G@Z
00680171 mov ecx, eax
00680173 call dword ptr [0x804270] ; rgmain!?getPass@Technique@Ogre@@QAEPAVPass@2@G@Z
00680179 mov ecx, eax
0068017b call dword ptr [0x804610] ; rgmain!?createTextureUnitState@Pass@Ogre@@QAEPAVTextureUnitState@2@XZ
00680181 fldz
00680183 mov edx, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
00680189 push ecx
0068018a fstp dword ptr [esp]
0068018d push edx
0068018e push edx
0068018f push 0
00680191 push 1
00680193 push 2
00680195 mov ecx, eax
00680197 mov dword ptr [esp + 0x30], eax
0068019b call dword ptr [0x804608] ; rgmain!?setColourOperationEx@TextureUnitState@Ogre@@QAEXW4LayerBlendOperationEx@2@W4LayerBlendSource@2@1ABVColourValue@2@2M@Z
006801a1 fldz
006801a3 mov ecx, dword ptr [esp + 0x18]
006801a7 sub esp, 0xc
006801aa fstp dword ptr [esp + 8]
006801ae fld1
006801b0 fst dword ptr [esp + 4]
006801b4 fstp dword ptr [esp]
006801b7 push 0
006801b9 push 1
006801bb push 2
006801bd call dword ptr [0x804604] ; rgmain!?setAlphaOperation@TextureUnitState@Ogre@@QAEXW4LayerBlendOperationEx@2@W4LayerBlendSource@2@1MMM@Z
006801c3 mov eax, dword ptr [esi + 8]
006801c6 mov ecx, dword ptr [esp + 0x18]
006801ca push 2
006801cc add eax, 0x24
006801cf push eax
006801d0 call dword ptr [0x80430c] ; rgmain!?setTextureName@TextureUnitState@Ogre@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4TextureType@2@@Z
006801d6 mov ecx, dword ptr [esi + 0x58]
006801d9 push 0
006801db call dword ptr [0x804600] ; rgmain!?setDepthWriteEnabled@Material@Ogre@@QAEX_N@Z
006801e1 mov ecx, dword ptr [esi + 0x58]
006801e4 push 0
006801e6 call dword ptr [0x804c1c] ; rgmain!?setLightingEnabled@Material@Ogre@@QAEX_N@Z
006801ec push 0x84e738 ; 'sunRaysMatl'
006801f1 lea ecx, [esp + 0x54]
006801f5 push ebp
006801f6 push ecx
006801f7 call edi
006801f9 add esp, 0xc
006801fc mov edx, dword ptr [0x8045fc] ; rgmain!?BLANK@StringUtil@Ogre@@2V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@B
00680202 mov ecx, dword ptr [esi + 0x58]
00680205 push edx
00680206 push 0
00680208 push eax
00680209 lea eax, [esp + 0x4c]
0068020d push eax
0068020e mov byte ptr [esp + 0x148], 0x18
00680216 call dword ptr [0x8045f8] ; rgmain!?clone@Material@Ogre@@QBE?AVMaterialPtr@2@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@_N0@Z
0068021c push eax
0068021d lea ecx, [esi + 0x60]
00680220 mov byte ptr [esp + 0x13c], 0x19
00680228 call dword ptr [0x8045f4] ; rgmain!??4MaterialPtr@Ogre@@QAEAAV01@ABV01@@Z
0068022e lea ecx, [esp + 0x40]
00680232 mov byte ptr [esp + 0x138], 0x18
0068023a call dword ptr [0x804e70] ; rgmain!??1MaterialPtr@Ogre@@UAE@XZ
00680240 lea ecx, [esp + 0x50]
00680244 mov byte ptr [esp + 0x138], 0xb
0068024c call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680252 mov eax, dword ptr [esi + 0x2c]
00680255 mov ecx, dword ptr [esi + 0x64]
00680258 push 2
0068025a add eax, 0x24
0068025d push eax
0068025e push 0
00680260 push 0
00680262 push 0
00680264 call dword ptr [0x80426c] ; rgmain!?getTechnique@Material@Ogre@@QAEPAVTechnique@2@G@Z
0068026a mov ecx, eax
0068026c call dword ptr [0x804270] ; rgmain!?getPass@Technique@Ogre@@QAEPAVPass@2@G@Z
00680272 mov ecx, eax
00680274 call dword ptr [0x804310] ; rgmain!?getTextureUnitState@Pass@Ogre@@QAEPAVTextureUnitState@2@G@Z
0068027a mov ecx, eax
0068027c call dword ptr [0x80430c] ; rgmain!?setTextureName@TextureUnitState@Ogre@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4TextureType@2@@Z
00680282 push 0x8163c4 ; 'General'
00680287 lea ecx, [esp + 0x74]
0068028b call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
00680291 mov byte ptr [esp + 0x138], 0x1a
00680299 call dword ptr [0x804e60] ; rgmain!?getSingleton@MaterialManager@Ogre@@SAAAV12@XZ
0068029f push 0x84e72c ; 'moonMatl'
006802a4 lea ecx, [esp + 0x54]
006802a8 push ebp
006802a9 push ecx
006802aa mov dword ptr [esp + 0x28], eax
006802ae call edi
006802b0 add esp, 0xc
006802b3 mov edx, dword ptr [esp + 0x1c]
006802b7 mov edx, dword ptr [edx]
006802b9 mov edx, dword ptr [edx + 0x10]
006802bc push 0
006802be push 0
006802c0 push 0
006802c2 lea ecx, [esp + 0x7c]
006802c6 push ecx
006802c7 mov ecx, dword ptr [esp + 0x2c]
006802cb push eax
006802cc lea eax, [esp + 0x3c]
006802d0 push eax
006802d1 mov byte ptr [esp + 0x150], 0x1b
006802d9 call edx
006802db push eax
006802dc lea ecx, [esi + 0x6c]
006802df mov byte ptr [esp + 0x13c], 0x1c
006802e7 call dword ptr [0x804268] ; rgmain!??4MaterialPtr@Ogre@@QAEAAV01@ABV?$SharedPtr@VResource@Ogre@@@1@@Z
006802ed mov eax, dword ptr [esp + 0x30]
006802f1 mov byte ptr [esp + 0x138], 0x1b
006802f9 mov dword ptr [esp + 0x28], 0x826bc4
00680301 test eax, eax
00680303 je 0x68031d
00680305 dec dword ptr [eax]
00680307 mov eax, dword ptr [esp + 0x30]
0068030b cmp dword ptr [eax], 0
0068030e jne 0x68031d
00680310 mov edx, dword ptr [esp + 0x28]
00680314 mov eax, dword ptr [edx + 4]
00680317 lea ecx, [esp + 0x28]
0068031b call eax
0068031d lea ecx, [esp + 0x50]
00680321 mov byte ptr [esp + 0x138], 0x1a
00680329 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0068032f lea ecx, [esp + 0x70]
00680333 mov byte ptr [esp + 0x138], 0xb
0068033b call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680341 mov ecx, dword ptr [esi + 0x70]
00680344 push 0
00680346 push 7
00680348 call dword ptr [0x8045e0] ; rgmain!?setSceneBlending@Material@Ogre@@QAEXW4SceneBlendFactor@2@0@Z
0068034e mov ecx, dword ptr [esi + 0x70]
00680351 push 0
00680353 push 0
00680355 call dword ptr [0x80426c] ; rgmain!?getTechnique@Material@Ogre@@QAEPAVTechnique@2@G@Z
0068035b mov ecx, eax
0068035d call dword ptr [0x804270] ; rgmain!?getPass@Technique@Ogre@@QAEPAVPass@2@G@Z
00680363 mov ecx, eax
00680365 call dword ptr [0x804610] ; rgmain!?createTextureUnitState@Pass@Ogre@@QAEPAVTextureUnitState@2@XZ
0068036b fldz
0068036d mov edx, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
00680373 push ecx
00680374 fstp dword ptr [esp]
00680377 push edx
00680378 push edx
00680379 push 0
0068037b push 1
0068037d push 2
0068037f mov ecx, eax
00680381 mov dword ptr [esp + 0x30], eax
00680385 call dword ptr [0x804608] ; rgmain!?setColourOperationEx@TextureUnitState@Ogre@@QAEXW4LayerBlendOperationEx@2@W4LayerBlendSource@2@1ABVColourValue@2@2M@Z
0068038b fldz
0068038d mov ecx, dword ptr [esp + 0x18]
00680391 sub esp, 0xc
00680394 fstp dword ptr [esp + 8]
00680398 fld1
0068039a fst dword ptr [esp + 4]
0068039e fstp dword ptr [esp]
006803a1 push 0
006803a3 push 1
006803a5 push 2
006803a7 call dword ptr [0x804604] ; rgmain!?setAlphaOperation@TextureUnitState@Ogre@@QAEXW4LayerBlendOperationEx@2@W4LayerBlendSource@2@1MMM@Z
006803ad mov eax, dword ptr [esi + 0x14]
006803b0 mov ecx, dword ptr [esp + 0x18]
006803b4 push 2
006803b6 add eax, 0x24
006803b9 push eax
006803ba call dword ptr [0x80430c] ; rgmain!?setTextureName@TextureUnitState@Ogre@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4TextureType@2@@Z
006803c0 mov eax, dword ptr [esi + 0x14]
006803c3 mov ecx, dword ptr [esp + 0x18]
006803c7 push 2
006803c9 add eax, 0x24
006803cc push eax
006803cd call dword ptr [0x80430c] ; rgmain!?setTextureName@TextureUnitState@Ogre@@QAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4TextureType@2@@Z
006803d3 mov ecx, dword ptr [esi + 0x70]
006803d6 push 0
006803d8 call dword ptr [0x804600] ; rgmain!?setDepthWriteEnabled@Material@Ogre@@QAEX_N@Z
006803de mov ecx, dword ptr [esi + 0x70]
006803e1 push 0
006803e3 call dword ptr [0x804c1c] ; rgmain!?setLightingEnabled@Material@Ogre@@QAEX_N@Z
006803e9 push 0x84e728 ; 'sun'
006803ee lea ecx, [esp + 0x54]
006803f2 push ebp
006803f3 push ecx
006803f4 call edi
006803f6 add esp, 0xc
006803f9 mov edx, dword ptr [ebx]
006803fb push 1
006803fd push eax
006803fe mov eax, dword ptr [edx + 0x1cc]
00680404 mov ecx, ebx
00680406 mov byte ptr [esp + 0x140], 0x1d
0068040e call eax
00680410 lea ecx, [esp + 0x50]
00680414 mov dword ptr [esi + 0x34], eax
00680417 mov byte ptr [esp + 0x138], 0xb
0068041f call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680425 fld dword ptr [0x819dcc]
0068042b mov ecx, dword ptr [esi + 0x34]
0068042e mov edx, dword ptr [ecx]
00680430 sub esp, 8
00680433 mov eax, dword ptr [edx + 0x114]
00680439 fst dword ptr [esp + 4]
0068043d fstp dword ptr [esp]
00680440 call eax
00680442 mov ecx, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
00680448 mov edx, dword ptr [0x804488] ; rgmain!?ZERO@Vector3@Ogre@@2V12@B
0068044e push ecx
0068044f mov ecx, dword ptr [esi + 0x34]
00680452 push edx
00680453 call dword ptr [0x8045f0] ; rgmain!?createBillboard@BillboardSet@Ogre@@QAEPAVBillboard@2@ABVVector3@2@ABVColourValue@2@@Z
00680459 mov eax, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
0068045e mov ecx, dword ptr [0x804488] ; rgmain!?ZERO@Vector3@Ogre@@2V12@B
00680464 push eax
00680465 push ecx
00680466 mov ecx, dword ptr [esi + 0x34]
00680469 call dword ptr [0x8045f0] ; rgmain!?createBillboard@BillboardSet@Ogre@@QAEPAVBillboard@2@ABVVector3@2@ABVColourValue@2@@Z
0068046f mov edx, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
00680475 mov eax, dword ptr [0x804488] ; rgmain!?ZERO@Vector3@Ogre@@2V12@B
0068047a mov ecx, dword ptr [esi + 0x34]
0068047d push edx
0068047e push eax
0068047f call dword ptr [0x8045f0] ; rgmain!?createBillboard@BillboardSet@Ogre@@QAEPAVBillboard@2@ABVVector3@2@ABVColourValue@2@@Z
00680485 push 0x84e744 ; 'sunMatl'
0068048a lea ecx, [esp + 0x54]
0068048e push ebp
0068048f push ecx
00680490 call edi
00680492 add esp, 0xc
00680495 mov ecx, dword ptr [esi + 0x34]
00680498 mov edx, dword ptr [ecx]
0068049a push eax
0068049b mov eax, dword ptr [edx + 0x128]
006804a1 mov byte ptr [esp + 0x13c], 0x1e
006804a9 call eax
006804ab lea ecx, [esp + 0x50]
006804af mov byte ptr [esp + 0x138], 0xb
006804b7 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
006804bd push 0x84e720 ; 'sunRays'
006804c2 lea ecx, [esp + 0x54]
006804c6 push ebp
006804c7 push ecx
006804c8 call edi
006804ca add esp, 0xc
006804cd mov edx, dword ptr [ebx]
006804cf push 1
006804d1 push eax
006804d2 mov eax, dword ptr [edx + 0x1cc]
006804d8 mov ecx, ebx
006804da mov byte ptr [esp + 0x140], 0x1f
006804e2 call eax
006804e4 lea ecx, [esp + 0x50]
006804e8 mov dword ptr [esi + 0x3c], eax
006804eb mov byte ptr [esp + 0x138], 0xb
006804f3 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
006804f9 fld dword ptr [0x819dcc]
006804ff mov ecx, dword ptr [esi + 0x3c]
00680502 mov edx, dword ptr [ecx]
00680504 mov eax, dword ptr [edx + 0x114]
0068050a sub esp, 8
0068050d fst dword ptr [esp + 4]
00680511 fstp dword ptr [esp]
00680514 call eax
00680516 mov ecx, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
0068051c mov edx, dword ptr [0x804488] ; rgmain!?ZERO@Vector3@Ogre@@2V12@B
00680522 push ecx
00680523 mov ecx, dword ptr [esi + 0x3c]
00680526 push edx
00680527 call dword ptr [0x8045f0] ; rgmain!?createBillboard@BillboardSet@Ogre@@QAEPAVBillboard@2@ABVVector3@2@ABVColourValue@2@@Z
0068052d push 0x84e738 ; 'sunRaysMatl'
00680532 lea eax, [esp + 0x54]
00680536 push ebp
00680537 push eax
00680538 call edi
0068053a add esp, 0xc
0068053d mov ecx, dword ptr [esi + 0x3c]
00680540 mov edx, dword ptr [ecx]
00680542 mov byte ptr [esp + 0x138], 0x20
0068054a push eax
0068054b mov eax, dword ptr [edx + 0x128]
00680551 call eax
00680553 lea ecx, [esp + 0x50]
00680557 mov byte ptr [esp + 0x138], 0xb
0068055f call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680565 push 0x84e718 ; 'moon'
0068056a lea ecx, [esp + 0x54]
0068056e push ebp
0068056f push ecx
00680570 call edi
00680572 add esp, 0xc
00680575 mov edx, dword ptr [ebx]
00680577 push 1
00680579 push eax
0068057a mov eax, dword ptr [edx + 0x1cc]
00680580 mov ecx, ebx
00680582 mov byte ptr [esp + 0x140], 0x21
0068058a call eax
0068058c lea ecx, [esp + 0x50]
00680590 mov dword ptr [esi + 0x38], eax
00680593 mov byte ptr [esp + 0x138], 0xb
0068059b call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
006805a1 fld dword ptr [0x847a98]
006805a7 mov ecx, dword ptr [esi + 0x38]
006805aa mov edx, dword ptr [ecx]
006805ac mov eax, dword ptr [edx + 0x114]
006805b2 sub esp, 8
006805b5 fst dword ptr [esp + 4]
006805b9 fstp dword ptr [esp]
006805bc call eax
006805be mov ecx, dword ptr [0x80460c] ; rgmain!?White@ColourValue@Ogre@@2V12@B
006805c4 mov edx, dword ptr [0x804488] ; rgmain!?ZERO@Vector3@Ogre@@2V12@B
006805ca push ecx
006805cb mov ecx, dword ptr [esi + 0x38]
006805ce push edx
006805cf call dword ptr [0x8045f0] ; rgmain!?createBillboard@BillboardSet@Ogre@@QAEPAVBillboard@2@ABVVector3@2@ABVColourValue@2@@Z
006805d5 push 0x84e72c ; 'moonMatl'
006805da lea eax, [esp + 0x54]
006805de push ebp
006805df push eax
006805e0 call edi
006805e2 add esp, 0xc
006805e5 mov ecx, dword ptr [esi + 0x38]
006805e8 mov edx, dword ptr [ecx]
006805ea push eax
006805eb mov eax, dword ptr [edx + 0x128]
006805f1 mov byte ptr [esp + 0x13c], 0x22
006805f9 call eax
006805fb lea ecx, [esp + 0x50]
006805ff mov byte ptr [esp + 0x138], 0xb
00680607 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0068060d push 0x84e710 ; 'skyNode'
00680612 lea ecx, [esp + 0x54]
00680616 push ebp
00680617 push ecx
00680618 call edi
0068061a add esp, 0xc
0068061d mov edx, dword ptr [ebx]
0068061f push eax
00680620 mov eax, dword ptr [edx + 0xa8]
00680626 mov ecx, ebx
00680628 mov byte ptr [esp + 0x13c], 0x23
00680630 call eax
00680632 lea ecx, [esp + 0x50]
00680636 mov dword ptr [esi + 0x4c], eax
00680639 mov byte ptr [esp + 0x138], 0xb
00680641 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00680647 push 0x84e708 ; 'sunNode'
0068064c lea ecx, [esp + 0x54]
00680650 push ebp
00680651 push ecx
00680652 call edi
00680654 add esp, 0xc
00680657 mov dword ptr [esp + 0x1c], eax
0068065b mov
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
fn_0067fc70: __thiscall member helper (ecx = object) taking 4 stack arg(s): extern "C" int __fastcall fn_0067fc70(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
fn_004c7d20: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004c7d20(void* self, int unusedEdx, int a1, int a2);
fn_00518650: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00518650(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_0067fd60.cpp(8) : fatal error C1083: Cannot open include file: 'OgreTexture.h': No such file or directory
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: partial draft. The disassembly was truncated at 0x68065b, so this
// covers only the constructor prologue and the first part of the body. It is
// unverified and has not been compiled or diffed.
// INFERRED: the target looks like a sky-object constructor (vtable 0x84e56c).
// Its args are (scene/ctx, flag, Ogre::SceneManager* sm). The class name is unknown.
#include <string>
#include <OgreTexture.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTextureManager.h>
#include <OgreSceneManager.h>
#include <OgreBillboardSet.h>

extern "C" int fn_006a0920(int a1);

struct SkyList { void* head; int a, b, c; }; // INFERRED: 0x14-byte list/map header at +0x88 and +0xa0

struct SkyObj {
    void* vtbl;                       // +0x00
    Ogre::TexturePtr sunRaysTex;      // +0x04 (set to sun.jpg)
    Ogre::TexturePtr moonTex;         // +0x10 (set to moon.jpg)
    Ogre::TexturePtr tex2;            // +0x1c
    Ogre::TexturePtr sunTex;          // +0x28 (set to sun-rays.jpg)
    char pad0[0x54 - 0x34];
    Ogre::MaterialPtr sunMatl;        // +0x54
    Ogre::MaterialPtr sunRaysMatl;    // +0x60
    Ogre::MaterialPtr moonMatl;       // +0x6c
    Ogre::MaterialPtr matl3;          // +0x78
    bool flag84;                      // +0x84
    char pad1[3];
    SkyList listA;                    // +0x88
    SkyList listB;                    // +0xa0
    bool flagB8;                      // +0xb8
};

extern "C" SkyObj* __fastcall fn_0067fd60(SkyObj* self, int unusedEdx, int ctx, bool flag, Ogre::SceneManager* sm)
{
    // INFERRED: the ret 12 stack args are in this order, but their types are guesses
    new (&self->sunRaysTex) Ogre::TexturePtr();
    new (&self->moonTex) Ogre::TexturePtr();
    new (&self->tex2) Ogre::TexturePtr();
    new (&self->sunTex) Ogre::TexturePtr();
    new (&self->sunMatl) Ogre::MaterialPtr();
    new (&self->sunRaysMatl) Ogre::MaterialPtr();
    new (&self->moonMatl) Ogre::MaterialPtr();
    new (&self->matl3) Ogre::MaterialPtr();
    self->flag84 = false;

    SkyList* l = &self->listA;
    void* n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    l = &self->listB;
    n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    self->flagB8 = flag;
    if (flag) {
        // INFERRED: the rest (texture loads for moon.jpg/sun.jpg/sun-rays.jpg, the
        // sunMatl/sunRaysMatl/moonMatl materials, the sun/sunRays/moon billboard
        // sets and the skyNode/sunNode scene nodes) is cut off in the disassembly.
        Ogre::TextureManager& tm = Ogre::TextureManager::getSingleton();
        self->moonTex = tm.load("moon.jpg", "General");
        self->sunRaysTex = tm.load("sun.jpg", "General");
        self->sunTex = tm.load("sun-rays.jpg", "General");
    }
    return self;
}

```
Fix and answer with the full corrected file in one cpp fenced block.