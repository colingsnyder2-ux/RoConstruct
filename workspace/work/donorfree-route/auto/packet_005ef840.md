You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005ef840 at 0x005ef840   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ef840 push -1
005ef842 push 0x7d71b3
005ef847 mov eax, dword ptr fs:[0]
005ef84d push eax
005ef84e mov dword ptr fs:[0], esp
005ef855 sub esp, 0x9c
005ef85b push ebx
005ef85c push esi
005ef85d push edi
005ef85e xor edi, edi
005ef860 mov dword ptr [esp + 0x38], edi
005ef864 mov ebx, 1
005ef869 mov dword ptr [esp + 0xb0], ebx
005ef870 mov dword ptr [esp + 0x24], 0x81975c
005ef878 mov dword ptr [esp + 0x34], edi
005ef87c mov dword ptr [esp + 0x30], edi
005ef880 mov dword ptr [esp + 0x2c], edi
005ef884 mov dword ptr [esp + 0x28], edi
005ef888 mov esi, dword ptr [0x8023e4] ; MSVCP90!??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z
005ef88e push 0x8407e4 ; '0xdecafbad'
005ef893 lea eax, [esp + 0xc0]
005ef89a push eax
005ef89b lea ecx, [esp + 0x6c]
005ef89f push ecx
005ef8a0 mov byte ptr [esp + 0xbc], 2
005ef8a8 call esi
005ef8aa lea edx, [esp + 0xc8]
005ef8b1 push edx
005ef8b2 lea eax, [esp + 0x74]
005ef8b6 push eax
005ef8b7 mov byte ptr [esp + 0xc4], 3
005ef8bf call 0x5ef7a0 ; func_005ef7a0
005ef8c4 add esp, 0x14
005ef8c7 test al, al
005ef8c9 je 0x5ef91f
005ef8cb mov edi, dword ptr [esp + 0xb8]
005ef8d2 lea ecx, [esp + 0x64]
005ef8d6 push ecx
005ef8d7 mov ecx, edi
005ef8d9 call dword ptr [0x80245c] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
005ef8df lea ecx, [esp + 0x64]
005ef8e3 mov dword ptr [esp + 0x38], ebx
005ef8e7 mov byte ptr [esp + 0xb0], 2
005ef8ef call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005ef8f5 lea ecx, [esp + 0x24]
005ef8f9 mov byte ptr [esp + 0xb0], bl
005ef900 call 0x50e230 ; ??1GImage@G3D@@UAE@XZ
005ef905 lea ecx, [esp + 0xbc]
005ef90c mov byte ptr [esp + 0xb0], 0
005ef914 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005ef91a jmp 0x5f1250
005ef91f mov ebx, dword ptr [esp + 0xd8]
005ef926 mov edx, dword ptr [ebx + 0x18]
005ef929 push ebp
005ef92a mov ebp, 9
005ef92f push ebp
005ef930 add ebx, 4
005ef933 push 0x813748 ; 'image/png'
005ef938 push edx
005ef939 push edi
005ef93a mov ecx, ebx
005ef93c call dword ptr [0x8024f4] ; MSVCP90!?compare@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEHIIPBDI@Z
005ef942 test eax, eax
005ef944 jne 0x5ef949
005ef946 lea ebp, [eax + 5]
005ef949 mov eax, dword ptr [ebx + 0x14]
005ef94c push 0xa
005ef94e push 0x81377c ; 'image/jpeg'
005ef953 push eax
005ef954 push edi
005ef955 mov ecx, ebx
005ef957 call dword ptr [0x8024f4] ; MSVCP90!?compare@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEHIIPBDI@Z
005ef95d test eax, eax
005ef95f jne 0x5ef963
005ef961 xor ebp, ebp
005ef963 mov ecx, dword ptr [ebx + 0x14]
005ef966 push 9
005ef968 push 0x8407d8 ; 'image/tga'
005ef96d push ecx
005ef96e push edi
005ef96f mov ecx, ebx
005ef971 call dword ptr [0x8024f4] ; MSVCP90!?compare@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEHIIPBDI@Z
005ef977 test eax, eax
005ef979 jne 0x5ef97e
005ef97b lea ebp, [eax + 2]
005ef97e mov edx, dword ptr [ebx + 0x14]
005ef981 push 9
005ef983 push 0x813770 ; 'image/bmp'
005ef988 push edx
005ef989 push edi
005ef98a mov ecx, ebx
005ef98c call dword ptr [0x8024f4] ; MSVCP90!?compare@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEHIIPBDI@Z
005ef992 test eax, eax
005ef994 jne 0x5ef99b
005ef996 lea ebp, [eax + 1]
005ef999 jmp 0x5ef9bb
005ef99b cmp ebp, 9
005ef99e jne 0x5ef9bb
005ef9a0 lea eax, [esp + 0xc0]
005ef9a7 push eax
005ef9a8 call 0x50edb0 ; ?resolveFormat@GImage@G3D@@SA?AW4Format@12@ABV?$basic_string@DU?$char_traits@D@std@@V?$all
005ef9ad mov ebp, eax
005ef9af add esp, 4
005ef9b2 cmp ebp, 9
005ef9b5 je 0x5f1150
005ef9bb push ebp
005ef9bc lea ecx, [esp + 0xc4]
005ef9c3 push ecx
005ef9c4 lea ecx, [esp + 0x4c]
005ef9c8 call 0x510670 ; ??0GImage@G3D@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4Forma
005ef9cd push eax
005ef9ce lea ecx, [esp + 0x2c]
005ef9d2 mov byte ptr [esp + 0xb8], 4
005ef9da call 0x50e260 ; func_0050e260
005ef9df lea ecx, [esp + 0x44]
005ef9e3 mov byte ptr [esp + 0xb4], 3
005ef9eb call 0x50e230 ; ??1GImage@G3D@@UAE@XZ
005ef9f0 cmp ebp, 9
005ef9f3 je 0x5f1150
005ef9f9 cmp dword ptr [esp + 0x30], 0x249
005efa01 jne 0x5f1150
005efa07 cmp dword ptr [esp + 0x34], 0x22f
005efa0f jne 0x5f1150
005efa15 push 4
005efa17 push 0x198
005efa1c push 0x198
005efa21 lea ecx, [esp + 0x1c]
005efa25 call 0x50eea0 ; ??0GImage@G3D@@QAE@HHH@Z
005efa2a lea ecx, [esp + 0x28]
005efa2e mov byte ptr [esp + 0xb4], 7
005efa36 call 0x50e440 ; ?convertToRGBA@GImage@G3D@@QAEXXZ
005efa3b push 0x80
005efa40 push 0x40
005efa42 push 0x4a
005efa44 push 0xa5
005efa49 push 4
005efa4b push 0x8a
005efa50 lea edx, [esp + 0x40]
005efa54 push edx
005efa55 lea eax, [esp + 0x2c]
005efa59 push eax
005efa5a call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efa5f push 0x5a
005efa61 push 4
005efa63 push 0x40
005efa65 push 4
005efa67 push 0x8a
005efa6c push 0x46
005efa6e lea ecx, [esp + 0x48]
005efa72 push edi
005efa73 push ecx
005efa74 mov edx, ecx
005efa76 push edx
005efa77 call 0x50e280 ; func_0050e280
005efa7c add esp, 0x44
005efa7f push 0x5a
005efa81 push 4
005efa83 push 0x40
005efa85 push 0x80
005efa8a push 0x8a
005efa8f push 2
005efa91 lea eax, [esp + 0x28]
005efa95 push edi
005efa96 push eax
005efa97 mov ecx, eax
005efa99 push ecx
005efa9a call 0x50e280 ; func_0050e280
005efa9f push 0x80
005efaa4 push 4
005efaa6 push 4
005efaa8 push 0x8a
005efaad push 4
005efaaf lea edx, [esp + 0x48]
005efab3 push 0x194
005efab8 push edx
005efab9 mov eax, edx
005efabb push eax
005efabc call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efac1 add esp, 0x44
005efac4 push 0x80
005efac9 push 4
005efacb push 4
005efacd push 0xc6
005efad2 push 0x8c
005efad7 lea ecx, [esp + 0x24]
005efadb push edi
005efadc push ecx
005efadd mov edx, ecx
005efadf push edx
005efae0 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efae5 push 0x80
005efaea push 0x80
005efaef push 0x4a
005efaf1 push 0xe7
005efaf6 push 0x8c
005efafb push 4
005efafd lea eax, [esp + 0x60]
005efb01 push eax
005efb02 lea ecx, [esp + 0x4c]
005efb06 push ecx
005efb07 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efb0c add esp, 0x40
005efb0f push 2
005efb11 push 0x80
005efb16 push 0x8e
005efb1b push 4
005efb1d push 0x86
005efb22 lea edx, [esp + 0x24]
005efb26 push 4
005efb28 push edx
005efb29 mov eax, edx
005efb2b push eax
005efb2c call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efb31 push 2
005efb33 push 0x80
005efb38 push 0x10a
005efb3d push 4
005efb3f push edi
005efb40 lea ecx, [esp + 0x44]
005efb44 push 4
005efb46 push ecx
005efb47 mov edx, ecx
005efb49 push edx
005efb4a call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efb4f add esp, 0x40
005efb52 push 0x80
005efb57 push 2
005efb59 push 0x8c
005efb5e push 4
005efb60 push 4
005efb62 lea eax, [esp + 0x24]
005efb66 push 0xca
005efb6b push eax
005efb6c mov ecx, eax
005efb6e push ecx
005efb6f call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efb74 push 0x80
005efb79 push 2
005efb7b push 0x8c
005efb80 push 0x82
005efb85 push 4
005efb87 lea edx, [esp + 0x44]
005efb8b push 0xcc
005efb90 push edx
005efb91 mov eax, edx
005efb93 push eax
005efb94 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efb99 add esp, 0x40
005efb9c push 0x80
005efba1 push 0x40
005efba3 push 0x4a
005efba5 push 0x169
005efbaa push 4
005efbac push 0xce
005efbb1 lea ecx, [esp + 0x40]
005efbb5 push ecx
005efbb6 lea edx, [esp + 0x2c]
005efbba push edx
005efbbb call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efbc0 push 0x5a
005efbc2 push 4
005efbc4 push 0x40
005efbc6 push 4
005efbc8 push 0xce
005efbcd push 0x46
005efbcf lea eax, [esp + 0x48]
005efbd3 push 0x84
005efbd8 push eax
005efbd9 mov ecx, eax
005efbdb push ecx
005efbdc call 0x50e280 ; func_0050e280
005efbe1 add esp, 0x44
005efbe4 push 0x5a
005efbe6 push 4
005efbe8 push 0x40
005efbea push 0x80
005efbef push 0xce
005efbf4 push 2
005efbf6 lea edx, [esp + 0x28]
005efbfa push 0x84
005efbff push edx
005efc00 mov eax, edx
005efc02 push eax
005efc03 call 0x50e280 ; func_0050e280
005efc08 push 0x80
005efc0d push 4
005efc0f push 4
005efc11 push 0xce
005efc16 push 0x8c
005efc1b lea ecx, [esp + 0x48]
005efc1f push 0x84
005efc24 push ecx
005efc25 mov edx, ecx
005efc27 push edx
005efc28 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efc2d add esp, 0x44
005efc30 push 0x80
005efc35 push 4
005efc37 push 4
005efc39 push 0x10a
005efc3e push 4
005efc40 lea eax, [esp + 0x24]
005efc44 push 0x110
005efc49 push eax
005efc4a mov ecx, eax
005efc4c push ecx
005efc4d call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efc52 push 0x80
005efc57 push 0x80
005efc5c push 0x4a
005efc5e push 0x1ab
005efc63 push 4
005efc65 push 0x114
005efc6a lea edx, [esp + 0x60]
005efc6e push edx
005efc6f lea eax, [esp + 0x4c]
005efc73 push eax
005efc74 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efc79 add esp, 0x40
005efc7c push 4
005efc7e push 2
005efc80 push 0x80
005efc85 lea ecx, [esp + 0xa4]
005efc8c call 0x50eea0 ; ??0GImage@G3D@@QAE@HHH@Z
005efc91 push 2
005efc93 push 0x80
005efc98 push 4
005efc9a push 0x114
005efc9f push edi
005efca0 push edi
005efca1 lea ecx, [esp + 0x28]
005efca5 push ecx
005efca6 lea edx, [esp + 0xb4]
005efcad push edx
005efcae mov byte ptr [esp + 0xd4], 8
005efcb6 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efcbb mov eax, dword ptr [esp + 0xbc]
005efcc2 push 2
005efcc4 push 0x80
005efcc9 push eax
005efcca push eax
005efccb call 0x50ad90 ; func_0050ad90
005efcd0 push 2
005efcd2 push 0x80
005efcd7 push edi
005efcd8 push edi
005efcd9 push 0x44
005efcdb push 4
005efcdd lea eax, [esp + 0xe0]
005efce4 push eax
005efce5 lea ecx, [esp + 0x5c]
005efce9 push ecx
005efcea call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efcef add esp, 0x50
005efcf2 push 0xb4
005efcf7 push 2
005efcf9 push 0x80
005efcfe push 0x82
005efd03 push 0x114
005efd08 push 0x42
005efd0a lea edx, [esp + 0x28]
005efd0e push 4
005efd10 push edx
005efd11 mov eax, edx
005efd13 push eax
005efd14 call 0x50e280 ; func_0050e280
005efd19 push 0x80
005efd1e push 2
005efd20 push 4
005efd22 push 0x114
005efd27 push 4
005efd29 lea ecx, [esp + 0x48]
005efd2d push 0x10e
005efd32 push ecx
005efd33 mov edx, ecx
005efd35 push edx
005efd36 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efd3b add esp, 0x44
005efd3e push 0x80
005efd43 push 2
005efd45 push 4
005efd47 push 0x192
005efd4c push 4
005efd4e lea eax, [esp + 0x24]
005efd52 push 0x88
005efd57 push eax
005efd58 mov ecx, eax
005efd5a push ecx
005efd5b call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efd60 push 0x40
005efd62 push 0x80
005efd67 push 8
005efd69 push 0xe7
005efd6e push 0x46
005efd70 push 4
005efd72 lea edx, [esp + 0x60]
005efd76 push edx
005efd77 lea eax, [esp + 0x4c]
005efd7b push eax
005efd7c call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efd81 add esp, 0x40
005efd84 push 4
005efd86 push 4
005efd88 push 0x80
005efd8d lea ecx, [esp + 0x90]
005efd94 call 0x50eea0 ; ??0GImage@G3D@@QAE@HHH@Z
005efd99 push 4
005efd9b push 0x80
005efda0 push 0x46
005efda2 push 4
005efda4 push edi
005efda5 push edi
005efda6 lea ecx, [esp + 0x28]
005efdaa push ecx
005efdab lea edx, [esp + 0xa0]
005efdb2 push edx
005efdb3 mov byte ptr [esp + 0xd4], 9
005efdbb call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efdc0 mov eax, dword ptr [esp + 0xa8]
005efdc7 push 4
005efdc9 push 0x80
005efdce push eax
005efdcf push eax
005efdd0 call 0x50ad90 ; func_0050ad90
005efdd5 push 4
005efdd7 push 0x80
005efddc push edi
005efddd push edi
005efdde push edi
005efddf push 0x114
005efde4 lea eax, [esp + 0xcc]
005efdeb push eax
005efdec lea ecx, [esp + 0x5c]
005efdf0 push ecx
005efdf1 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efdf6 add esp, 0x50
005efdf9 push 4
005efdfb push 0x80
005efe00 push 0x80
005efe05 push 4
005efe07 push 0x88
005efe0c push 4
005efe0e lea edx, [esp + 0x28]
005efe12 push edx
005efe13 mov eax, edx
005efe15 push eax
005efe16 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efe1b push 0x5a
005efe1d push 0x40
005efe1f push 4
005efe21 push 0x46
005efe23 push 4
005efe25 push edi
005efe26 lea ecx, [esp + 0x48]
005efe2a push 0x8a
005efe2f push ecx
005efe30 mov edx, ecx
005efe32 push edx
005efe33 call 0x50e280 ; func_0050e280
005efe38 add esp, 0x44
005efe3b push -0x5a
005efe3d push 0x40
005efe3f push 4
005efe41 push 0x46
005efe43 push 0x80
005efe48 push edi
005efe49 lea eax, [esp + 0x28]
005efe4d push 0xce
005efe52 push eax
005efe53 mov ecx, eax
005efe55 push ecx
005efe56 call 0x50e280 ; func_0050e280
005efe5b push 0x40
005efe5d push 0x80
005efe62 push 0xcc
005efe67 push 0xe7
005efe6c push 2
005efe6e push 4
005efe70 lea edx, [esp + 0x64]
005efe74 push edx
005efe75 lea eax, [esp + 0x50]
005efe79 push eax
005efe7a call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efe7f add esp, 0x44
005efe82 push 4
005efe84 push 0x80
005efe89 push 2
005efe8b push 4
005efe8d push 0x10c
005efe92 lea ecx, [esp + 0x24]
005efe96 push 4
005efe98 push ecx
005efe99 mov edx, ecx
005efe9b push edx
005efe9c call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005efea1 push 0xb4
005efea6 push 4
005efea8 push 0x80
005efead push 0x3e
005efeaf push 4
005efeb1 push 0x84
005efeb6 lea eax, [esp + 0x48]
005efeba push 0x114
005efebf push eax
005efec0 mov ecx, eax
005efec2 push ecx
005efec3 call 0x50e280 ; func_0050e280
005efec8 add esp, 0x44
005efecb push -0x5a
005efecd push 0x40
005efecf push 4
005efed1 push 2
005efed3 push 4
005efed5 push 0x84
005efeda lea edx, [esp + 0x28]
005efede push 0x8a
005efee3 push edx
005efee4 mov eax, edx
005efee6 push eax
005efee7 call 0x50e280 ; func_0050e280
005efeec push 0x5a
005efeee push 0x40
005efef0 push 4
005efef2 push 2
005efef4 push 0x80
005efef9 push 0x84
005efefe lea ecx, [esp + 0x4c]
005eff02 push 0xce
005eff07 push ecx
005eff08 mov edx, ecx
005eff0a push edx
005eff0b call 0x50e280 ; func_0050e280
005eff10 add esp, 0x48
005eff13 push 0x80
005eff18 push 0x40
005eff1a push 0x163
005eff1f push 0x13
005eff21 push 0x8c
005eff26 push 0x8a
005eff2b lea eax, [esp + 0x40]
005eff2f push eax
005eff30 lea ecx, [esp + 0x2c]
005eff34 push ecx
005eff35 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005eff3a push 0x5a
005eff3c push 2
005eff3e push 0x40
005eff40 push 0x8c
005eff45 push 0x8a
005eff4a push 0x112
005eff4f lea edx, [esp + 0x48]
005eff53 push 0x42
005eff55 push edx
005eff56 mov eax, edx
005eff58 push eax
005eff59 call 0x50e280 ; func_0050e280
005eff5e add esp, 0x44
005eff61 push -0x5a
005eff63 push 2
005eff65 push 0x40
005eff67 push 0x10a
005eff6c push 0x8a
005eff71 push 0x156
005eff76 lea ecx, [esp + 0x28]
005eff7a push 0x42
005eff7c push ecx
005eff7d mov edx, ecx
005eff7f push edx
005eff80 call 0x50e280 ; func_0050e280
005eff85 push 0x80
005eff8a push 2
005eff8c push 0x8c
005eff91 push 0x8a
005eff96 push 0x8c
005eff9b lea eax, [esp + 0x48]
005eff9f push 0x196
005effa4 push eax
005effa5 mov ecx, eax
005effa7 push ecx
005effa8 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005effad add esp, 0x44
005effb0 push 0x80
005effb5 push 2
005effb7 push 0x8c
005effbc push 0xc8
005effc1 push 0x8c
005effc6 lea edx, [esp + 0x24]
005effca push 0xcc
005effcf push edx
005effd0 mov eax, edx
005effd2 push eax
005effd3 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005effd8 push 0x80
005effdd push 0x40
005effdf push 0x163
005effe4 push 0x55
005effe6 push 0x8c
005effeb push 0xce
005efff0 lea ecx, [esp + 0x60]
005efff4 push ecx
005efff5 lea edx, [esp + 0x4c]
005efff9 push edx
005efffa call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005effff add esp, 0x40
005f0002 push 0xb4
005f0007 push 2
005f0009 push 0x40
005f000b push 0x8c
005f0010 push 0xce
005f0015 push 0x110
005f001a lea eax, [esp + 0x28]
005f001e push 2
005f0020 push eax
005f0021 mov ecx, eax
005f0023 push ecx
005f0024 call 0x50e280 ; func_0050e280
005f0029 push 0xb4
005f002e push 2
005f0030 push 0x40
005f0032 push 0x10a
005f0037 push 0xce
005f003c push 0x196
005f0041 lea edx, [esp + 0x4c]
005f0045 push 2
005f0047 push edx
005f0048 mov eax, edx
005f004a push eax
005f004b call 0x50e280 ; func_0050e280
005f0050 add esp, 0x48
005f0053 push 0x80
005f0058 push 2
005f005a push 0x8c
005f005f push 0xce
005f0064 push 0x8c
005f0069 lea ecx, [esp + 0x24]
005f006d push 0xca
005f0072 push ecx
005f0073 mov edx, ecx
005f0075 push edx
005f0076 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f007b push 0x80
005f0080 push 2
005f0082 push 0x8c
005f0087 push 0x10c
005f008c push 0x8c
005f0091 lea eax, [esp + 0x44]
005f0095 push 0x110
005f009a push eax
005f009b mov ecx, eax
005f009d push ecx
005f009e call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f00a3 add esp, 0x40
005f00a6 push 0x80
005f00ab push 0x40
005f00ad push 0x163
005f00b2 push 0x97
005f00b7 push 0x8c
005f00bc push 0x112
005f00c1 lea edx, [esp + 0x40]
005f00c5 push edx
005f00c6 lea eax, [esp + 0x2c]
005f00ca push eax
005f00cb call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f00d0 push -0x5a
005f00d2 push 2
005f00d4 push 0x40
005f00d6 push 0x8c
005f00db push 0x112
005f00e0 push 0x112
005f00e5 lea ecx, [esp + 0x48]
005f00e9 push edi
005f00ea push ecx
005f00eb mov edx, ecx
005f00ed push edx
005f00ee call 0x50e280 ; func_0050e280
005f00f3 add esp, 0x44
005f00f6 push 0x5a
005f00f8 push 2
005f00fa push 0x40
005f00fc push 0x10a
005f0101 push 0x112
005f0106 push 0x156
005f010b push edi
005f010c lea eax, [esp + 0x2c]
005f0110 push eax
005f0111 mov ecx, eax
005f0113 push ecx
005f0114 call 0x50e280 ; func_0050e280
005f0119 push 0x80
005f011e push 2
005f0120 push 0x8c
005f0125 push 0x112
005f012a push 0x8c
005f012f lea edx, [esp + 0x48]
005f0133 push 0x10e
005f0138 push edx
005f0139 mov eax, edx
005f013b push eax
005f013c call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0141 add esp, 0x44
005f0144 push 0x80
005f0149 push 2
005f014b push 0x8c
005f0150 push 0x150
005f0155 push 0x8c
005f015a lea ecx, [esp + 0x24]
005f015e push 0x154
005f0163 push ecx
005f0164 mov edx, ecx
005f0166 push edx
005f0167 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f016c push 0x80
005f0171 push 0x40
005f0173 push 0x163
005f0178 push 0xd9
005f017d push 0x8c
005f0182 push 0x156
005f0187 lea eax, [esp + 0x60]
005f018b push eax
005f018c lea ecx, [esp + 0x4c]
005f0190 push ecx
005f0191 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0196 add esp, 0x40
005f0199 push 2
005f019b push 0x40
005f019d push 0x8c
005f01a2 push 0x156
005f01a7 push 0x152
005f01ac lea edx, [esp + 0x24]
005f01b0 push 2
005f01b2 push edx
005f01b3 mov eax, edx
005f01b5 push eax
005f01b6 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f01bb push 2
005f01bd push 0x40
005f01bf push 0x10a
005f01c4 push 0x156
005f01c9 push 0x154
005f01ce lea ecx, [esp + 0x44]
005f01d2 push 2
005f01d4 push ecx
005f01d5 mov edx, ecx
005f01d7 push edx
005f01d8 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f01dd add esp, 0x40
005f01e0 push 0x80
005f01e5 push 2
005f01e7 push 0x8c
005f01ec push 0x156
005f01f1 push 0x8c
005f01f6 lea eax, [esp + 0x24]
005f01fa push 0x152
005f01ff push eax
005f0200 mov ecx, eax
005f0202 push ecx
005f0203 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0208 push 0x80
005f020d push 2
005f020f push 0x8c
005f0214 push 0x194
005f0219 push 0x8c
005f021e lea edx, [esp + 0x44]
005f0222 push 0x88
005f0227 push edx
005f0228 mov eax, edx
005f022a push eax
005f022b call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0230 add esp, 0x40
005f0233 push 0x40
005f0235 push 0x40
005f0237 push 0x121
005f023c push 0xd9
005f0241 push 0x112
005f0246 push 2
005f0248 lea ecx, [esp + 0x40]
005f024c push ecx
005f024d lea edx, [esp + 0x2c]
005f0251 push edx
005f0252 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0257 push 0xb4
005f025c push 4
005f025e push 0x40
005f0260 push 0x112
005f0265 push 2
005f0267 push 0x88
005f026c lea eax, [esp + 0x48]
005f0270 push 0xce
005f0275 push eax
005f0276 mov ecx, eax
005f0278 push ecx
005f0279 call 0x50e280 ; func_0050e280
005f027e add esp, 0x44
005f0281 push 4
005f0283 push 0x40
005f0285 push 0x14e
005f028a push 2
005f028c push 0x88
005f0291 lea edx, [esp + 0x24]
005f0295 push 0x156
005f029a push edx
005f029b mov eax, edx
005f029d push eax
005f029e call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f02a3 push 0x5a
005f02a5 push 0x40
005f02a7 push 4
005f02a9 push 0x112
005f02ae push 2
005f02b0 push 0x88
005f02b5 lea ecx, [esp + 0x48]
005f02b9 push 0x112
005f02be push ecx
005f02bf mov edx, ecx
005f02c1 push edx
005f02c2 call 0x50e280 ; func_0050e280
005f02c7 add esp, 0x44
005f02ca push -0x5a
005f02cc push 0x40
005f02ce push 4
005f02d0 push 0x112
005f02d5 push 0x3e
005f02d7 push 0x88
005f02dc lea eax, [esp + 0x28]
005f02e0 push 0x8a
005f02e5 push eax
005f02e6 mov ecx, eax
005f02e8 push ecx
005f02e9 call 0x50e280 ; func_0050e280
005f02ee push 0x40
005f02f0 push 0x40
005f02f2 push 0x1e5
005f02f7 push 0xd9
005f02fc push 0x156
005f0301 push 2
005f0303 lea edx, [esp + 0x64]
005f0307 push edx
005f0308 lea eax, [esp + 0x50]
005f030c push eax
005f030d call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0312 add esp, 0x44
005f0315 push 4
005f0317 push 0x40
005f0319 push 0x156
005f031e push 2
005f0320 push 0x10c
005f0325 push 0x156
005f032a lea ecx, [esp + 0x28]
005f032e push ecx
005f032f mov edx, ecx
005f0331 push edx
005f0332 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0337 push 0xb4
005f033c push 4
005f033e push 0x40
005f0340 push 0x192
005f0345 push 2
005f0347 push 0x10c
005f034c lea eax, [esp + 0x48]
005f0350 push 0xce
005f0355 push eax
005f0356 mov ecx, eax
005f0358 push ecx
005f0359 call 0x50e280 ; func_0050e280
005f035e add esp, 0x44
005f0361 push -0x5a
005f0363 push 0x40
005f0365 push 4
005f0367 push 0x156
005f036c push 2
005f036e push 0x10c
005f0373 lea edx, [esp + 0x28]
005f0377 push 0x112
005f037c push edx
005f037d mov eax, edx
005f037f push eax
005f0380 call 0x50e280 ; func_0050e280
005f0385 push -0x5a
005f0387 push 0x40
005f0389 push 4
005f038b push 0x156
005f0390 push 0x3e
005f0392 push 0x10c
005f0397 lea ecx, [esp + 0x4c]
005f039b push 0x8a
005f03a0 push ecx
005f03a1 mov edx, ecx
005f03a3 push edx
005f03a4 call 0x50e280 ; func_0050e280
005f03a9 add esp, 0x48
005f03ac push 0x80
005f03b1 push 0x40
005f03b3 push 0x163
005f03b8 push 0x134
005f03bd push 0x114
005f03c2 push 0x8a
005f03c7 lea eax, [esp + 0x40]
005f03cb push eax
005f03cc lea ecx, [esp + 0x2c]
005f03d0 push ecx
005f03d1 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f03d6 push 2
005f03d8 push 0x40
005f03da push 0x114
005f03df push 0x8a
005f03e4 push 0x152
005f03e9 lea edx, [esp + 0x44]
005f03ed push 0x46
005f03ef push edx
005f03f0 mov eax, edx
005f03f2 push eax
005f03f3 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f03f8 add esp, 0x40
005f03fb push 2
005f03fd push 0x40
005f03ff push 0x192
005f0404 push 0x8a
005f0409 push 0x154
005f040e lea ecx, [esp + 0x24]
005f0412 push 0x46
005f0414 push ecx
005f0415 mov edx, ecx
005f0417 push edx
005f0418 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f041d push 0x80
005f0422 push 2
005f0424 push 0x114
005f0429 push 0x8a
005f042e push 0x114
005f0433 push 0x196
005f0438 lea eax, [esp + 0x48]
005f043c push eax
005f043d mov ecx, eax
005f043f push ecx
005f0440 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
005f0445 add esp, 0x
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_0050e260: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0050e260(void* self, int unusedEdx, int a1);
fn_0050e280: __thiscall member helper (ecx = object) taking 9 stack arg(s): extern "C" int __fastcall fn_0050e280(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
fn_0050ad90: cdecl (caller pops), 4 arg(s): extern "C" int fn_0050ad90(int a1, int a2, int a3, int a4);
fn_0050eef0: cdecl (caller pops), 6 arg(s): extern "C" int fn_0050eef0(int a1, int a2, int a3, int a4, int a5, int a6);
fn_0050d3a0: cdecl (caller pops), 4 arg(s): extern "C" int fn_0050d3a0(int a1, int a2, int a3, int a4);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
0x005ef7a0: bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile)   (defined in CachedFileCheck.cpp; headers )
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

