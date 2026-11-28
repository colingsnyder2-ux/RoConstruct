You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?HandleRPCPacket@ProfiledRakPeer@@IAE_NPBDHUSystemAddress@@@Z at 0x004bff40   (demangled: protected: bool __thiscall ProfiledRakPeer::HandleRPCPacket(char const *,int,struct SystemAddress))
Target ABI from its own code: __thiscall, 4 stack argument dword(s) (ret 16). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>, <arg4>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004bff40 push ebp
004bff41 lea ebp, [esp - 0x38]
004bff45 sub esp, 0x38
004bff48 push -1
004bff4a push 0x7c937c
004bff4f mov eax, dword ptr fs:[0]
004bff55 push eax
004bff56 mov dword ptr fs:[0], esp
004bff5d sub esp, 0x43c
004bff63 mov eax, dword ptr [ebp + 0x44]
004bff66 push ebx
004bff67 push esi
004bff68 mov esi, dword ptr [ebp + 0x40]
004bff6b push edi
004bff6c xor ebx, ebx
004bff6e push ebx
004bff6f mov edi, ecx
004bff71 push eax
004bff72 push esi
004bff73 lea ecx, [ebp - 0x120]
004bff79 mov dword ptr [ebp + 0x30], edi
004bff7c call 0x4a5120 ; ??0BitStream@RakNet@@QAE@PAEI_N@Z
004bff81 lea ecx, [ebp - 0x234]
004bff87 mov dword ptr [ebp - 4], ebx
004bff8a call 0x4a5090 ; ??0BitStream@RakNet@@QAE@XZ
004bff8f mov edx, dword ptr [ebp + 0x48]
004bff92 mov ax, word ptr [ebp + 0x4c]
004bff96 lea ecx, [ebp - 0x234]
004bff9c mov dword ptr [ebp + 0x1c], ecx
004bff9f push 8
004bffa1 lea ecx, [ebp - 0x120]
004bffa7 mov byte ptr [ebp - 4], 1
004bffab mov dword ptr [ebp + 0x10], edi
004bffae mov dword ptr [ebp + 8], edx
004bffb1 mov word ptr [ebp + 0xc], ax
004bffb5 call 0x4a5470 ; ?IgnoreBits@BitStream@RakNet@@QAEXH@Z
004bffba cmp byte ptr [esi], 0x18
004bffbd jne 0x4bffd4
004bffbf push 0x28
004bffc1 lea ecx, [ebp - 0x120]
004bffc7 call 0x4a5470 ; ?IgnoreBits@BitStream@RakNet@@QAEXH@Z
004bffcc mov ecx, dword ptr [esi + 1]
004bffcf mov dword ptr [ebp + 0x14], ecx
004bffd2 jmp 0x4bffd7
004bffd4 mov dword ptr [ebp + 0x14], ebx
004bffd7 mov eax, dword ptr [ebp - 0x118]
004bffdd lea esi, [eax + 1]
004bffe0 cmp esi, dword ptr [ebp - 0x120]
004bffe6 jg 0x4c0049
004bffe8 mov ecx, eax
004bffea and ecx, 7
004bffed mov edx, 0x80
004bfff2 sar edx, cl
004bfff4 mov ecx, dword ptr [ebp - 0x114]
004bfffa sar eax, 3
004bfffd test byte ptr [eax + ecx], dl
004c0000 mov dword ptr [ebp - 0x118], esi
004c0006 setne bl
004c0009 test bl, bl
004c000b je 0x4c0071
004c000d push 0
004c000f lea edx, [ebp - 0x120]
004c0015 push edx
004c0016 lea eax, [ebp - 0x448]
004c001c push 0x100
004c0021 push eax
004c0022 call 0x4ba230 ; ?Instance@StringCompressor@@SAPAV1@XZ
004c0027 mov ecx, eax
004c0029 call 0x4ba650 ; ?DecodeString@StringCompressor@@QAE_NPADHPAVBitStream@RakNet@@H@Z
004c002e test al, al
004c0030 je 0x4c0049
004c0032 lea ecx, [ebp - 0x448]
004c0038 push ecx
004c0039 lea ecx, [edi + 0x6fc]
004c003f call 0x4d3d30 ; ?GetIndexFromFunctionName@RPCMap@@QAEEPBD@Z
004c0044 mov byte ptr [ebp + 0x2c], al
004c0047 jmp 0x4c0088
004c0049 lea ecx, [ebp - 0x234]
004c004f mov byte ptr [ebp - 4], 0
004c0053 call 0x4a51a0 ; ??1BitStream@RakNet@@QAE@XZ
004c0058 lea ecx, [ebp - 0x120]
004c005e mov dword ptr [ebp - 4], 0xffffffff
004c0065 call 0x4a51a0 ; ??1BitStream@RakNet@@QAE@XZ
004c006a xor al, al
004c006c jmp 0x4c03ff
004c0071 push 1
004c0073 push 8
004c0075 lea edx, [ebp + 0x2c]
004c0078 push edx
004c0079 lea ecx, [ebp - 0x120]
004c007f call 0x4a52c0 ; ?ReadCompressed@BitStream@RakNet@@AAE_NPAEH_N@Z
004c0084 test al, al
004c0086 je 0x4c0049
004c0088 mov eax, dword ptr [ebp - 0x118]
004c008e lea esi, [eax + 1]
004c0091 cmp esi, dword ptr [ebp - 0x120]
004c0097 jg 0x4c0049
004c0099 mov ecx, eax
004c009b and ecx, 7
004c009e mov edx, 0x80
004c00a3 sar edx, cl
004c00a5 mov ecx, dword ptr [ebp - 0x114]
004c00ab sar eax, 3
004c00ae push 1
004c00b0 test byte ptr [eax + ecx], dl
004c00b3 push 0x20
004c00b5 lea edx, [ebp + 4]
004c00b8 push edx
004c00b9 lea ecx, [ebp - 0x120]
004c00bf setne byte ptr [ebp + 0x37]
004c00c3 mov dword ptr [ebp - 0x118], esi
004c00c9 call 0x4a52c0 ; ?ReadCompressed@BitStream@RakNet@@AAE_NPAEH_N@Z
004c00ce test al, al
004c00d0 je 0x4c0049
004c00d6 lea eax, [ebp + 0x47]
004c00d9 push eax
004c00da lea ecx, [ebp - 0x120]
004c00e0 call 0x4a5050 ; ??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z
004c00e5 test al, al
004c00e7 je 0x4c0049
004c00ed cmp byte ptr [ebp + 0x47], 0
004c00f1 je 0x4c010a
004c00f3 lea ecx, [ebp + 0x20]
004c00f6 push ecx
004c00f7 lea ecx, [ebp - 0x120]
004c00fd call 0x4bcef0 ; ??$Read@UNetworkID@@@BitStream@RakNet@@QAE_NAAUNetworkID@@@Z
004c0102 test al, al
004c0104 je 0x4c0049
004c010a cmp byte ptr [ebp + 0x2c], 0xff
004c010e je 0x4c0049
004c0114 mov edx, dword ptr [ebp + 0x2c]
004c0117 push edx
004c0118 lea ecx, [edi + 0x6fc]
004c011e call 0x4d3d10 ; ?GetNodeFromIndex@RPCMap@@QAEPAURPCNode@@E@Z
004c0123 mov edi, eax
004c0125 test edi, edi
004c0127 je 0x4c0049
004c012d mov al, byte ptr [edi + 8]
004c0130 cmp al, 1
004c0132 jne 0x4c013e
004c0134 cmp byte ptr [ebp + 0x47], 0
004c0138 je 0x4c0049
004c013e test al, al
004c0140 jne 0x4c014c
004c0142 cmp byte ptr [ebp + 0x47], 1
004c0146 je 0x4c0049
004c014c mov esi, dword ptr [ebp + 0x30]
004c014f test bl, bl
004c0151 je 0x4c0204
004c0157 mov eax, dword ptr [ebp + 0x4c]
004c015a mov ecx, dword ptr [ebp + 0x48]
004c015d push 1
004c015f push 0
004c0161 push eax
004c0162 push ecx
004c0163 mov ecx, esi
004c0165 call 0x4bfde0 ; ?GetRemoteSystemFromSystemAddress@ProfiledRakPeer@@IBEPAURemoteSystemStruct@1@USystemAddre
004c016a test eax, eax
004c016c je 0x4c0204
004c0172 lea ecx, [ebp - 0x348]
004c0178 call 0x4a5090 ; ??0BitStream@RakNet@@QAE@XZ
004c017d push 1
004c017f push 8
004c0181 lea edx, [ebp + 0x40]
004c0184 push edx
004c0185 lea ecx, [ebp - 0x348]
004c018b mov byte ptr [ebp - 4], 2
004c018f mov byte ptr [ebp + 0x40], 7
004c0193 call 0x4a5600 ; ?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z
004c0198 mov ecx, dword ptr [edi]
004c019a push 0
004c019c lea eax, [ebp - 0x348]
004c01a2 push eax
004c01a3 push 0x100
004c01a8 push ecx
004c01a9 call 0x4ba230 ; ?Instance@StringCompressor@@SAPAV1@XZ
004c01ae mov ecx, eax
004c01b0 call 0x4ba4f0 ; ?EncodeString@StringCompressor@@QAEXPBDHPAVBitStream@RakNet@@H@Z
004c01b5 mov dl, byte ptr [ebp + 0x2c]
004c01b8 push 1
004c01ba push 8
004c01bc lea eax, [ebp + 0x40]
004c01bf push eax
004c01c0 lea ecx, [ebp - 0x348]
004c01c6 mov byte ptr [ebp + 0x40], dl
004c01c9 call 0x4a5790 ; ?WriteCompressed@BitStream@RakNet@@AAEXPBEH_N@Z
004c01ce mov ecx, dword ptr [ebp + 0x4c]
004c01d1 mov edx, dword ptr [ebp + 0x48]
004c01d4 mov eax, dword ptr [ebp - 0x348]
004c01da push 0
004c01dc push 0
004c01de push ecx
004c01df mov ecx, dword ptr [ebp - 0x33c]
004c01e5 push edx
004c01e6 push 0
004c01e8 push 0
004c01ea push 1
004c01ec push eax
004c01ed push ecx
004c01ee mov ecx, esi
004c01f0 call 0x4bd630 ; ?SendBuffered@ProfiledRakPeer@@IAEXPBDHW4PacketPriority@@W4PacketReliability@@DUSystemAddr
004c01f5 lea ecx, [ebp - 0x348]
004c01fb mov byte ptr [ebp - 4], 1
004c01ff call 0x4a51a0 ; ??1BitStream@RakNet@@QAE@XZ
004c0204 cmp dword ptr [ebp + 4], 0
004c0208 mov edx, dword ptr [edi]
004c020a mov dword ptr [ebp + 0x18], edx
004c020d jne 0x4c0270
004c020f cmp byte ptr [ebp + 0x47], 0
004c0213 mov dword ptr [ebp], 0
004c021a je 0x4c025f
004c021c mov ecx, dword ptr [esi + 0x900]
004c0222 test ecx, ecx
004c0224 je 0x4c0362
004c022a mov edx, dword ptr [ebp + 0x20]
004c022d sub esp, 0xc
004c0230 mov eax, esp
004c0232 mov dword ptr [eax], edx
004c0234 mov edx, dword ptr [ebp + 0x24]
004c0237 mov dword ptr [eax + 4], edx
004c023a mov edx, dword ptr [ebp + 0x28]
004c023d mov dword ptr [eax + 8], edx
004c0240 call 0x4d4180 ; ?GET_OBJECT_FROM_ID@NetworkIDManager@@QAEPAXUNetworkID@@@Z
004c0245 test eax, eax
004c0247 je 0x4c0362
004c024d mov edx, dword ptr [edi + 4]
004c0250 lea ecx, [ebp]
004c0253 push ecx
004c0254 push eax
004c0255 call edx
004c0257 add esp, 8
004c025a jmp 0x4c0362
004c025f mov ecx, dword ptr [edi + 4]
004c0262 lea eax, [ebp]
004c0265 push eax
004c0266 call ecx
004c0268 add esp, 4
004c026b jmp 0x4c0362
004c0270 mov ecx, dword ptr [ebp - 0x120]
004c0276 sub ecx, dword ptr [ebp - 0x118]
004c027c je 0x4c0049
004c0282 lea eax, [ecx + 7]
004c0285 sar eax, 3
004c0288 xor bl, bl
004c028a cmp eax, 0x100000
004c028f jge 0x4c02d7
004c0291 add eax, 8
004c0294 cmp eax, 0x400
004c0299 jg 0x4c02b3
004c029b call 0x6a1560 ; __alloca_probe_16
004c02a0 mov eax, esp
004c02a2 test eax, eax
004c02a4 je 0x4c02d3
004c02a6 mov dword ptr [eax], 0xcccc
004c02ac add eax, 8
004c02af mov bl, 1
004c02b1 jmp 0x4c02e6
004c02b3 add ecx, 7
004c02b6 sar ecx, 3
004c02b9 add ecx, 8
004c02bc push ecx
004c02bd call dword ptr [0x8028b0] ; MSVCR90!malloc
004c02c3 add esp, 4
004c02c6 test eax, eax
004c02c8 je 0x4c02d3
004c02ca mov dword ptr [eax], 0xdddd
004c02d0 add eax, 8
004c02d3 mov bl, 1
004c02d5 jmp 0x4c02e6
004c02d7 add ecx, 7
004c02da sar ecx, 3
004c02dd push ecx
004c02de call 0x6a0920 ; func_006a0920
004c02e3 add esp, 4
004c02e6 mov edx, dword ptr [ebp + 4]
004c02e9 push 0
004c02eb mov esi, eax
004c02ed push edx
004c02ee push esi
004c02ef lea ecx, [ebp - 0x120]
004c02f5 call 0x4a5210 ; ?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z
004c02fa test al, al
004c02fc je 0x4c0049
004c0302 cmp byte ptr [ebp + 0x47], 0
004c0306 mov dword ptr [ebp], esi
004c0309 je 0x4c0346
004c030b mov eax, dword ptr [ebp + 0x30]
004c030e mov ecx, dword ptr [eax + 0x900]
004c0314 test ecx, ecx
004c0316 je 0x4c0352
004c0318 mov edx, dword ptr [ebp + 0x20]
004c031b sub esp, 0xc
004c031e mov eax, esp
004c0320 mov dword ptr [eax], edx
004c0322 mov edx, dword ptr [ebp + 0x24]
004c0325 mov dword ptr [eax + 4], edx
004c0328 mov edx, dword ptr [ebp + 0x28]
004c032b mov dword ptr [eax + 8], edx
004c032e call 0x4d4180 ; ?GET_OBJECT_FROM_ID@NetworkIDManager@@QAEPAXUNetworkID@@@Z
004c0333 test eax, eax
004c0335 je 0x4c0352
004c0337 mov edx, dword ptr [edi + 4]
004c033a lea ecx, [ebp]
004c033d push ecx
004c033e push eax
004c033f call edx
004c0341 add esp, 8
004c0344 jmp 0x4c0352
004c0346 mov ecx, dword ptr [edi + 4]
004c0349 lea eax, [ebp]
004c034c push eax
004c034d call ecx
004c034f add esp, 4
004c0352 test bl, bl
004c0354 jne 0x4c035f
004c0356 push esi
004c0357 call 0x6a067a ; ??3@YAXPAX@Z
004c035c add esp, 4
004c035f mov esi, dword ptr [ebp + 0x30]
004c0362 cmp byte ptr [ebp + 0x37], 0
004c0366 je 0x4c03dc
004c0368 lea ecx, [ebp - 0x348]
004c036e call 0x4a5090 ; ??0BitStream@RakNet@@QAE@XZ
004c0373 push 1
004c0375 push 8
004c0377 lea edx, [ebp + 0x44]
004c037a push edx
004c037b lea ecx, [ebp - 0x348]
004c0381 mov byte ptr [ebp - 4], 3
004c0385 mov byte ptr [ebp + 0x44], 0xc
004c0389 call 0x4a5600 ; ?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z
004c038e mov eax, dword ptr [ebp - 0x234]
004c0394 mov ecx, dword ptr [ebp - 0x228]
004c039a add eax, 7
004c039d sar eax, 3
004c03a0 push eax
004c03a1 push ecx
004c03a2 lea ecx, [ebp - 0x348]
004c03a8 call 0x4a5700 ; ?Write@BitStream@RakNet@@QAEXPBDH@Z
004c03ad mov eax, dword ptr [ebp + 0x4c]
004c03b0 mov ecx, dword ptr [ebp + 0x48]
004c03b3 mov edx, dword ptr [esi]
004c03b5 mov edx, dword ptr [edx + 0x34]
004c03b8 push 0
004c03ba push eax
004c03bb push ecx
004c03bc push 0
004c03be push 2
004c03c0 push 1
004c03c2 lea eax, [ebp - 0x348]
004c03c8 push eax
004c03c9 mov ecx, esi
004c03cb call edx
004c03cd lea ecx, [ebp - 0x348]
004c03d3 mov byte ptr [ebp - 4], 1
004c03d7 call 0x4a51a0 ; ??1BitStream@RakNet@@QAE@XZ
004c03dc lea ecx, [ebp - 0x234]
004c03e2 mov byte ptr [ebp - 4], 0
004c03e6 call 0x4a51a0 ; ??1BitStream@RakNet@@QAE@XZ
004c03eb lea ecx, [ebp - 0x120]
004c03f1 mov dword ptr [ebp - 4], 0xffffffff
004c03f8 call 0x4a51a0 ; ??1BitStream@RakNet@@QAE@XZ
004c03fd mov al, 1
004c03ff lea esp, [ebp - 0x454]
004c0405 mov ecx, dword ptr [ebp - 0xc]
004c0408 mov dword ptr fs:[0], ecx
004c040f pop edi
004c0410 pop esi
004c0411 pop ebx
004c0412 add ebp, 0x38
004c0415 mov esp, ebp
004c0417 pop ebp
004c0418 ret 0x10
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (ProfiledRakPeer.h)
#pragma once

#include "RakPeer.h"
#include "util/Profiling.h"

class ProfiledRakPeer : public RakPeer
{
    RBX::Profiling::CodeProfiler* profiler;

public:
    explicit ProfiledRakPeer(RBX::Profiling::CodeProfiler* profiler) : profiler(profiler) {}
    virtual bool RunUpdateCycle();
};

## LIBRARY FUNCTION: this target is vendor code from openrbx-raknet roc_espclaude_74a6e31c3da6b639.cpp, real name ?HandleRPCPacket@RakPeer@@IAE_NPBDHUSystemAddress@@@Z. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 004bff40  unit: ProfiledRakPeer  size: 1243 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 004bff40
//
// 004bff40  55                   push ebp
// 004bff41  8d6c24c8             lea ebp, [esp - 0x38]
// 004bff45  83ec38               sub esp, 0x38
// 004bff48  6aff                 push -1
// 004bff4a  687c937c00           push 0x7c937c
// 004bff4f  64a100000000         mov eax, dword ptr fs:[0]
// 004bff55  50                   push eax
// 004bff56  64892500000000       mov dword ptr fs:[0], esp
// 004bff5d  81ec3c040000         sub esp, 0x43c
// 004bff63  8b4544               mov eax, dword ptr [ebp + 0x44]
// 004bff66  53                   push ebx
// 004bff67  56                   push esi
// 004bff68  8b7540               mov esi, dword ptr [ebp + 0x40]
// 004bff6b  57                   push edi
// 004bff6c  33db                 xor ebx, ebx
// 004bff6e  53                   push ebx
// 004bff6f  8bf9                 mov edi, ecx
// 004bff71  50                   push eax
// 004bff72  56                   push esi
// 004bff73  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004bff79  897d30               mov dword ptr [ebp + 0x30], edi
// 004bff7c  e89f51feff           call 0x4a5120
// 004bff81  8d8dccfdffff         lea ecx, [ebp - 0x234]
// 004bff87  895dfc               mov dword ptr [ebp - 4], ebx
// 004bff8a  e80151feff           call 0x4a5090
// 004bff8f  8b5548               mov edx, dword ptr [ebp + 0x48]
// 004bff92  668b454c             mov ax, word ptr [ebp + 0x4c]
// 004bff96  8d8dccfdffff         lea ecx, [ebp - 0x234]
// 004bff9c  894d1c               mov dword ptr [ebp + 0x1c], ecx
// 004bff9f  6a08                 push 8
// 004bffa1  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004bffa7  c645fc01             mov byte ptr [ebp - 4], 1
// 004bffab  897d10               mov dword ptr [ebp + 0x10], edi
// 004bffae  895508               mov dword ptr [ebp + 8], edx
// 004bffb1  6689450c             mov word ptr [ebp + 0xc], ax
// 004bffb5  e8b654feff           call 0x4a5470
// 004bffba  803e18               cmp byte ptr [esi], 0x18
// 004bffbd  7515                 jne 0x4bffd4
// 004bffbf  6a28                 push 0x28
// 004bffc1  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004bffc7  e8a454feff           call 0x4a5470
// 004bffcc  8b4e01               mov ecx, dword ptr [esi + 1]
// 004bffcf  894d14               mov dword ptr [ebp + 0x14], ecx
// 004bffd2  eb03                 jmp 0x4bffd7
// 004bffd4  895d14               mov dword ptr [ebp + 0x14], ebx
// 004bffd7  8b85e8feffff         mov eax, dword ptr [ebp - 0x118]
// 004bffdd  8d7001               lea esi, [eax + 1]
// 004bffe0  3bb5e0feffff         cmp esi, dword ptr [ebp - 0x120]
// 004bffe6  7f61                 jg 0x4c0049
// 004bffe8  8bc8                 mov ecx, eax
// 004bffea  83e107               and ecx, 7
// 004bffed  ba80000000           mov edx, 0x80
// 004bfff2  d3fa                 sar edx, cl
// 004bfff4  8b8decfeffff         mov ecx, dword ptr [ebp - 0x114]
// 004bfffa  c1f803               sar eax, 3
// 004bfffd  841408               test byte ptr [eax + ecx], dl
// 004c0000  89b5e8feffff         mov dword ptr [ebp - 0x118], esi
// 004c0006  0f95c3               setne bl
// 004c0009  84db                 test bl, bl
// 004c000b  7464                 je 0x4c0071
// 004c000d  6a00                 push 0
// 004c000f  8d95e0feffff         lea edx, [ebp - 0x120]
// 004c0015  52                   push edx
// 004c0016  8d85b8fbffff         lea eax, [ebp - 0x448]
// 004c001c  6800010000           push 0x100
// 004c0021  50                   push eax
// 004c0022  e809a2ffff           call 0x4ba230
// 004c0027  8bc8                 mov ecx, eax
// 004c0029  e822a6ffff           call 0x4ba650
// 004c002e  84c0                 test al, al
// 004c0030  7417                 je 0x4c0049
// 004c0032  8d8db8fbffff         lea ecx, [ebp - 0x448]
// 004c0038  51                   push ecx
// 004c0039  8d8ffc060000         lea ecx, [edi + 0x6fc]
// 004c003f  e8ec3c0100           call 0x4d3d30
// 004c0044  88452c               mov byte ptr [ebp + 0x2c], al
// 004c0047  eb3f                 jmp 0x4c0088
// 004c0049  8d8dccfdffff         lea ecx, [ebp - 0x234]
// 004c004f  c645fc00             mov byte ptr [ebp - 4], 0
// 004c0053  e84851feff           call 0x4a51a0
// 004c0058  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004c005e  c745fcffffffff       mov dword ptr [ebp - 4], 0xffffffff
// 004c0065  e83651feff           call 0x4a51a0
// 004c006a  32c0                 xor al, al
// 004c006c  e98e030000           jmp 0x4c03ff
// 004c0071  6a01                 push 1
// 004c0073  6a08                 push 8
// 004c0075  8d552c               lea edx, [ebp + 0x2c]
// 004c0078  52                   push edx
// 004c0079  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004c007f  e83c52feff           call 0x4a52c0
// 004c0084  84c0                 test al, al
// 004c0086  74c1                 je 0x4c0049
// 004c0088  8b85e8feffff         mov eax, dword ptr [ebp - 0x118]
// 004c008e  8d7001               lea esi, [eax + 1]
// 004c0091  3bb5e0feffff         cmp esi, dword ptr [ebp - 0x120]
// 004c0097  7fb0                 jg 0x4c0049
// 004c0099  8bc8                 mov ecx, eax
// 004c009b  83e107               and ecx, 7
// 004c009e  ba80000000           mov edx, 0x80
// 004c00a3  d3fa                 sar edx, cl
// 004c00a5  8b8decfeffff         mov ecx, dword ptr [ebp - 0x114]
// 004c00ab  c1f803               sar eax, 3
// 004c00ae  6a01                 push 1
// 004c00b0  841408               test byte ptr [eax + ecx], dl
// 004c00b3  6a20                 push 0x20
// 004c00b5  8d5504               lea edx, [ebp + 4]
// 004c00b8  52                   push edx
// 004c00b9  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004c00bf  0f954537             setne byte ptr [ebp + 0x37]
// 004c00c3  89b5e8feffff         mov dword ptr [ebp - 0x118], esi
// 004c00c9  e8f251feff           call 0x4a52c0
// 004c00ce  84c0                 test al, al
// 004c00d0  0f8473ffffff         je 0x4c0049
// 004c00d6  8d4547               lea eax, [ebp + 0x47]
// 004c00d9  50                   push eax
// 004c00da  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004c00e0  e86b4ffeff           call 0x4a5050
// 004c00e5  84c0                 test al, al
// 004c00e7  0f845cffffff         je 0x4c0049
// 004c00ed  807d4700             cmp byte ptr [ebp + 0x47], 0
// 004c00f1  7417                 je 0x4c010a
// 004c00f3  8d4d20               lea ecx, [ebp + 0x20]
// 004c00f6  51                   push ecx
// 004c00f7  8d8de0feffff         lea ecx, [ebp - 0x120]
// 004c00fd  e8eecdffff           call 0x4bcef0
// 004c0102  84c0                 test al, al
// 004c0104  0f843fffffff         je 0x4c0049
// 004c010a  807d2cff             cmp byte ptr [ebp + 0x2c], 0xff
// 004c010e  0f8435ffffff         je 0x4c0049
// 004c0114  8b552c               mov edx, dword ptr [ebp + 0x2c]
// 004c0117  52                   push edx
// 004c0118  8d8ffc060000         lea ecx, [edi + 0x6fc]
// 004c011e  e8ed3b0100           call 0x4d3d10
// 004c0123  8bf8                 mov edi, eax
// 004c0125  85ff                 test edi, edi
// 004c0127  0f841cffffff         je 0x4c0049
// 004c012d  8a4708               mov al, byte ptr [edi + 8]
// 004c0130  3c01                 cmp al, 1
// 004c0132  750a                 jne 0x4c013e
// 004c0134  807d4700             cmp byte ptr [ebp + 0x47], 0
// 004c0138  0f840bffffff         je 0x4c0049
// 004c013e  84c0                 test al, al
// 004c0140  750a                 jne 0x4c014c
// 004c0142  807d4701             cmp byte ptr [ebp + 0x47], 1
// 004c0146  0f84fdfeffff         je 0x4c0049
// 004c014c  8b7530               mov esi, dword ptr [ebp + 0x30]
// 004c014f  84db                 test bl, bl
// 004c0151  0f84ad000000         je 0x4c0204
// 004c0157  8b454c               mov eax, dword ptr [ebp + 0x4c]
// 004c015a  8b4d48               mov ecx, dword ptr [ebp + 0x48]
// 004c015d  6a01                 push 1
// 004c015f  6a00                 push 0
// 004c0161  50                   push eax
// 004c0162  51                   push ecx
// 004c0163  8bce                 mov ecx, esi
// 004c0165  e876fcffff           call 0x4bfde0
// 004c016a  85c0                 test eax, eax
// 004c016c  0f8492000000         je 0x4c0204
// 004c0172  8d8db8fcffff         lea ecx, [ebp - 0x348]
// 004c0178  e8134ffeff           call 0x4a5090
// 004c017d  6a01                 push 1
// 004c017f  6a08                 push 8
// 004c0181  8d5540               lea edx, [ebp + 0x40]
// 004c0184  52                   push edx
// 004c0185  8d8db8fcffff         lea ecx, [ebp - 0x348]
// 004c018b  c645fc02             mov byte ptr [ebp - 4], 2
// 004c018f  c6454007             mov byte ptr [ebp + 0x40], 7
// 004c0193  e86854feff           call 0x4a5600
// 004c0198  8b0f                 mov ecx, dword ptr [edi]
// 004
```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// ProfiledRakPeer.cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include "ProfiledRakPeer.h"

bool ProfiledRakPeer::RunUpdateCycle()
{
    RBX::Profiling::Mark mark(*profiler, false);
    return RakPeer::RunUpdateCycle();
}


## Your previous answer had no cpp code block; answer with exactly one fenced block.