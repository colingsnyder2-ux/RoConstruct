You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0061abe0 at 0x0061abe0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0061abe0 push ebp
0061abe1 mov ebp, esp
0061abe3 and esp, 0xffffffc0
0061abe6 mov eax, dword ptr fs:[0]
0061abec push -1
0061abee push 0x7d92c8
0061abf3 push eax
0061abf4 mov dword ptr fs:[0], esp
0061abfb sub esp, 0xf0
0061ac01 push edi
0061ac02 mov edi, dword ptr [ebp + 8]
0061ac05 call 0x56cbc0 ; ??$singleton@H@Type@Reflection@RBX@@SAABV012@XZ
0061ac0a cmp dword ptr [edi + 0x14], eax
0061ac0d jne 0x61ac34
0061ac0f lea ecx, [ebp + 8]
0061ac12 call 0x4ad060 ; func_004ad060
0061ac17 push eax
0061ac18 push esi
0061ac19 call 0x612220 ; func_00612220
0061ac1e add esp, 8
0061ac21 mov ecx, dword ptr [esp + 0xf4]
0061ac28 mov dword ptr fs:[0], ecx
0061ac2f pop edi
0061ac30 mov esp, ebp
0061ac32 pop ebp
0061ac33 ret
0061ac34 mov edi, dword ptr [ebp + 8]
0061ac37 call 0x56cc30 ; ??$singleton@_N@Type@Reflection@RBX@@SAABV012@XZ
0061ac3c cmp dword ptr [edi + 0x14], eax
0061ac3f jne 0x61ac69
0061ac41 lea ecx, [ebp + 8]
0061ac44 call 0x4ad000 ; ??$getValue@_N@ConstProperty@Reflection@RBX@@QBE_NXZ
0061ac49 movzx eax, al
0061ac4c push eax
0061ac4d push esi
0061ac4e call 0x6123f0 ; func_006123f0
0061ac53 add esp, 8
0061ac56 mov ecx, dword ptr [esp + 0xf4]
0061ac5d mov dword ptr fs:[0], ecx
0061ac64 pop edi
0061ac65 mov esp, ebp
0061ac67 pop ebp
0061ac68 ret
0061ac69 mov edi, dword ptr [ebp + 8]
0061ac6c call 0x56cca0 ; ??$singleton@M@Type@Reflection@RBX@@SAABV012@XZ
0061ac71 cmp dword ptr [edi + 0x14], eax
0061ac74 jne 0x61aca0
0061ac76 lea ecx, [ebp + 8]
0061ac79 call 0x4ad0c0 ; func_004ad0c0
0061ac7e sub esp, 8
0061ac81 fstp qword ptr [esp]
0061ac84 push esi
0061ac85 call 0x612200 ; func_00612200
0061ac8a add esp, 0xc
0061ac8d mov ecx, dword ptr [esp + 0xf4]
0061ac94 mov dword ptr fs:[0], ecx
0061ac9b pop edi
0061ac9c mov esp, ebp
0061ac9e pop ebp
0061ac9f ret
0061aca0 mov edi, dword ptr [ebp + 8]
0061aca3 call 0x56cd10 ; ??$singleton@N@Type@Reflection@RBX@@SAABV012@XZ
0061aca8 cmp dword ptr [edi + 0x14], eax
0061acab jne 0x61acd7
0061acad lea ecx, [ebp + 8]
0061acb0 call 0x4adc90 ; func_004adc90
0061acb5 sub esp, 8
0061acb8 fstp qword ptr [esp]
0061acbb push esi
0061acbc call 0x612200 ; func_00612200
0061acc1 add esp, 0xc
0061acc4 mov ecx, dword ptr [esp + 0xf4]
0061accb mov dword ptr fs:[0], ecx
0061acd2 pop edi
0061acd3 mov esp, ebp
0061acd5 pop ebp
0061acd6 ret
0061acd7 mov edi, dword ptr [ebp + 8]
0061acda call 0x56cdf0 ; ??$singleton@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Type@Reflectio
0061acdf cmp dword ptr [edi + 0x14], eax
0061ace2 jne 0x61ad3c
0061ace4 lea ecx, [esp + 0x58]
0061ace8 push ecx
0061ace9 lea ecx, [ebp + 8]
0061acec call 0x449410 ; func_00449410
0061acf1 cmp dword ptr [eax + 0x18], 0x10
0061acf5 mov dword ptr [esp + 0xfc], 0
0061ad00 jb 0x61ad07
0061ad02 mov eax, dword ptr [eax + 4]
0061ad05 jmp 0x61ad0a
0061ad07 add eax, 4
0061ad0a push eax
0061ad0b push esi
0061ad0c call 0x612280 ; func_00612280
0061ad11 add esp, 8
0061ad14 lea ecx, [esp + 0x58]
0061ad18 mov dword ptr [esp + 0xfc], 0xffffffff
0061ad23 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0061ad29 mov ecx, dword ptr [esp + 0xf4]
0061ad30 mov dword ptr fs:[0], ecx
0061ad37 pop edi
0061ad38 mov esp, ebp
0061ad3a pop ebp
0061ad3b ret
0061ad3c mov edi, dword ptr [ebp + 8]
0061ad3f call 0x56cae0 ; ??$singleton@V?$shared_ptr@VInstance@RBX@@@boost@@@Type@Reflection@RBX@@SAABV012@XZ
0061ad44 cmp dword ptr [edi + 0x14], eax
0061ad47 jne 0x61ada0
0061ad49 lea edx, [esp + 0x40]
0061ad4d push edx
0061ad4e lea ecx, [ebp + 8]
0061ad51 call 0x61a7e0 ; func_0061a7e0
0061ad56 mov dword ptr [esp + 0xfc], 1
0061ad61 sub esp, 8
0061ad64 mov ecx, esp
0061ad66 mov dword ptr [esp + 0x44], esp
0061ad6a push eax
0061ad6b call 0x559a20 ; ??$?0VInstance@RBX@@@?$shared_ptr@VDescribedBase@Reflection@RBX@@@boost@@QAE@ABV?$shared_p
0061ad70 push esi
0061ad71 call 0x5aa730 ; ?push@?$SharedPtrBridge@VDescribedBase@Reflection@RBX@@@Lua@RBX@@SAXPAUlua_State@@V?$share
0061ad76 add esp, 0xc
0061ad79 lea ecx, [esp + 0x40]
0061ad7d mov dword ptr [esp + 0xfc], 0xffffffff
0061ad88 call 0x600660 ; ??1?$shared_ptr@VChatEnter@@@boost@@QAE@XZ
0061ad8d mov ecx, dword ptr [esp + 0xf4]
0061ad94 mov dword ptr fs:[0], ecx
0061ad9b pop edi
0061ad9c mov esp, ebp
0061ad9e pop ebp
0061ad9f ret
0061ada0 mov edi, dword ptr [ebp + 8]
0061ada3 call 0x56ca70 ; ??$singleton@V?$shared_ptr@VDescribedBase@Reflection@RBX@@@boost@@@Type@Reflection@RBX@@SA
0061ada8 cmp dword ptr [edi + 0x14], eax
0061adab jne 0x61addb
0061adad sub esp, 8
0061adb0 mov eax, esp
0061adb2 mov dword ptr [esp + 0x44], esp
0061adb6 push eax
0061adb7 lea ecx, [ebp + 8]
0061adba call 0x61a850 ; func_0061a850
0061adbf push esi
0061adc0 call 0x5aa730 ; ?push@?$SharedPtrBridge@VDescribedBase@Reflection@RBX@@@Lua@RBX@@SAXPAUlua_State@@V?$share
0061adc5 add esp, 0xc
0061adc8 mov ecx, dword ptr [esp + 0xf4]
0061adcf mov dword ptr fs:[0], ecx
0061add6 pop edi
0061add7 mov esp, ebp
0061add9 pop ebp
0061adda ret
0061addb mov edi, dword ptr [ebp + 8]
0061adde call 0x56ce60 ; ??$singleton@VVector3@G3D@@@Type@Reflection@RBX@@SAABV012@XZ
0061ade3 cmp dword ptr [edi + 0x14], eax
0061ade6 jne 0x61ae16
0061ade8 sub esp, 0xc
0061adeb mov ecx, esp
0061aded mov dword ptr [esp + 0x48], esp
0061adf1 push ecx
0061adf2 lea ecx, [ebp + 8]
0061adf5 call 0x4accd0 ; func_004accd0
0061adfa push esi
0061adfb call 0x5a9040 ; ?pushVector3@Vector3Bridge@Lua@RBX@@SAXPAUlua_State@@VVector3@G3D@@@Z
0061ae00 add esp, 0x10
0061ae03 mov ecx, dword ptr [esp + 0xf4]
0061ae0a mov dword ptr fs:[0], ecx
0061ae11 pop edi
0061ae12 mov esp, ebp
0061ae14 pop ebp
0061ae15 ret
0061ae16 mov edi, dword ptr [ebp + 8]
0061ae19 call 0x599a00 ; ??$singleton@VCoordinateFrame@G3D@@@Type@Reflection@RBX@@SAABV012@XZ
0061ae1e cmp dword ptr [edi + 0x14], eax
0061ae21 jne 0x61ae51
0061ae23 sub esp, 0x30
0061ae26 mov edx, esp
0061ae28 mov dword ptr [esp + 0x6c], esp
0061ae2c push edx
0061ae2d lea ecx, [ebp + 8]
0061ae30 call 0x4ad180 ; func_004ad180
0061ae35 push esi
0061ae36 call 0x5a9000 ; ?pushCoordinateFrame@CoordinateFrameBridge@Lua@RBX@@SAXPAUlua_State@@VCoordinateFrame@G3D@
0061ae3b add esp, 0x34
0061ae3e mov ecx, dword ptr [esp + 0xf4]
0061ae45 mov dword ptr fs:[0], ecx
0061ae4c pop edi
0061ae4d mov esp, ebp
0061ae4f pop ebp
0061ae50 ret
0061ae51 mov edi, dword ptr [ebp + 8]
0061ae54 call 0x56cf40 ; ??$singleton@VColor3@G3D@@@Type@Reflection@RBX@@SAABV012@XZ
0061ae59 cmp dword ptr [edi + 0x14], eax
0061ae5c jne 0x61ae8c
0061ae5e sub esp, 0xc
0061ae61 mov eax, esp
0061ae63 mov dword ptr [esp + 0x48], esp
0061ae67 push eax
0061ae68 lea ecx, [ebp + 8]
0061ae6b call 0x4ad120 ; func_004ad120
0061ae70 push esi
0061ae71 call 0x5a90b0 ; ?pushVector3@Vector3Bridge@Lua@RBX@@SAXPAUlua_State@@VVector3@G3D@@@Z
0061ae76 add esp, 0x10
0061ae79 mov ecx, dword ptr [esp + 0xf4]
0061ae80 mov dword ptr fs:[0], ecx
0061ae87 pop edi
0061ae88 mov esp, ebp
0061ae8a pop ebp
0061ae8b ret
0061ae8c mov edi, dword ptr [ebp + 8]
0061ae8f call 0x56d120 ; ??$singleton@VBrickColor@RBX@@@Type@Reflection@RBX@@SAABV012@XZ
0061ae94 cmp dword ptr [edi + 0x14], eax
0061ae97 jne 0x61aec5
0061ae99 lea ecx, [esp + 0x3c]
0061ae9d push ecx
0061ae9e lea ecx, [ebp + 8]
0061aea1 call 0x4a7460 ; func_004a7460
0061aea6 mov edx, dword ptr [eax]
0061aea8 push edx
0061aea9 push esi
0061aeaa call 0x5a8d90 ; ??$pushNewObject@VBrickColor@RBX@@@?$Bridge@VBrickColor@RBX@@$00@Lua@RBX@@SAPAVBrickColor@
0061aeaf add esp, 8
0061aeb2 mov ecx, dword ptr [esp + 0xf4]
0061aeb9 mov dword ptr fs:[0], ecx
0061aec0 pop edi
0061aec1 mov esp, ebp
0061aec3 pop ebp
0061aec4 ret
0061aec5 mov edi, dword ptr [ebp + 8]
0061aec8 call 0x56cd80 ; ??$singleton@VContentId@RBX@@@Type@Reflection@RBX@@SAABV012@XZ
0061aecd cmp dword ptr [edi + 0x14], eax
0061aed0 jne 0x61aefc
0061aed2 lea eax, [esp + 0x58]
0061aed6 push eax
0061aed7 lea ecx, [ebp + 8]
0061aeda call 0x449410 ; func_00449410
0061aedf cmp dword ptr [eax + 0x18], 0x10
0061aee3 mov dword ptr [esp + 0xfc], 2
0061aeee jb 0x61ad07
0061aef4 mov eax, dword ptr [eax + 4]
0061aef7 jmp 0x61ad0a
0061aefc mov edi, dword ptr [ebp + 8]
0061aeff call 0x593d20 ; ??$singleton@VFunctionRef@Lua@RBX@@@Type@Reflection@RBX@@SAABV012@XZ
0061af04 cmp dword ptr [edi + 0x14], eax
0061af07 jne 0x61af52
0061af09 lea ecx, [esp + 0x58]
0061af0d push ecx
0061af0e lea ecx, [ebp + 8]
0061af11 call 0x61a8c0 ; func_0061a8c0
0061af16 push eax
0061af17 push esi
0061af18 mov dword ptr [esp + 0x104], 3
0061af23 call 0x593c40 ; ?lua_pushfunction@Lua@RBX@@YAXPAUlua_State@@ABVFunctionRef@12@@Z
0061af28 add esp, 8
0061af2b lea ecx, [esp + 0x58]
0061af2f mov dword ptr [esp + 0xfc], 0xffffffff
0061af3a call 0x594470 ; ??1FunctionRef@Lua@RBX@@QAE@XZ
0061af3f mov ecx, dword ptr [esp + 0xf4]
0061af46 mov dword ptr fs:[0], ecx
0061af4d pop edi
0061af4e mov esp, ebp
0061af50 pop ebp
0061af51 ret
0061af52 mov edi, dword ptr [ebp + 8]
0061af55 call 0x56cb50 ; ??$singleton@V?$shared_ptr@$$CBV?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator
0061af5a cmp dword ptr [edi + 0x14], eax
0061af5d jne 0x61b04c
0061af63 lea edx, [esp + 0x40]
0061af67 push edx
0061af68 lea ecx, [ebp + 8]
0061af6b call 0x61a930 ; func_0061a930
0061af70 mov ecx, dword ptr [esp + 0x40]
0061af74 mov dword ptr [esp + 0xfc], 4
0061af7f test ecx, ecx
0061af81 je 0x61b018
0061af87 lea eax, [esp + 0x48]
0061af8b push eax
0061af8c call 0x68fef0 ; ?begin@?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator
0061af91 lea ecx, [esp + 0x50]
0061af95 push ecx
0061af96 mov ecx, dword ptr [esp + 0x44]
0061af9a call 0x68ff20 ; ?end@?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V
0061af9f push 0
0061afa1 lea edx, [esp + 0x4c]
0061afa5 push edx
0061afa6 lea ecx, [esp + 0x58]
0061afaa call 0x41fbe0 ; ??G?$_Vector_const_iterator@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_pt
0061afaf push eax
0061afb0 push esi
0061afb1 call 0x612570 ; func_00612570
0061afb6 add esp, 0xc
0061afb9 lea eax, [esp + 0x50]
0061afbd push eax
0061afbe lea ecx, [esp + 0x4c]
0061afc2 mov edi, 1
0061afc7 call 0x4969c0 ; ??9?$_Const_iterator@$00@?$list@PAV?$linked_streambuf@DU?$char_traits@D@std@@@detail@iostr
0061afcc test al, al
0061afce je 0x61b025
0061afd0 lea ecx, [esp + 0x48]
0061afd4 call 0x413970 ; ??D?$_Vector_const_iterator@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_pt
0061afd9 sub esp, 8
0061afdc mov ecx, esp
0061afde mov dword ptr [esp + 0x44], esp
0061afe2 push eax
0061afe3 call 0x559a20 ; ??$?0VInstance@RBX@@@?$shared_ptr@VDescribedBase@Reflection@RBX@@@boost@@QAE@ABV?$shared_p
0061afe8 push esi
0061afe9 call 0x5aa730 ; ?push@?$SharedPtrBridge@VDescribedBase@Reflection@RBX@@@Lua@RBX@@SAXPAUlua_State@@V?$share
0061afee push edi
0061afef push -2
0061aff1 push esi
0061aff2 call 0x612780 ; func_00612780
0061aff7 add esp, 0x18
0061affa lea ecx, [esp + 0x48]
0061affe call 0x5a87f0 ; ??E?$_Vector_const_iterator@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_pt
0061b003 lea ecx, [esp + 0x50]
0061b007 push ecx
0061b008 lea ecx, [esp + 0x4c]
0061b00c inc edi
0061b00d call 0x4969c0 ; ??9?$_Const_iterator@$00@?$list@PAV?$linked_streambuf@DU?$char_traits@D@std@@@detail@iostr
0061b012 test al, al
0061b014 jne 0x61afd0
0061b016 jmp 0x61b025
0061b018 push 0
0061b01a push 0
0061b01c push esi
0061b01d call 0x612570 ; func_00612570
0061b022 add esp, 0xc
0061b025 lea ecx, [esp + 0x40]
0061b029 mov dword ptr [esp + 0xfc], 0xffffffff
0061b034 call 0x600660 ; ??1?$shared_ptr@VChatEnter@@@boost@@QAE@XZ
0061b039 mov ecx, dword ptr [esp + 0xf4]
0061b040 mov dword ptr fs:[0], ecx
0061b047 pop edi
0061b048 mov esp, ebp
0061b04a pop ebp
0061b04b ret
0061b04c mov edx, dword ptr [ebp + 8]
0061b04f push 0
0061b051 push 0x92fea4
0061b056 push 0x9295b4
0061b05b push 0
0061b05d push edx
0061b05e call 0x6a17c6 ; ___RTDynamicCast
0061b063 add esp, 0x14
0061b066 test eax, eax
0061b068 je 0x61b094
0061b06a mov ecx, dword ptr [ebp + 0xc]
0061b06d mov edx, dword ptr [eax]
0061b06f mov edx, dword ptr [edx + 0x40]
0061b072 push ecx
0061b073 mov ecx, eax
0061b075 call edx
0061b077 push eax
0061b078 push esi
0061b079 call 0x5a9bd0 ; func_005a9bd0
0061b07e mov ecx, dword ptr [esp + 0xfc]
0061b085 add esp, 8
0061b088 mov dword ptr fs:[0], ecx
0061b08f pop edi
0061b090 mov esp, ebp
0061b092 pop ebp
0061b093 ret
0061b094 mov eax, dword ptr [ebp + 8]
0061b097 push 0
0061b099 push 0x92fe70
0061b09e push 0x9295b4
0061b0a3 push 0
0061b0a5 push eax
0061b0a6 call 0x6a17c6 ; ___RTDynamicCast
0061b0ab add esp, 0x14
0061b0ae test eax, eax
0061b0b0 je 0x61b111
0061b0b2 mov ecx, dword ptr [ebp + 0xc]
0061b0b5 mov edx, dword ptr [eax]
0061b0b7 mov edx, dword ptr [edx + 0x30]
0061b0ba push ecx
0061b0bb mov ecx, eax
0061b0bd call edx
0061b0bf test eax, eax
0061b0c1 je 0x61b0e3
0061b0c3 lea ecx, [esp + 0x40]
0061b0c7 push ecx
0061b0c8 lea ecx, [eax + 0xd0]
0061b0ce call 0x42af90 ; ?shared_from_this@?$enable_shared_from_this@VInstance@RBX@@@boost@@QAE?AV?$shared_ptr@VIns
0061b0d3 mov dword ptr [esp + 0xfc], 5
0061b0de jmp 0x61ad61
0061b0e3 mov dword ptr [esp + 0x40], 0
0061b0eb mov dword ptr [esp + 0x44], 0
0061b0f3 sub esp, 8
0061b0f6 lea edx, [esp + 0x48]
0061b0fa mov ecx, esp
0061b0fc mov dword ptr [esp + 0x44], esp
0061b100 mov dword ptr [esp + 0x104], 6
0061b10b push edx
0061b10c jmp 0x61ad6b
0061b111 mov ecx, dword ptr [ebp + 8]
0061b114 mov eax, dword ptr [ecx + 0x14]
0061b117 mov eax, dword ptr [eax + 4]
0061b11a add eax, 4
0061b11d mov edx, 0x10
0061b122 cmp dword ptr [eax + 0x18], edx
0061b125 jb 0x61b12c
0061b127 mov eax, dword ptr [eax + 4]
0061b12a jmp 0x61b12f
0061b12c add eax, 4
0061b12f mov ecx, dword ptr [ecx + 4]
0061b132 cmp dword ptr [ecx + 0x1c], edx
0061b135 jb 0x61b13c
0061b137 mov ecx, dword ptr [ecx + 8]
0061b13a jmp 0x61b13f
0061b13c add ecx, 8
0061b13f push eax
0061b140 push ecx
0061b141 lea ecx, [esp + 0xac]
0061b148 push 0x84419c ; 'Unable to get property %s, type %s'
0061b14d push ecx
0061b14e call 0x509b10 ; ?format@G3D@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PBDZZ
0061b153 add esp, 0x10
0061b156 push eax
0061b157 lea ecx, [esp + 0x80]
0061b15e mov dword ptr [esp + 0x100], 7
0061b169 call 0x409d50 ; ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
0061b16e push 0x8d1bc8
0061b173 lea edx, [esp + 0x80]
0061b17a push edx
0061b17b call 0x6a158c ; __CxxThrowException@8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004ad060: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004ad060(void* self, int unusedEdx);
fn_00612220: cdecl (caller pops), 2 arg(s): extern "C" int fn_00612220(int a1, int a2);
fn_006123f0: cdecl (caller pops), 2 arg(s): extern "C" int fn_006123f0(int a1, int a2);
fn_004ad0c0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004ad0c0(void* self, int unusedEdx);
fn_00612200: cdecl (caller pops), 1 arg(s): extern "C" int fn_00612200(int a1);
fn_004adc90: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004adc90(void* self, int unusedEdx);
fn_00449410: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00449410(void* self, int unusedEdx, int a1);
fn_00612280: cdecl (caller pops), 2 arg(s): extern "C" int fn_00612280(int a1, int a2);
fn_0061a7e0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0061a7e0(void* self, int unusedEdx, int a1);
fn_0061a850: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0061a850(void* self, int unusedEdx, int a1);
fn_004accd0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004accd0(void* self, int unusedEdx, int a1);
fn_004ad180: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004ad180(void* self, int unusedEdx, int a1);
fn_004ad120: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004ad120(void* self, int unusedEdx, int a1);
fn_004a7460: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004a7460(void* self, int unusedEdx, int a1);
fn_0061a8c0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0061a8c0(void* self, int unusedEdx, int a1);
fn_0061a930: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0061a930(void* self, int unusedEdx, int a1);
fn_00612570: cdecl (caller pops), 2 arg(s): extern "C" int fn_00612570(int a1, int a2);
fn_00612780: cdecl (caller pops), 3 arg(s): extern "C" int fn_00612780(int a1, int a2, int a3);
fn_005a9bd0: cdecl (caller pops), 2 arg(s): extern "C" int fn_005a9bd0(int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs-dll roc_espeon_getterstatefirstreloada8939b2ae858d5bc.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by Espeon
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs-dll roc_espeon_getterstatefirstreloada8939b2ae858d5bc.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 11.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0061abe0 1440 bytes unit=RBX::Lua::LuaArguments
candidate _fn_0061abe0 176 bytes: first divergence at insn 0 (0061abe0)
--- target
+++ candidate
@@ -1,423 +1,59 @@
-push ebp
-mov ebp, esp
-and esp, 0xffffffc0
-mov eax, dword ptr fs:[0]
-push -1
-push 0
-push eax
-mov dword ptr fs:[0], esp
-sub esp, 0xf0
-push edi
-mov edi, dword ptr [ebp + 8]
+push esi
+mov esi, dword ptr [esp + 8]
 call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ac34
-lea ecx, [ebp + 8]
+cmp dword ptr [esi + 0x14], eax
+jne 0x61ac0a
+xor edx, edx
+lea ecx, [esp + 8]
 call <out>
 push eax
-push esi
+mov eax, dword ptr [esp + 0x14]
+push eax
 call <out>
 add esp, 8
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
+pop esi
 ret 
-mov edi, dword ptr [ebp + 8]
+mov esi, dword ptr [esp + 8]
 call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ac69
-lea ecx, [ebp + 8]
+cmp dword ptr [esi + 0x14], eax
+jne 0x61ac34
+lea ecx, [esp + 8]
 call <out>
-movzx eax, al
-push eax
-push esi
+mov edx, dword ptr [esp + 0x10]
+movzx ecx, al
+push ecx
+push edx
 call <out>
 add esp, 8
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
+pop esi
 ret 
-mov edi, dword ptr [ebp + 8]
+mov esi, dword ptr [esp + 8]
 call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61aca0
-lea ecx, [ebp + 8]
+cmp dword ptr [esi + 0x14], eax
+jne 0x61ac62
+xor edx, edx
+lea ecx, [esp + 8]
 call <out>
+mov eax, dword ptr [esp + 0x10]
 sub esp, 8
 fstp qword ptr [esp]
-push esi
+push eax
 call <out>
 add esp, 0xc
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
+pop esi
 ret 
-mov edi, dword ptr [ebp + 8]
+mov esi, dword ptr [esp + 8]
 call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61acd7
-lea ecx, [ebp + 8]
+cmp dword ptr [esi + 0x14], eax
+jne 0x61ac8e
+xor edx, edx
+lea ecx, [esp + 8]
 call <out>
+mov ecx, dword ptr [esp + 0x10]
 sub esp, 8
 fstp qword ptr [esp]
-push esi
+push ecx
 call <out>
 add esp, 0xc
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
+pop esi
 ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ad3c
-lea ecx, [esp + 0x58]
-push ecx
-lea ecx, [ebp + 8]
-call <out>
-cmp dword ptr [eax + 0x18], 0x10
-mov dword ptr [esp + 0xfc], 0
-jb 0x61ad07
-mov eax, dword ptr [eax + 4]
-jmp 0x61ad0a
-add eax, 4
-push eax
-push esi
-call <out>
-add esp, 8
-lea ecx, [esp + 0x58]
-mov dword ptr [esp + 0xfc], 0xffffffff
-call dword ptr [0]
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ada0
-lea edx, [esp + 0x40]
-push edx
-lea ecx, [ebp + 8]
-call <out>
-mov dword ptr [esp + 0xfc], 1
-sub esp, 8
-mov ecx, esp
-mov dword ptr [esp + 0x44], esp
-push eax
-call <out>
-push esi
-call <out>
-add esp, 0xc
-lea ecx, [esp + 0x40]
-mov dword ptr [esp + 0xfc], 0xffffffff
-call <out>
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61addb
-sub esp, 8
-mov eax, esp
-mov dword ptr [esp + 0x44], esp
-push eax
-lea ecx, [ebp + 8]
-call <out>
-push esi
-call <out>
-add esp, 0xc
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ae16
-sub esp, 0xc
-mov ecx, esp
-mov dword ptr [esp + 0x48], esp
-push ecx
-lea ecx, [ebp + 8]
-call <out>
-push esi
-call <out>
-add esp, 0x10
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ae51
-sub esp, 0x30
-mov edx, esp
-mov dword ptr [esp + 0x6c], esp
-push edx
-lea ecx, [ebp + 8]
-call <out>
-push esi
-call <out>
-add esp, 0x34
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61ae8c
-sub esp, 0xc
-mov eax, esp
-mov dword ptr [esp + 0x48], esp
-push eax
-lea ecx, [ebp + 8]
-call <out>
-push esi
-call <out>
-add esp, 0x10
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61aec5
-lea ecx, [esp + 0x3c]
-push ecx
-lea ecx, [ebp + 8]
-call <out>
-mov edx, dword ptr [eax]
-push edx
-push esi
-call <out>
-add esp, 8
-mov ecx, dword ptr [esp + 0xf4]
-mov dword ptr fs:[0], ecx
-pop edi
-mov esp, ebp
-pop ebp
-ret 
-mov edi, dword ptr [ebp + 8]
-call <out>
-cmp dword ptr [edi + 0x14], eax
-jne 0x61aefc
-lea eax, [esp + 0x58]
-push eax
-lea ecx, [ebp + 8]
-call <out>
-cmp dword ptr [eax + 0x18], 0x10
-mov dword ptr [esp + 0xfc], 2
-jb 0x61ad07
-mov eax, dword ptr [eax + 4]
-jmp 0x61ad0
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "reflection/property.h"

extern "C" int __fastcall fn_004ad060(void*, int);
extern "C" float __fastcall fn_004ad0c0(void*, int);
extern "C" double __fastcall fn_004adc90(void*, int);
extern "C" void fn_00612220(void*, int);
extern "C" void fn_006123f0(void*, int);
extern "C" void fn_00612200(void*, double);

// INFERRED: Partial recovery only. Original receives lua_State in ESI;
// this explicit parameter does not reproduce that internal calling convention.
// Remaining branches and byte-exact code generation are unresolved.
extern "C" void fn_0061abe0(RBX::Reflection::ConstProperty p, void* state)
{
    using RBX::Reflection::Type;

    if (&p.getDescriptor().type == &Type::singleton<int>())
    {
        fn_00612220(state, fn_004ad060(&p, 0));
        return;
    }
    if (&p.getDescriptor().type == &Type::singleton<bool>())
    {
        fn_006123f0(state, p.getValue<bool>());
        return;
    }
    if (&p.getDescriptor().type == &Type::singleton<float>())
    {
        fn_00612200(state, fn_004ad0c0(&p, 0));
        return;
    }
    if (&p.getDescriptor().type == &Type::singleton<double>())
    {
        fn_00612200(state, fn_004adc90(&p, 0));
        return;
    }
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.