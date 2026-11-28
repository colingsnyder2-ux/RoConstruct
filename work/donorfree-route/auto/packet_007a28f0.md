You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?DrawButtonThemeBackground@CXTButtonTheme@@MAEHPAUtagDRAWITEMSTRUCT@@PAVCXTButton@@@Z at 0x007a28f0   (demangled: protected: virtual int __thiscall CXTButtonTheme::DrawButtonThemeBackground(struct tagDRAWITEMSTRUCT *,class CXTButton *))
Target ABI from its own code: __thiscall, 2 stack argument dword(s) (ret 8). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
007a28f0 sub esp, 0x18
007a28f3 push ebx
007a28f4 mov ebx, dword ptr [esp + 0x20]
007a28f8 mov eax, dword ptr [ebx + 0x18]
007a28fb push ebp
007a28fc push esi
007a28fd push edi
007a28fe push eax
007a28ff mov esi, ecx
007a2901 call 0x7bc028 ; ?FromHandle@CDC@@SGPAV1@PAUHDC__@@@Z
007a2906 lea ecx, [ebx + 0x1c]
007a2909 push ecx
007a290a lea edx, [esp + 0x1c]
007a290e push edx
007a290f mov dword ptr [esp + 0x34], eax
007a2913 call dword ptr [0x802d70] ; USER32!CopyRect
007a2919 mov edi, dword ptr [esp + 0x30]
007a291d cmp dword ptr [edi + 0x7c], 0
007a2921 jne 0x7a292d
007a2923 test byte ptr [ebx + 0x10], 1
007a2927 jne 0x7a292d
007a2929 xor ebp, ebp
007a292b jmp 0x7a2932
007a292d mov ebp, 1
007a2932 push edi
007a2933 lea ecx, [esp + 0x14]
007a2937 call 0x6f7a70 ; func_006f7a70
007a293c mov eax, dword ptr [esi + 0x28]
007a293f cmp eax, -1
007a2942 jne 0x7a2947
007a2944 mov eax, dword ptr [esi + 0x24]
007a2947 mov ecx, dword ptr [esp + 0x2c]
007a294b push eax
007a294c lea eax, [esp + 0x1c]
007a2950 push eax
007a2951 call 0x6a135e ; ?FillSolidRect@CDC@@QAEXPBUtagRECT@@K@Z
007a2956 mov edx, dword ptr [edi]
007a2958 mov eax, dword ptr [edx + 0x168]
007a295e mov ecx, edi
007a2960 call eax
007a2962 mov ebx, eax
007a2964 test bl, 0x20
007a2967 je 0x7a299b
007a2969 cmp dword ptr [edi + 0x7c], 0
007a296d je 0x7a2988
007a296f mov ecx, dword ptr [esp + 0x14]
007a2973 mov edx, dword ptr [esp + 0x10]
007a2977 push ecx
007a2978 push edx
007a2979 lea eax, [esp + 0x20]
007a297d push eax
007a297e call dword ptr [0x802d2c] ; USER32!PtInRect
007a2984 test eax, eax
007a2986 je 0x7a298c
007a2988 test ebp, ebp
007a298a je 0x7a299b
007a298c mov edx, dword ptr [esp + 0x2c]
007a2990 lea ecx, [esp + 0x18]
007a2994 push ecx
007a2995 push edx
007a2996 call 0x6c49b0 ; ?XTFuncDrawShadedRect@@YGXPAVCDC@@AAVCRect@@@Z
007a299b test bl, 1
007a299e je 0x7a29f8
007a29a0 cmp dword ptr [edi + 0xa0], 0
007a29a7 jne 0x7a29be
007a29a9 call dword ptr [0x802dac] ; USER32!GetCapture
007a29af cmp eax, dword ptr [edi + 0x20]
007a29b2 je 0x7a29be
007a29b4 test ebp, ebp
007a29b6 je 0x7a2b12
007a29bc jmp 0x7a29c2
007a29be test ebp, ebp
007a29c0 je 0x7a29ce
007a29c2 lea ecx, [esi + 0x5c]
007a29c5 test ebp, ebp
007a29c7 je 0x7a29d1
007a29c9 add esi, 0x50
007a29cc jmp 0x7a29d4
007a29ce lea ecx, [esi + 0x50]
007a29d1 add esi, 0x5c
007a29d4 mov eax, dword ptr [ecx + 8]
007a29d7 cmp eax, -1
007a29da jne 0x7a29e1
007a29dc mov ecx, dword ptr [ecx + 4]
007a29df jmp 0x7a29e3
007a29e1 mov ecx, eax
007a29e3 mov eax, dword ptr [esi + 8]
007a29e6 cmp eax, -1
007a29e9 jne 0x7a29ee
007a29eb mov eax, dword ptr [esi + 4]
007a29ee push ecx
007a29ef mov ecx, dword ptr [esp + 0x30]
007a29f3 jmp 0x7a2b07
007a29f8 test bl, 2
007a29fb je 0x7a2a48
007a29fd test ebp, ebp
007a29ff je 0x7a2a09
007a2a01 lea ecx, [esi + 0x5c]
007a2a04 add esi, 0x50
007a2a07 jmp 0x7a2a0f
007a2a09 lea ecx, [esi + 0x50]
007a2a0c add esi, 0x5c
007a2a0f mov eax, dword ptr [ecx + 8]
007a2a12 cmp eax, -1
007a2a15 jne 0x7a2a1c
007a2a17 mov ecx, dword ptr [ecx + 4]
007a2a1a jmp 0x7a2a1e
007a2a1c mov ecx, eax
007a2a1e mov eax, dword ptr [esi + 8]
007a2a21 cmp eax, -1
007a2a24 jne 0x7a2a29
007a2a26 mov eax, dword ptr [esi + 4]
007a2a29 push ecx
007a2a2a push eax
007a2a2b lea ecx, [esp + 0x20]
007a2a2f push ecx
007a2a30 mov ecx, dword ptr [esp + 0x38]
007a2a34 call 0x6a1358 ; ?Draw3dRect@CDC@@QAEXPBUtagRECT@@KK@Z
007a2a39 pop edi
007a2a3a pop esi
007a2a3b pop ebp
007a2a3c mov eax, 1
007a2a41 pop ebx
007a2a42 add esp, 0x18
007a2a45 ret 8
007a2a48 mov ecx, edi
007a2a4a call 0x792340 ; ?GetButtonStyle@CXTButton@@QBEEXZ
007a2a4f mov edi, dword ptr [0x802d28] ; USER32!InflateRect
007a2a55 cmp al, 1
007a2a57 jne 0x7a2a8f
007a2a59 mov eax, dword ptr [esi + 0x70]
007a2a5c cmp eax, -1
007a2a5f jne 0x7a2a66
007a2a61 mov ecx, dword ptr [esi + 0x6c]
007a2a64 jmp 0x7a2a68
007a2a66 mov ecx, eax
007a2a68 cmp eax, -1
007a2a6b jne 0x7a2a70
007a2a6d mov eax, dword ptr [esi + 0x6c]
007a2a70 mov ebx, dword ptr [esp + 0x2c]
007a2a74 push ecx
007a2a75 push eax
007a2a76 lea edx, [esp + 0x20]
007a2a7a push edx
007a2a7b mov ecx, ebx
007a2a7d call 0x6a1358 ; ?Draw3dRect@CDC@@QAEXPBUtagRECT@@KK@Z
007a2a82 push -1
007a2a84 push -1
007a2a86 lea eax, [esp + 0x20]
007a2a8a push eax
007a2a8b call edi
007a2a8d jmp 0x7a2a93
007a2a8f mov ebx, dword ptr [esp + 0x2c]
007a2a93 test ebp, ebp
007a2a95 je 0x7a2a9f
007a2a97 lea ecx, [esi + 0x5c]
007a2a9a lea edx, [esi + 0x68]
007a2a9d jmp 0x7a2aa5
007a2a9f lea ecx, [esi + 0x68]
007a2aa2 lea edx, [esi + 0x5c]
007a2aa5 mov eax, dword ptr [ecx + 8]
007a2aa8 cmp eax, -1
007a2aab jne 0x7a2ab2
007a2aad mov ecx, dword ptr [ecx + 4]
007a2ab0 jmp 0x7a2ab4
007a2ab2 mov ecx, eax
007a2ab4 mov eax, dword ptr [edx + 8]
007a2ab7 cmp eax, -1
007a2aba jne 0x7a2abf
007a2abc mov eax, dword ptr [edx + 4]
007a2abf push ecx
007a2ac0 push eax
007a2ac1 lea ecx, [esp + 0x20]
007a2ac5 push ecx
007a2ac6 mov ecx, ebx
007a2ac8 call 0x6a1358 ; ?Draw3dRect@CDC@@QAEXPBUtagRECT@@KK@Z
007a2acd push -1
007a2acf push -1
007a2ad1 lea edx, [esp + 0x20]
007a2ad5 push edx
007a2ad6 call edi
007a2ad8 test ebp, ebp
007a2ada je 0x7a2ae4
007a2adc lea ecx, [esi + 0x44]
007a2adf add esi, 0x50
007a2ae2 jmp 0x7a2aea
007a2ae4 lea ecx, [esi + 0x50]
007a2ae7 add esi, 0x44
007a2aea mov eax, dword ptr [ecx + 8]
007a2aed cmp eax, -1
007a2af0 jne 0x7a2af7
007a2af2 mov ecx, dword ptr [ecx + 4]
007a2af5 jmp 0x7a2af9
007a2af7 mov ecx, eax
007a2af9 mov eax, dword ptr [esi + 8]
007a2afc cmp eax, -1
007a2aff jne 0x7a2b04
007a2b01 mov eax, dword ptr [esi + 4]
007a2b04 push ecx
007a2b05 mov ecx, ebx
007a2b07 push eax
007a2b08 lea eax, [esp + 0x20]
007a2b0c push eax
007a2b0d call 0x6a1358 ; ?Draw3dRect@CDC@@QAEXPBUtagRECT@@KK@Z
007a2b12 pop edi
007a2b13 pop esi
007a2b14 pop ebp
007a2b15 mov eax, 1
007a2b1a pop ebx
007a2b1b add esp, 0x18
007a2b1e ret 8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006f7a70: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_006f7a70(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 007a28f0  unit: CXTButtonTheme  size: 561 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 007a28f0
//
// 007a28f0  83ec18               sub esp, 0x18
// 007a28f3  53                   push ebx
// 007a28f4  8b5c2420             mov ebx, dword ptr [esp + 0x20]
// 007a28f8  8b4318               mov eax, dword ptr [ebx + 0x18]
// 007a28fb  55                   push ebp
// 007a28fc  56                   push esi
// 007a28fd  57                   push edi
// 007a28fe  50                   push eax
// 007a28ff  8bf1                 mov esi, ecx
// 007a2901  e822970100           call 0x7bc028
// 007a2906  8d4b1c               lea ecx, [ebx + 0x1c]
// 007a2909  51                   push ecx
// 007a290a  8d54241c             lea edx, [esp + 0x1c]
// 007a290e  52                   push edx
// 007a290f  89442434             mov dword ptr [esp + 0x34], eax
// 007a2913  ff15702d8000         call dword ptr [0x802d70]
// 007a2919  8b7c2430             mov edi, dword ptr [esp + 0x30]
// 007a291d  837f7c00             cmp dword ptr [edi + 0x7c], 0
// 007a2921  750a                 jne 0x7a292d
// 007a2923  f6431001             test byte ptr [ebx + 0x10], 1
// 007a2927  7504                 jne 0x7a292d
// 007a2929  33ed                 xor ebp, ebp
// 007a292b  eb05                 jmp 0x7a2932
// 007a292d  bd01000000           mov ebp, 1
// 007a2932  57                   push edi
// 007a2933  8d4c2414             lea ecx, [esp + 0x14]
// 007a2937  e83451f5ff           call 0x6f7a70
// 007a293c  8b4628               mov eax, dword ptr [esi + 0x28]
// 007a293f  83f8ff               cmp eax, -1
// 007a2942  7503                 jne 0x7a2947
// 007a2944  8b4624               mov eax, dword ptr [esi + 0x24]
// 007a2947  8b4c242c             mov ecx, dword ptr [esp + 0x2c]
// 007a294b  50                   push eax
// 007a294c  8d44241c             lea eax, [esp + 0x1c]
// 007a2950  50                   push eax
// 007a2951  e808eaefff           call 0x6a135e
// 007a2956  8b17                 mov edx, dword ptr [edi]
// 007a2958  8b8268010000         mov eax, dword ptr [edx + 0x168]
// 007a295e  8bcf                 mov ecx, edi
// 007a2960  ffd0                 call eax
// 007a2962  8bd8                 mov ebx, eax
// 007a2964  f6c320               test bl, 0x20
// 007a2967  7432                 je 0x7a299b
// 007a2969  837f7c00             cmp dword ptr [edi + 0x7c], 0
// 007a296d  7419                 je 0x7a2988
// 007a296f  8b4c2414             mov ecx, dword ptr [esp + 0x14]
// 007a2973  8b542410             mov edx, dword ptr [esp + 0x10]
// 007a2977  51                   push ecx
// 007a2978  52                   push edx
// 007a2979  8d442420             lea eax, [esp + 0x20]
// 007a297d  50                   push eax
// 007a297e  ff152c2d8000         call dword ptr [0x802d2c]
// 007a2984  85c0                 test eax, eax
// 007a2986  7404                 je 0x7a298c
// 007a2988  85ed                 test ebp, ebp
// 007a298a  740f                 je 0x7a299b
// 007a298c  8b54242c             mov edx, dword ptr [esp + 0x2c]
// 007a2990  8d4c2418             lea ecx, [esp + 0x18]
// 007a2994  51                   push ecx
// 007a2995  52                   push edx
// 007a2996  e81520f2ff           call 0x6c49b0
// 007a299b  f6c301               test bl, 1
// 007a299e  7458                 je 0x7a29f8
// 007a29a0  83bfa000000000       cmp dword ptr [edi + 0xa0], 0
// 007a29a7  7515                 jne 0x7a29be
// 007a29a9  ff15ac2d8000         call dword ptr [0x802dac]
// 007a29af  3b4720               cmp eax, dword ptr [edi + 0x20]
// 007a29b2  740a                 je 0x7a29be
// 007a29b4  85ed                 test ebp, ebp
// 007a29b6  0f8456010000         je 0x7a2b12
// 007a29bc  eb04                 jmp 0x7a29c2
// 007a29be  85ed                 test ebp, ebp
// 007a29c0  740c                 je 0x7a29ce
// 007a29c2  8d4e5c               lea ecx, [esi + 0x5c]
// 007a29c5  85ed                 test ebp, ebp
// 007a29c7  7408                 je 0x7a29d1
// 007a29c9  83c650               add esi, 0x50
// 007a29cc  eb06                 jmp 0x7a29d4
// 007a29ce  8d4e50               lea ecx, [esi + 0x50]
// 007a29d1  83c65c               add esi, 0x5c
// 007a29d4  8b4108               mov eax, dword ptr [ecx + 8]
// 007a29d7  83f8ff               cmp eax, -1
// 007a29da  7505                 jne 0x7a29e1
// 007a29dc  8b4904               mov ecx, dword ptr [ecx + 4]
// 007a29df  eb02                 jmp 0x7a29e3
// 007a29e1  8bc8                 mov ecx, eax
// 007a29e3  8b4608               mov eax, dword ptr [esi + 8]
// 007a29e6  83f8ff               cmp eax, -1
// 007a29e9  7503                 jne 0x7a29ee
// 007a29eb  8b4604               mov eax, dword ptr [esi + 4]
// 007a29ee  51                   push ecx
// 007a29ef  8b4c2430             mov ecx, dword ptr [esp + 0x30]
// 007a29f3  e90f010000           jmp 0x7a2b07
// 007a29f8  f6c302               test bl, 2
// 007a29fb  744b                 je 0x7a2a48
// 007a29fd  85ed                 test ebp, ebp
// 007a29ff  7408                 je 0x7a2a09
// 007a2a01  8d4e5c               lea ecx, [esi + 0x5c]
// 007a2a04  83c650               add esi, 0x50
// 007a2a07  eb06                 jmp 0x7a2a0f
// 007a2a09  8d4e50               lea ecx, [esi + 0x50]
// 007a2a0c  83c65c               add esi, 0x5c
// 007a2a0f  8b4108               mov eax, dword ptr [ecx + 8]
// 007a2a12  83f8ff               cmp eax, -1
// 007a2a15  7505                 jne 0x7a2a1c
// 007a2a17  8b4904               mov ecx, dword ptr [ecx + 4]
// 007a2a1a  eb02                 jmp 0x7a2a1e
// 007a2a1c  8bc8                 mov ecx, eax
// 007a2a1e  8b4608               mov eax, dword ptr [esi + 8]
// 007a2a21  83f8ff               cmp eax, -1
// 007a2a24  7503                 jne 0x7a2a29
// 007a2a26  8b4604               mov eax, dword ptr [esi + 4]
// 007a2a29  51                   push ecx
// 007a2a2a  50                   push eax
// 007a2a2b  8d4c2420             lea ecx, [esp + 0x20]
// 007a2a2f  51                   push ecx
// 007a2a30  8b4c2438             mov ecx, dword ptr [esp + 0x38]
// 007a2a34  e81fe9efff           call 0x6a1358
// 007a2a39  5f                   pop edi
// 007a2a3a  5e                   pop esi
// 007a2a3b  5d                   pop ebp
// 007a2a3c  b801000000           mov eax, 1
// 007a2a41  5b                   pop ebx
// 007a2a42  83c418               add esp, 0x18
// 007a2a45  c20800               ret 8
// 007a2a48  8bcf                 mov ecx, edi
// 007a2a4a  e8f1f8feff           call 0x792340
// 007a2a4f  8b3d282d8000         mov edi, dword ptr [0x802d28]
// 007a2a55  3c01                 cmp al, 1
// 007a2a57  7536                 jne 0x7a2a8f
// 007a2a59  8b4670               mov eax, dword ptr [esi + 0x70]
// 007a2a5c  83f8ff               cmp eax, -1
// 007a2a5f  7505                 jne 0x7a2a66
// 007a2a61  8b4e6c               mov ecx, dword ptr [esi + 0x6c]
// 007a2a64  eb02                 jmp 0x7a2a68
// 007a2a66  8bc8                 mov ecx, eax
// 007a2a68  83f8ff               cmp eax, -1
// 007a2a6b  7503                 jne 0x7a2a70
// 007a2a6d  8b466c               mov eax, dword ptr [esi + 0x6c]
// 007a2a70  8b5c242c             mov ebx, dword ptr [esp + 0x2c]
// 007a2a74  51                   push ecx
// 007a2a75  50                   push eax
// 007a2a76  8d542420             lea edx, [esp + 0x20]
// 007a2a7a  52                   push edx
// 007a2a7b  8bcb                 mov ecx, ebx
// 007a2a7d  e8d6e8efff           call 0x6a1358
// 007a2a82  6aff                 push -1
// 007a2a84  6aff                 push -1
// 007a2a86  8d442420             lea eax, [esp + 0x20]
// 007a2a8a  50                   push eax
// 007a2a8b  ffd7                 call edi
// 007a2a8d  eb04                 jmp 0x7a2a93
// 007a2a8f  8b5c242c             mov ebx, dword ptr [esp + 0x2c]
// 007a2a93  85ed                 test ebp, ebp
// 007a2a95  7408                 je 0x7a2a9f
// 007a2a97  8d4e5c               lea ecx, [esi + 0x5c]
// 007a2a9a  8d5668               lea edx, [esi + 0x68]
// 007a2a9d  eb06                 jmp 0x7a2aa5
// 007a2a9f  8d4e68               lea ecx, [esi + 0x68]
// 007a2aa2  8d565c               lea edx, [esi + 0x5c]
// 007a2aa5  8b4108               mov eax, dword ptr [ecx + 8]
// 007a2aa8  83f8ff               cmp eax, -1
// 007a2aab  7505                 jne 0x7a2ab2
// 007a2aad  8b4904               mov ecx, dword ptr [ecx + 4]
// 007a2ab0  eb02                 jmp 0x7a2ab4
// 007a2ab2  8bc8                 mov ecx, eax
// 007a2ab4  8b4208               mov eax, dword ptr [edx + 8]
// 007a2ab7  83f8ff               cmp eax, -1
// 007a2aba  7503                 jne 0x7a2abf
// 007a2abc  8b4204               mov eax, dword ptr [edx + 4]
// 007a2abf  51                   push ecx
// 007a2ac0  50                   push eax
// 007a2ac1  8d4c2420             lea ecx, [esp + 0x20
```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 52.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 007a28f0 561 bytes unit=CXTButtonTheme
candidate ?DrawButtonThemeBackground@CXTButtonTheme@@MAEHPAUtagDRAWITEMSTRUCT@@PAVCXTButton@@@Z 863 bytes: first divergence at insn 25 (007a2933)
--- target
+++ candidate
@@ -24,9 +24,10 @@
 mov ebp, 1
 push edi
+xor edx, edx
 lea ecx, [esp + 0x14]
 call <out>
 mov eax, dword ptr [esi + 0x28]
 cmp eax, -1
-jne 0x7a2947
+jne 0x7a2949
 mov eax, dword ptr [esi + 0x24]
 mov ecx, dword ptr [esp + 0x2c]
@@ -41,7 +42,7 @@
 mov ebx, eax
 test bl, 0x20
-je 0x7a299b
+je 0x7a299d
 cmp dword ptr [edi + 0x7c], 0
-je 0x7a2988
+je 0x7a298a
 mov ecx, dword ptr [esp + 0x14]
 mov edx, dword ptr [esp + 0x10]
@@ -52,7 +53,7 @@
 call dword ptr [0]
 test eax, eax
-je 0x7a298c
-test ebp, ebp
-je 0x7a299b
+je 0x7a298e
+test ebp, ebp
+je 0x7a299d
 mov edx, dword ptr [esp + 0x2c]
 lea ecx, [esp + 0x18]
@@ -61,59 +62,159 @@
 call <out>
 test bl, 1
-je 0x7a29f8
+je 0x7a2a7c
 cmp dword ptr [edi + 0xa0], 0
-jne 0x7a29be
+jne 0x7a29c4
 call dword ptr [0]
 cmp eax, dword ptr [edi + 0x20]
-je 0x7a29be
-test ebp, ebp
-je 0x7a2b12
-jmp 0x7a29c2
-test ebp, ebp
-je 0x7a29ce
-lea ecx, [esi + 0x5c]
-test ebp, ebp
-je 0x7a29d1
-add esi, 0x50
-jmp 0x7a29d4
-lea ecx, [esi + 0x50]
-add esi, 0x5c
-mov eax, dword ptr [ecx + 8]
-cmp eax, -1
-jne 0x7a29e1
-mov ecx, dword ptr [ecx + 4]
-jmp 0x7a29e3
-mov ecx, eax
-mov eax, dword ptr [esi + 8]
-cmp eax, -1
-jne 0x7a29ee
-mov eax, dword ptr [esi + 4]
-push ecx
-mov ecx, dword ptr [esp + 0x30]
-jmp 0x7a2b07
+je 0x7a29c4
+test ebp, ebp
+je 0x7a2c40
+jmp 0x7a29c8
+test ebp, ebp
+je 0x7a2a22
+mov eax, dword ptr [esi + 0x64]
+cmp eax, -1
+jne 0x7a29d5
+mov ecx, dword ptr [esi + 0x60]
+jmp 0x7a29d7
+mov ecx, eax
+mov eax, dword ptr [esi + 0x58]
+cmp eax, -1
+jne 0x7a2a01
+mov esi, dword ptr [esi + 0x54]
+push ecx
+mov ecx, dword ptr [esp + 0x30]
+push esi
+lea eax, [esp + 0x20]
+push eax
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
+push ecx
+mov ecx, dword ptr [esp + 0x30]
+mov esi, eax
+push esi
+lea eax, [esp + 0x20]
+push eax
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
+mov eax, dword ptr [esi + 0x58]
+cmp eax, -1
+jne 0x7a2a2f
+mov ecx, dword ptr [esi + 0x54]
+jmp 0x7a2a31
+mov ecx, eax
+mov eax, dword ptr [esi + 0x64]
+cmp eax, -1
+jne 0x7a2a5b
+mov esi, dword ptr [esi + 0x60]
+push ecx
+push esi
+lea ecx, [esp + 0x20]
+push ecx
+mov ecx, dword ptr [esp + 0x38]
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
+push ecx
+mov esi, eax
+push esi
+lea ecx, [esp + 0x20]
+push ecx
+mov ecx, dword ptr [esp + 0x38]
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
 test bl, 2
-je 0x7a2a48
-test ebp, ebp
-je 0x7a2a09
-lea ecx, [esi + 0x5c]
-add esi, 0x50
-jmp 0x7a2a0f
-lea ecx, [esi + 0x50]
-add esi, 0x5c
-mov eax, dword ptr [ecx + 8]
-cmp eax, -1
-jne 0x7a2a1c
-mov ecx, dword ptr [ecx + 4]
-jmp 0x7a2a1e
-mov ecx, eax
-mov eax, dword ptr [esi + 8]
-cmp eax, -1
-jne 0x7a2a29
-mov eax, dword ptr [esi + 4]
-push ecx
-push eax
-lea ecx, [esp + 0x20]
-push ecx
-mov ecx, dword ptr [esp + 0x38]
+je 0x7a2b3d
+test ebp, ebp
+je 0x7a2ae3
+mov eax, dword ptr [esi + 0x64]
+cmp eax, -1
+jne 0x7a2a96
+mov ecx, dword ptr [esi + 0x60]
+jmp 0x7a2a98
+mov ecx, eax
+mov eax, dword ptr [esi + 0x58]
+cmp eax, -1
+jne 0x7a2ac2
+mov esi, dword ptr [esi + 0x54]
+push ecx
+mov ecx, dword ptr [esp + 0x30]
+push esi
+lea edx, [esp + 0x20]
+push edx
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
+push ecx
+mov ecx, dword ptr [esp + 0x30]
+mov esi, eax
+push esi
+lea edx, [esp + 0x20]
+push edx
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
+mov eax, dword ptr [esi + 0x58]
+cmp eax, -1
+jne 0x7a2af0
+mov ecx, dword ptr [esi + 0x54]
+jmp 0x7a2af2
+mov ecx, eax
+mov eax, dword ptr [esi + 0x64]
+cmp eax, -1
+jne 0x7a2b1c
+mov esi, dword ptr [esi + 0x60]
+push ecx
+mov ecx, dword ptr [esp + 0x30]
+push esi
+lea eax, [esp + 0x20]
+push eax
+call <out>
+pop edi
+pop esi
+pop ebp
+mov eax, 1
+pop ebx
+add esp, 0x18
+ret 8
+push ecx
+mov ecx, dword ptr [esp + 0x30]
+mov esi, eax
+push esi
+lea eax, [esp + 0x20]
+push eax
 call <out>
 pop edi
@@ -128,45 +229,15 @@
 mov edi, dword ptr [0]
 cmp al, 1
-jne 0x7a2a8f
+jne 0x7a2b84
 mov eax, dword ptr [esi + 0x70]
 cmp eax, -1
-jne 0x7a2a66
+jne 0x7a2b5b
 mov ecx, dword ptr [esi + 0x6c]
-jmp 0x7a2a68
-mov ecx, eax
-cmp eax, -1
-jne 0x7a2a70
+jmp 0x7a2b5d
+mov ecx, eax
+cmp eax, -1
+jne 0x7a2b65
 mov eax, dword ptr [esi + 0x6c]
 mov ebx, dword ptr [esp + 0x2c]
-push ecx
-push eax
-lea edx, [esp + 0x20]
-push edx
-mov ecx, ebx
-call <out>
-push -1
-push -1
-lea eax, [esp + 0x20]
-push eax
-call edi
-jmp 0x7a2a93
-mov ebx, dword ptr [esp + 0x2c]
-test ebp, ebp
-je 0x7a2a9f
-lea ecx, [esi + 0x5c]
-lea edx, [esi + 0x68]
-jmp 0x7a2aa5
-lea ecx, [esi + 0x68]
-lea edx, [esi + 0x5c]
-mov eax, dword ptr [ecx + 8]
-cmp eax, -1
-jne 0x7a2ab2
-mov ecx, dword ptr [ecx + 4]
-
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <afxwin.h>

// INFERRED: 12-byte theme colour (vtbl/pad, colour, override index); -1 = use colour
struct XTColor {
    DWORD pad;
    COLORREF m_clr;
    COLORREF m_idx;
    operator COLORREF() const { return m_idx == (COLORREF)-1 ? m_clr : m_idx; }
};

// INFERRED: minimal layouts from member offsets in the disassembly
class CXTButton : public CButton {
public:
    BYTE pad1[0x7c - sizeof(CButton)];
    int m_bHover;
    BYTE pad2[0xa0 - 0x80];
    int m_bPressed;
    BYTE GetButtonStyle() const;
};

void __stdcall XTFuncDrawShadedRect(CDC* pDC, CRect& rect);
extern "C" int __fastcall fn_006f7a70(void* self, int unusedEdx, int a1);

class CXTButtonTheme {
public:
    virtual ~CXTButtonTheme();
    BYTE pad0[0x20 - sizeof(void*)];
    XTColor m_crBack;      // 0x20
    XTColor m_c2c, m_c38;  // 0x2c, 0x38
    XTColor m_c44, m_c50, m_c5c, m_c68;
protected:
    virtual int DrawButtonThemeBackground(LPDRAWITEMSTRUCT lpDIS, CXTButton* pButton);
};

typedef DWORD (__thiscall *StateFn)(CXTButton*);

int CXTButtonTheme::DrawButtonThemeBackground(LPDRAWITEMSTRUCT lpDIS, CXTButton* pButton)
{
    CDC* pDC = CDC::FromHandle(lpDIS->hDC);
    CRect rc;
    ::CopyRect(&rc, &lpDIS->rcItem);

    BOOL bFlat = pButton->m_bHover || (lpDIS->itemState & ODS_SELECTED);

    POINT pt;
    fn_006f7a70(&pt, 0, (int)pButton);

    pDC->FillSolidRect(&rc, m_crBack);

    // INFERRED: the callee at vtable+0x168 returns a state bitmask (bits 1, 2, 0x20)
    DWORD dwState = ((StateFn*)(*(void***)pButton))[0x168 / 4](pButton);

    if (dwState & 0x20) {
        if ((pButton->m_bHover && !::PtInRect(&rc, pt)) || bFlat)
            XTFuncDrawShadedRect(pDC, rc);
    }

    if (dwState & 1) {
        if (pButton->m_bPressed || ::GetCapture() == pButton->m_hWnd || bFlat) {
            if (bFlat)
                pDC->Draw3dRect(&rc, m_c50, m_c5c);
            else
                pDC->Draw3dRect(&rc, m_c5c, m_c50);
        }
        return 1;
    }

    if (dwState & 2) {
        if (bFlat)
            pDC->Draw3dRect(&rc, m_c50, m_c5c);
        else
            pDC->Draw3dRect(&rc, m_c5c, m_c50);
        return 1;
    }

    if (pButton->GetButtonStyle() == 1) {
        pDC->Draw3dRect(&rc, m_c68.m_idx == (COLORREF)-1 ? m_c68.m_clr : m_c68.m_idx,
                        m_c68.m_idx == (COLORREF)-1 ? m_c68.m_clr : m_c68.m_idx);
        ::InflateRect(&rc, -1, -1);
    }

    if (bFlat)
        pDC->Draw3dRect(&rc, m_c5c, m_c68);
    else
        pDC->Draw3dRect(&rc, m_c68, m_c5c);
    ::InflateRect(&rc, -1, -1);

    if (bFlat)
        pDC->Draw3dRect(&rc, m_c44, m_c50);
    else
        pDC->Draw3dRect(&rc, m_c50, m_c44);
    return 1;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.