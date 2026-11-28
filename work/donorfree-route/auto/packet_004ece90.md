You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ece90 at 0x004ece90   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ece90 push ebp
004ece91 mov ebp, esp
004ece93 and esp, 0xfffffff8
004ece96 push -1
004ece98 push 0x7caab8
004ece9d mov eax, dword ptr fs:[0]
004ecea3 push eax
004ecea4 mov dword ptr fs:[0], esp
004eceab sub esp, 0x84
004eceb1 push ebx
004eceb2 push ebp
004eceb3 push esi
004eceb4 push edi
004eceb5 push 0x972740
004eceba push 0x4d97b0
004ecebf call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004ecec4 mov ebx, dword ptr [0x972728]
004ececa lea ecx, [ebx + 0x10]
004ececd add esp, 8
004eced0 mov dword ptr [esp + 0x14], ebx
004eced4 mov dword ptr [esp + 0x28], ecx
004eced8 call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004ecedd mov byte ptr [esp + 0x2c], 1
004ecee2 mov esi, dword ptr [ebx + 0xc]
004ecee5 mov ecx, dword ptr [ebx + 8]
004ecee8 xor edi, edi
004eceea mov dword ptr [esp + 0x9c], edi
004ecef1 mov dword ptr [esp + 0x50], ebx
004ecef5 mov dword ptr [esp + 0x54], esi
004ecef9 mov dword ptr [esp + 0x58], ecx
004ecefd cmp esi, edi
004eceff jne 0x4ecf07
004ecf01 mov eax, dword ptr [esp + 0x4c]
004ecf05 jmp 0x4ecf3e
004ecf07 mov eax, dword ptr [ecx]
004ecf09 mov dword ptr [esp + 0x48], edi
004ecf0d mov dword ptr [esp + 0x4c], eax
004ecf11 mov byte ptr [esp + 0x5c], 0
004ecf16 test eax, eax
004ecf18 jne 0x4ecf43
004ecf1a lea ebx, [ebx]
004ecf20 inc edi
004ecf21 cmp edi, esi
004ecf23 jge 0x4ecf36
004ecf25 mov eax, dword ptr [ecx + edi*4]
004ecf28 test eax, eax
004ecf2a je 0x4ecf20
004ecf2c mov dword ptr [esp + 0x4c], eax
004ecf30 mov dword ptr [esp + 0x48], edi
004ecf34 jmp 0x4ecf54
004ecf36 mov dword ptr [esp + 0x4c], eax
004ecf3a mov dword ptr [esp + 0x48], edi
004ecf3e mov byte ptr [esp + 0x5c], 1
004ecf43 cmp byte ptr [esp + 0x5c], 1
004ecf48 jne 0x4ecf54
004ecf4a cmp ebx, dword ptr [esp + 0x50]
004ecf4e je 0x4ed053
004ecf54 mov edi, dword ptr [eax + 0x14]
004ecf57 mov esi, dword ptr [eax + 0x10]
004ecf5a lea ebp, [eax + 8]
004ecf5d mov dword ptr [esp + 0x38], ebp
004ecf61 mov dword ptr [esp + 0x3c], edi
004ecf65 mov dword ptr [esp + 0x40], esi
004ecf69 test edi, edi
004ecf6b jne 0x4ecf73
004ecf6d mov ecx, dword ptr [esp + 0x34]
004ecf71 jmp 0x4ecfa5
004ecf73 mov ecx, dword ptr [esi]
004ecf75 xor eax, eax
004ecf77 mov dword ptr [esp + 0x30], eax
004ecf7b mov dword ptr [esp + 0x34], ecx
004ecf7f mov byte ptr [esp + 0x44], al
004ecf83 test ecx, ecx
004ecf85 jne 0x4ecfaa
004ecf87 inc eax
004ecf88 cmp eax, edi
004ecf8a jge 0x4ecf9d
004ecf8c mov ecx, dword ptr [esi + eax*4]
004ecf8f test ecx, ecx
004ecf91 je 0x4ecf87
004ecf93 mov dword ptr [esp + 0x34], ecx
004ecf97 mov dword ptr [esp + 0x30], eax
004ecf9b jmp 0x4ecfc0
004ecf9d mov dword ptr [esp + 0x34], ecx
004ecfa1 mov dword ptr [esp + 0x30], eax
004ecfa5 mov byte ptr [esp + 0x44], 1
004ecfaa cmp byte ptr [esp + 0x44], 1
004ecfaf jne 0x4ecfc0
004ecfb1 cmp ebp, dword ptr [esp + 0x38]
004ecfb5 je 0x4ed03a
004ecfbb jmp 0x4ecfc0
004ecfbd lea ecx, [ecx]
004ecfc0 cmp dword ptr [ecx + 0x10], 0
004ecfc4 lea edi, [ecx + 0x10]
004ecfc7 je 0x4ed021
004ecfc9 mov eax, dword ptr [edi]
004ecfcb add eax, 4
004ecfce mov eax, dword ptr [eax]
004ecfd0 cmp eax, 1
004ecfd3 jne 0x4ed021
004ecfd5 mov eax, dword ptr [edi]
004ecfd7 test eax, eax
004ecfd9 je 0x4ed021
004ecfdb add eax, 4
004ecfde push eax
004ecfdf call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ecfe5 test eax, eax
004ecfe7 jne 0x4ed01b
004ecfe9 mov ecx, dword ptr [edi]
004ecfeb mov esi, dword ptr [ecx + 8]
004ecfee test esi, esi
004ecff0 je 0x4ed00d
004ecff2 mov ecx, dword ptr [esi]
004ecff4 mov edx, dword ptr [ecx]
004ecff6 mov eax, dword ptr [edx + 4]
004ecff9 call eax
004ecffb mov eax, esi
004ecffd mov esi, dword ptr [esi + 4]
004ed000 push eax
004ed001 call 0x6a067a ; ??3@YAXPAX@Z
004ed006 add esp, 4
004ed009 test esi, esi
004ed00b jne 0x4ecff2
004ed00d mov ecx, dword ptr [edi]
004ed00f test ecx, ecx
004ed011 je 0x4ed01b
004ed013 mov edx, dword ptr [ecx]
004ed015 mov eax, dword ptr [edx]
004ed017 push 1
004ed019 call eax
004ed01b mov dword ptr [edi], 0
004ed021 push 0
004ed023 lea ecx, [esp + 0x64]
004ed027 push ecx
004ed028 lea ecx, [esp + 0x38]
004ed02c call 0x4e6cf0 ; func_004e6cf0
004ed031 mov ecx, dword ptr [esp + 0x34]
004ed035 jmp 0x4ecfaa
004ed03a push 0
004ed03c lea edx, [esp + 0x7c]
004ed040 push edx
004ed041 lea ecx, [esp + 0x50]
004ed045 call 0x4e6c90 ; func_004e6c90
004ed04a mov eax, dword ptr [esp + 0x4c]
004ed04e jmp 0x4ecf43
004ed053 mov ebp, dword ptr [esp + 0x14]
004ed057 mov eax, dword ptr [ebp + 0x34]
004ed05a mov ebx, dword ptr [eax]
004ed05c mov esi, dword ptr [ebp + 0x1c]
004ed05f mov dword ptr [esp + 0x1c], ebx
004ed063 mov dword ptr [esp + 0x18], esi
004ed067 mov edi, dword ptr [ebp + 0x34]
004ed06a mov eax, dword ptr [ebp + 0x1c]
004ed06d test esi, esi
004ed06f je 0x4ed075
004ed071 cmp esi, eax
004ed073 je 0x4ed07b
004ed075 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed07b cmp ebx, edi
004ed07d je 0x4ed16a
004ed083 test esi, esi
004ed085 jne 0x4ed155
004ed08b call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed091 xor eax, eax
004ed093 cmp ebx, dword ptr [eax + 0x18]
004ed096 jne 0x4ed09e
004ed098 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed09e cmp dword ptr [ebx + 0x1c], 0
004ed0a2 lea edi, [ebx + 0x1c]
004ed0a5 je 0x4ed13f
004ed0ab test esi, esi
004ed0ad jne 0x4ed15c
004ed0b3 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed0b9 cmp ebx, dword ptr [esi + 0x18]
004ed0bc jne 0x4ed0c4
004ed0be call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed0c4 mov eax, dword ptr [edi]
004ed0c6 add eax, 4
004ed0c9 mov eax, dword ptr [eax]
004ed0cb cmp eax, 1
004ed0ce jne 0x4ed13f
004ed0d0 mov eax, dword ptr [esp + 0x18]
004ed0d4 test eax, eax
004ed0d6 jne 0x4ed163
004ed0dc call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed0e2 xor eax, eax
004ed0e4 mov ecx, dword ptr [esp + 0x1c]
004ed0e8 cmp ecx, dword ptr [eax + 0x18]
004ed0eb jne 0x4ed0f3
004ed0ed call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed0f3 mov eax, dword ptr [edi]
004ed0f5 test eax, eax
004ed0f7 je 0x4ed13f
004ed0f9 add eax, 4
004ed0fc push eax
004ed0fd call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ed103 test eax, eax
004ed105 jne 0x4ed139
004ed107 mov edx, dword ptr [edi]
004ed109 mov esi, dword ptr [edx + 8]
004ed10c test esi, esi
004ed10e je 0x4ed12b
004ed110 mov ecx, dword ptr [esi]
004ed112 mov eax, dword ptr [ecx]
004ed114 mov edx, dword ptr [eax + 4]
004ed117 call edx
004ed119 mov eax, esi
004ed11b mov esi, dword ptr [esi + 4]
004ed11e push eax
004ed11f call 0x6a067a ; ??3@YAXPAX@Z
004ed124 add esp, 4
004ed127 test esi, esi
004ed129 jne 0x4ed110
004ed12b mov ecx, dword ptr [edi]
004ed12d test ecx, ecx
004ed12f je 0x4ed139
004ed131 mov eax, dword ptr [ecx]
004ed133 mov edx, dword ptr [eax]
004ed135 push 1
004ed137 call edx
004ed139 mov dword ptr [edi], 0
004ed13f lea ecx, [esp + 0x18]
004ed143 call 0x4d7240 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@VColor4@G3D@@U?$less
004ed148 mov ebx, dword ptr [esp + 0x1c]
004ed14c mov esi, dword ptr [esp + 0x18]
004ed150 jmp 0x4ed067
004ed155 mov eax, dword ptr [esi]
004ed157 jmp 0x4ed093
004ed15c mov esi, dword ptr [esi]
004ed15e jmp 0x4ed0b9
004ed163 mov eax, dword ptr [eax]
004ed165 jmp 0x4ed0e4
004ed16a mov eax, dword ptr [ebp + 0x54]
004ed16d mov ebx, dword ptr [eax]
004ed16f mov esi, dword ptr [ebp + 0x3c]
004ed172 mov dword ptr [esp + 0x24], ebx
004ed176 mov dword ptr [esp + 0x20], esi
004ed17a lea ebx, [ebx]
004ed180 mov edi, dword ptr [ebp + 0x54]
004ed183 mov eax, dword ptr [ebp + 0x3c]
004ed186 test esi, esi
004ed188 je 0x4ed18e
004ed18a cmp esi, eax
004ed18c je 0x4ed194
004ed18e call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed194 cmp ebx, edi
004ed196 je 0x4ed28a
004ed19c test esi, esi
004ed19e jne 0x4ed275
004ed1a4 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed1aa xor eax, eax
004ed1ac cmp ebx, dword ptr [eax + 0x18]
004ed1af jne 0x4ed1b7
004ed1b1 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed1b7 cmp dword ptr [ebx + 0x24], 0
004ed1bb lea edi, [ebx + 0x24]
004ed1be je 0x4ed25f
004ed1c4 test esi, esi
004ed1c6 jne 0x4ed27c
004ed1cc call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed1d2 cmp ebx, dword ptr [esi + 0x18]
004ed1d5 jne 0x4ed1dd
004ed1d7 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed1dd mov eax, dword ptr [edi]
004ed1df add eax, 4
004ed1e2 mov eax, dword ptr [eax]
004ed1e4 cmp eax, 1
004ed1e7 jne 0x4ed25f
004ed1e9 mov eax, dword ptr [esp + 0x20]
004ed1ed test eax, eax
004ed1ef jne 0x4ed283
004ed1f5 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed1fb xor eax, eax
004ed1fd mov ecx, dword ptr [esp + 0x24]
004ed201 cmp ecx, dword ptr [eax + 0x18]
004ed204 jne 0x4ed20c
004ed206 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ed20c mov eax, dword ptr [edi]
004ed20e test eax, eax
004ed210 je 0x4ed25f
004ed212 add eax, 4
004ed215 push eax
004ed216 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ed21c test eax, eax
004ed21e jne 0x4ed259
004ed220 mov edx, dword ptr [edi]
004ed222 mov esi, dword ptr [edx + 8]
004ed225 test esi, esi
004ed227 je 0x4ed24b
004ed229 lea esp, [esp]
004ed230 mov ecx, dword ptr [esi]
004ed232 mov eax, dword ptr [ecx]
004ed234 mov edx, dword ptr [eax + 4]
004ed237 call edx
004ed239 mov eax, esi
004ed23b mov esi, dword ptr [esi + 4]
004ed23e push eax
004ed23f call 0x6a067a ; ??3@YAXPAX@Z
004ed244 add esp, 4
004ed247 test esi, esi
004ed249 jne 0x4ed230
004ed24b mov ecx, dword ptr [edi]
004ed24d test ecx, ecx
004ed24f je 0x4ed259
004ed251 mov eax, dword ptr [ecx]
004ed253 mov edx, dword ptr [eax]
004ed255 push 1
004ed257 call edx
004ed259 mov dword ptr [edi], 0
004ed25f lea ecx, [esp + 0x20]
004ed263 call 0x438770 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@PBVClassDescriptor@Reflection@RBX@@V?$vector@
004ed268 mov ebx, dword ptr [esp + 0x24]
004ed26c mov esi, dword ptr [esp + 0x20]
004ed270 jmp 0x4ed180
004ed275 mov eax, dword ptr [esi]
004ed277 jmp 0x4ed1ac
004ed27c mov esi, dword ptr [esi]
004ed27e jmp 0x4ed1d2
004ed283 mov eax, dword ptr [eax]
004ed285 jmp 0x4ed1fd
004ed28a mov ecx, dword ptr [esp + 0x28]
004ed28e mov dword ptr [esp + 0x9c], 0xffffffff
004ed299 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ed29e mov ecx, dword ptr [esp + 0x94]
004ed2a5 pop edi
004ed2a6 mov dword ptr fs:[0], ecx
004ed2ad pop esi
004ed2ae pop ebp
004ed2af pop ebx
004ed2b0 mov esp, ebp
004ed2b2 pop ebp
004ed2b3 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e6cf0: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
fn_004e6c90: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

