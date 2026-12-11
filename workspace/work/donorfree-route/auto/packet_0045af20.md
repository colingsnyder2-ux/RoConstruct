You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0045af20 at 0x0045af20   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0045af20 push -1
0045af22 push 0x7c2a80
0045af27 mov eax, dword ptr fs:[0]
0045af2d push eax
0045af2e mov dword ptr fs:[0], esp
0045af35 sub esp, 0x10c
0045af3b push esi
0045af3c mov esi, dword ptr [esp + 0x120]
0045af43 mov ecx, esi
0045af45 mov dword ptr [esp + 0x118], 0
0045af50 mov dword ptr [esp + 8], 0
0045af58 call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
0045af5e mov ecx, dword ptr [esp + 0x124]
0045af65 lea eax, [esp + 4]
0045af69 push eax
0045af6a push ecx
0045af6b push 0
0045af6d mov dword ptr [esp + 0x124], 0
0045af78 mov dword ptr [esp + 0x14], 1
0045af80 call dword ptr [0x802af8] ; SHELL32!SHGetSpecialFolderLocation
0045af86 test eax, eax
0045af88 jl 0x45afab
0045af8a mov eax, dword ptr [esp + 4]
0045af8e lea edx, [esp + 0xc]
0045af92 push edx
0045af93 push eax
0045af94 call dword ptr [0x802afc] ; SHELL32!SHGetPathFromIDListA
0045af9a test eax, eax
0045af9c je 0x45afab
0045af9e lea ecx, [esp + 0xc]
0045afa2 push ecx
0045afa3 mov ecx, esi
0045afa5 call dword ptr [0x80244c] ; MSVCP90!??4?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV01@PBD@Z
0045afab mov ecx, dword ptr [esp + 0x110]
0045afb2 mov eax, esi
0045afb4 pop esi
0045afb5 mov dword ptr fs:[0], ecx
0045afbc add esp, 0x118
0045afc2 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
[{'source': 'C:\\Users\\colin\\RoConstruct\\rebuild\\2008-06\\native-classes\\AutoRecover_0045af20.cpp', 'error': 'inputs changed during compile; rerun'}]
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <windows.h>
#include <shlobj.h>

// INFERRED: hidden return slot in [esp+0x120] is a std::string NRVO result; arg 2 is the CSIDL.
extern "C" std::string fn_0045af20(int csidl)
{
    std::string result;
    LPITEMIDLIST pidl;
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) &&
        SHGetPathFromIDListA(pidl, path))
        result = path;
    return result;
}

```
Fix and answer with the full corrected file in one cpp fenced block.