You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?findDisplayMode@@YA?AU_devicemodeA@@PBDH@Z at 0x00430bf0   (demangled: struct _devicemodeA __cdecl findDisplayMode(char const *,int))
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00430bf0 push ebp
00430bf1 mov ebp, esp
00430bf3 and esp, 0xfffffff8
00430bf6 push -1
00430bf8 push 0x7bfb3b
00430bfd mov eax, dword ptr fs:[0]
00430c03 push eax
00430c04 mov dword ptr fs:[0], esp
00430c0b sub esp, 0xc0
00430c11 push ebx
00430c12 mov ebx, dword ptr [ebp + 8]
00430c15 push esi
00430c16 push edi
00430c17 push 0x9c
00430c1c lea eax, [esp + 0x2c]
00430c20 push 0
00430c22 push eax
00430c23 call 0x6a1704 ; _memset
00430c28 mov eax, dword ptr [ebp + 0xc]
00430c2b add esp, 0xc
00430c2e push 0
00430c30 lea edx, [esp + 0x2c]
00430c34 push edx
00430c35 push -1
00430c37 mov ecx, 0x9c
00430c3c push eax
00430c3d mov word ptr [esp + 0x5c], cx
00430c42 call dword ptr [0x802d54] ; USER32!EnumDisplaySettingsExA
00430c48 test eax, eax
00430c4a jne 0x430cba
00430c4c lea ecx, [esp + 0x18]
00430c50 push ecx
00430c51 call 0x569620 ; ?singleton@StandardOut@RBX@@SA?AV?$shared_ptr@VStandardOut@RBX@@@boost@@XZ
00430c56 add esp, 4
00430c59 mov esi, dword ptr [eax]
00430c5b mov dword ptr [esp + 0xd4], 0
00430c66 call dword ptr [0x8022d8] ; KERNEL32!GetLastError
00430c6c push eax
00430c6d push 0x811248 ; 'EnumDisplaySettings failed. GetLastError() == %d'
00430c72 push 3
00430c74 push esi
00430c75 call 0x5693a0 ; ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ
00430c7a mov esi, dword ptr [esp + 0x2c]
00430c7e add esp, 0x10
00430c81 mov dword ptr [esp + 0xd4], 0xffffffff
00430c8c test esi, esi
00430c8e je 0x430cba
00430c90 lea edx, [esi + 4]
00430c93 or eax, 0xffffffff
00430c96 lock xadd dword ptr [edx], eax
00430c9a jne 0x430cba
00430c9c mov edx, dword ptr [esi]
00430c9e mov eax, dword ptr [edx + 4]
00430ca1 mov ecx, esi
00430ca3 call eax
00430ca5 lea ecx, [esi + 8]
00430ca8 or edx, 0xffffffff
00430cab lock xadd dword ptr [ecx], edx
00430caf jne 0x430cba
00430cb1 mov eax, dword ptr [esi]
00430cb3 mov edx, dword ptr [eax + 8]
00430cb6 mov ecx, esi
00430cb8 call edx
00430cba mov eax, dword ptr [esp + 0x94]
00430cc1 fild dword ptr [esp + 0x94]
00430cc8 test eax, eax
00430cca jge 0x430cd2
00430ccc fadd qword ptr [0x811240]
00430cd2 mov ecx, dword ptr [esp + 0x98]
00430cd9 fild dword ptr [esp + 0x98]
00430ce0 test ecx, ecx
00430ce2 jge 0x430cea
00430ce4 fadd qword ptr [0x811240]
00430cea fdivp st(1)
00430cec mov eax, dword ptr [ebp + 0xc]
00430cef mov ecx, 0x27
00430cf4 lea esi, [esp + 0x28]
00430cf8 mov edi, ebx
00430cfa rep movsd dword ptr es:[edi], dword ptr [esi]
00430cfc xor esi, esi
00430cfe push esi
00430cff lea edx, [esp + 0x2c]
00430d03 push edx
00430d04 push esi
00430d05 push eax
00430d06 fstp qword ptr [esp + 0x28]
00430d0a call dword ptr [0x802d54] ; USER32!EnumDisplaySettingsExA
00430d10 test eax, eax
00430d12 je 0x430de4
00430d18 fld1
00430d1a fdiv qword ptr [esp + 0x18]
00430d1e fstp qword ptr [esp + 0x20]
00430d22 mov edi, dword ptr [esp + 0x94]
00430d29 mov ecx, edi
00430d2b inc esi
00430d2c mov dword ptr [esp + 0x10], ecx
00430d30 fild dword ptr [esp + 0x10]
00430d34 mov dword ptr [esp + 0x14], esi
00430d38 test ecx, ecx
00430d3a jge 0x430d42
00430d3c fadd qword ptr [0x811240]
00430d42 mov ecx, dword ptr [esp + 0x98]
00430d49 mov edx, ecx
00430d4b mov dword ptr [esp + 0x10], edx
00430d4f fild dword ptr [esp + 0x10]
00430d53 test edx, edx
00430d55 jge 0x430d5d
00430d57 fadd qword ptr [0x811240]
00430d5d fdivp st(1)
00430d5f fsubr qword ptr [esp + 0x18]
00430d63 fabs
00430d65 fmul qword ptr [esp + 0x20]
00430d69 fcomp qword ptr [0x811230]
00430d6f fnstsw ax
00430d71 test ah, 0x41
00430d74 jp 0x430dc6
00430d76 mov eax, dword ptr [ebx + 0x68]
00430d79 cmp eax, dword ptr [esp + 0x90]
00430d80 jne 0x430dc6
00430d82 mov edx, dword ptr [ebx + 0x78]
00430d85 cmp edx, dword ptr [esp + 0xa0]
00430d8c jne 0x430dc6
00430d8e mov edx, dword ptr [ebx + 0x70]
00430d91 imul ecx, edi
00430d94 imul edx, dword ptr [ebx + 0x6c]
00430d98 mov esi, dword ptr [ebp + 0x10]
00430d9b mov eax, esi
00430d9d sub eax, edx
00430d9f cdq
00430da0 xor eax, edx
00430da2 sub eax, edx
00430da4 mov dword ptr [esp + 0x10], eax
00430da8 mov eax, esi
00430daa sub eax, ecx
00430dac mov ecx, dword ptr [esp + 0x10]
00430db0 cdq
00430db1 xor eax, edx
00430db3 sub eax, edx
00430db5 cmp eax, ecx
00430db7 jge 0x430dc6
00430db9 mov ecx, 0x27
00430dbe lea esi, [esp + 0x28]
00430dc2 mov edi, ebx
00430dc4 rep movsd dword ptr es:[edi], dword ptr [esi]
00430dc6 mov esi, dword ptr [esp + 0x14]
00430dca mov ecx, dword ptr [ebp + 0xc]
00430dcd push 0
00430dcf lea eax, [esp + 0x2c]
00430dd3 push eax
00430dd4 push esi
00430dd5 push ecx
00430dd6 call dword ptr [0x802d54] ; USER32!EnumDisplaySettingsExA
00430ddc test eax, eax
00430dde jne 0x430d22
00430de4 mov ecx, dword ptr [esp + 0xcc]
00430deb pop edi
00430dec mov dword ptr [ebx + 0x28], 0x180000
00430df3 pop esi
00430df4 mov eax, ebx
00430df6 mov dword ptr fs:[0], ecx
00430dfd pop ebx
00430dfe mov esp, ebp
00430e00 pop ebp
00430e01 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from templates-boost-1_34_1 roc_manual_mainframe_0fe43c76eb69f1fe.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: templates-boost-1_34_1 roc_manual_mainframe_0fe43c76eb69f1fe.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 90.2% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 00430bf0 530 bytes unit=CMainFrame
candidate ?findDisplayMode@@YA?AU_devicemodeA@@PBDH@Z 532 bytes: first divergence at insn 8 (00430c0b)
--- target
+++ candidate
@@ -7,11 +7,10 @@
 push eax
 mov dword ptr fs:[0], esp
-sub esp, 0xc0
+sub esp, 0xc8
 push ebx
-mov ebx, dword ptr [ebp + 8]
 push esi
 push edi
 push 0x9c
-lea eax, [esp + 0x2c]
+lea eax, [esp + 0x34]
 push 0
 push eax
@@ -20,19 +19,19 @@
 add esp, 0xc
 push 0
-lea edx, [esp + 0x2c]
+lea edx, [esp + 0x34]
 push edx
 push -1
 mov ecx, 0x9c
 push eax
-mov word ptr [esp + 0x5c], cx
+mov word ptr [esp + 0x64], cx
 call dword ptr [0]
 test eax, eax
-jne 0x430cba
+jne 0x430cb9
 lea ecx, [esp + 0x18]
 push ecx
 call <out>
 add esp, 4
-mov esi, dword ptr [eax]
-mov dword ptr [esp + 0xd4], 0
+mov esi, dword ptr [esp + 0x18]
+mov dword ptr [esp + 0xdc], 0
 call dword ptr [0]
 push eax
@@ -43,11 +42,11 @@
 mov esi, dword ptr [esp + 0x2c]
 add esp, 0x10
-mov dword ptr [esp + 0xd4], 0xffffffff
+mov dword ptr [esp + 0xdc], 0xffffffff
 test esi, esi
-je 0x430cba
+je 0x430cb9
 lea edx, [esi + 4]
 or eax, 0xffffffff
 lock xadd dword ptr [edx], eax
-jne 0x430cba
+jne 0x430cb9
 mov edx, dword ptr [esi]
 mov eax, dword ptr [edx + 4]
@@ -57,39 +56,40 @@
 or edx, 0xffffffff
 lock xadd dword ptr [ecx], edx
-jne 0x430cba
+jne 0x430cb9
 mov eax, dword ptr [esi]
 mov edx, dword ptr [eax + 8]
 mov ecx, esi
 call edx
-mov eax, dword ptr [esp + 0x94]
-fild dword ptr [esp + 0x94]
+mov eax, dword ptr [esp + 0x9c]
+fild dword ptr [esp + 0x9c]
 test eax, eax
-jge 0x430cd2
+jge 0x430cd1
 fadd qword ptr [0]
-mov ecx, dword ptr [esp + 0x98]
-fild dword ptr [esp + 0x98]
+mov ecx, dword ptr [esp + 0xa0]
+fild dword ptr [esp + 0xa0]
 test ecx, ecx
-jge 0x430cea
+jge 0x430ce9
 fadd qword ptr [0]
+mov ebx, dword ptr [ebp + 8]
 fdivp st(1)
 mov eax, dword ptr [ebp + 0xc]
 mov ecx, 0x27
-lea esi, [esp + 0x28]
+lea esi, [esp + 0x30]
 mov edi, ebx
 rep movsd dword ptr es:[edi], dword ptr [esi]
 xor esi, esi
 push esi
-lea edx, [esp + 0x2c]
+lea edx, [esp + 0x34]
 push edx
 push esi
 push eax
-fstp qword ptr [esp + 0x28]
+fstp qword ptr [esp + 0x30]
 call dword ptr [0]
 test eax, eax
-je 0x430de4
+je 0x430de6
 fld1 
-fdiv qword ptr [esp + 0x18]
-fstp qword ptr [esp + 0x20]
-mov edi, dword ptr [esp + 0x94]
+fdiv qword ptr [esp + 0x20]
+fstp qword ptr [esp + 0x28]
+mov edi, dword ptr [esp + 0x9c]
 mov ecx, edi
 inc esi
@@ -98,27 +98,27 @@
 mov dword ptr [esp + 0x14], esi
 test ecx, ecx
-jge 0x430d42
+jge 0x430d44
 fadd qword ptr [0]
-mov ecx, dword ptr [esp + 0x98]
+mov ecx, dword ptr [esp + 0xa0]
 mov edx, ecx
 mov dword ptr [esp + 0x10], edx
 fild dword ptr [esp + 0x10]
 test edx, edx
-jge 0x430d5d
+jge 0x430d5f
 fadd qword ptr [0]
 fdivp st(1)
-fsubr qword ptr [esp + 0x18]
+fsubr qword ptr [esp + 0x20]
 fabs 
-fmul qword ptr [esp + 0x20]
+fmul qword ptr [esp + 0x28]
 fcomp qword ptr [0]
 fnstsw ax
 test ah, 0x41
-jp 0x430dc6
+jp 0x430dc8
 mov eax, dword ptr [ebx + 0x68]
-cmp eax, dword ptr [esp + 0x90]
-jne 0x430dc6
+cmp eax, dword ptr [esp + 0x98]
+jne 0x430dc8
 mov edx, dword ptr [ebx + 0x78]
-cmp edx, dword ptr [esp + 0xa0]
-jne 0x430dc6
+cmp edx, dword ptr [esp + 0xa8]
+jne 0x430dc8
 mov edx, dword ptr [ebx + 0x70]
 imul ecx, edi
@@ -138,7 +138,7 @@
 sub eax, edx
 cmp eax, ecx
-jge 0x430dc6
+jge 0x430dc8
 mov ecx, 0x27
-lea esi, [esp + 0x28]
+lea esi, [esp + 0x30]
 mov edi, ebx
 rep movsd dword ptr es:[edi], dword ptr [esi]
@@ -146,5 +146,5 @@
 mov ecx, dword ptr [ebp + 0xc]
 push 0
-lea eax, [esp + 0x2c]
+lea eax, [esp + 0x34]
 push eax
 push esi
@@ -152,6 +152,6 @@
 call dword ptr [0]
 test eax, eax
-jne 0x430d22
-mov ecx, dword ptr [esp + 0xcc]
+jne 0x430d24
+mov ecx, dword ptr [esp + 0xd4]
 pop edi
 mov dword ptr [ebx + 0x28], 0x180000

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <windows.h>
#include <math.h>
#include <string.h>
#include "util/StandardOut.h"

// INFERRED: header path and MESSAGE_ERROR enum name
DEVMODEA findDisplayMode(const char* deviceName, int targetPixels)
{
    DEVMODEA dm;
    memset(&dm, 0, sizeof(dm));
    dm.dmSize = sizeof(DEVMODEA);

    if (!EnumDisplaySettingsExA(deviceName, ENUM_CURRENT_SETTINGS, &dm, 0))
    {
        // INFERRED: named shared_ptr local so its stack slot can be shared with FP spill temps
        boost::shared_ptr<RBX::StandardOut> so = RBX::StandardOut::singleton();
        so->print(RBX::MESSAGE_ERROR,
            "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
    }

    double aspect = (double)dm.dmPelsWidth / (double)dm.dmPelsHeight;

    DEVMODEA best = dm;

    int i = 0;
    while (EnumDisplaySettingsExA(deviceName, i, &dm, 0))
    {
        double inv = 1.0 / aspect;
        ++i;
        // INFERRED: tolerance constant (value at 0x811230)
        if (fabs(aspect - (double)dm.dmPelsWidth / (double)dm.dmPelsHeight) * inv <= 0.01
            && best.dmBitsPerPel == dm.dmBitsPerPel
            && best.dmDisplayFrequency == dm.dmDisplayFrequency)
        {
            int bestDiff = abs(targetPixels - (int)(best.dmPelsHeight * best.dmPelsWidth));
            int curDiff = abs(targetPixels - (int)(dm.dmPelsHeight * dm.dmPelsWidth));
            if (curDiff < bestDiff)
                best = dm;
        }
    }

    best.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
    return best;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.