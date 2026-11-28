You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0050f2e0 at 0x0050f2e0   (demangled: ?)
Target ABI from its own code: __stdcall, 2 argument dword(s) (ret 8)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0050f2e0 mov eax, dword ptr [esp + 4]
0050f2e4 cmp eax, 7
0050f2e7 ja 0x50f33b
0050f2e9 jmp dword ptr [eax*4 + 0x50f340]
0050f2f0 mov eax, dword ptr [esp + 8]
0050f2f4 push eax
0050f2f5 call 0x50eaf0 ; ?encodePPMASCII@GImage@G3D@@ABEXAAVBinaryOutput@2@@Z
0050f2fa ret 8
0050f2fd mov edx, dword ptr [esp + 8]
0050f301 push edx
0050f302 call 0x50ba30 ; ?encodePPM@GImage@G3D@@ABEXAAVBinaryOutput@2@@Z
0050f307 ret 8
0050f30a mov eax, dword ptr [esp + 8]
0050f30e push eax
0050f30f call 0x50b700 ; ?encodePNG@GImage@G3D@@ABEXAAVBinaryOutput@2@@Z
0050f314 ret 8
0050f317 mov edx, dword ptr [esp + 8]
0050f31b push edx
0050f31c call 0x50e8a0 ; ?encodeJPEG@GImage@G3D@@ABEXAAVBinaryOutput@2@@Z
0050f321 ret 8
0050f324 mov eax, dword ptr [esp + 8]
0050f328 push eax
0050f329 call 0x50aef0 ; ?encodeBMP@GImage@G3D@@ABEXAAVBinaryOutput@2@@Z
0050f32e ret 8
0050f331 mov edx, dword ptr [esp + 8]
0050f335 push edx
0050f336 call 0x50b1a0 ; ?encodeTGA@GImage@G3D@@ABEXAAVBinaryOutput@2@@Z
0050f33b ret 8
0050f33e mov edi, edi
0050f340 pop ss
0050f341 push eax
0050f343 add byte ptr [ebx + esi*8], ah
0050f346 push eax
0050f347 add byte ptr [ecx], dh
0050f349 push eax
0050f34b add byte ptr [ebx], bh
0050f34d push eax
0050f34f add byte ptr [ebx], bh
0050f351 push eax
0050f353 add byte ptr [edx], cl
0050f355 push eax
0050f357 add al, dh
0050f359 push eax
0050f35b add ch, bh
0050f35d push eax
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from g3d-6.09-rbx2008 G3Dcpp/roc_export_df9dd825b863ce4d.cpp, real name ?encode@GImage@G3D@@QBEXW4Format@12@AAVBinaryOutput@2@@Z. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0050f2e0  unit: seg_00500000  size: 128 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0050f2e0
//
// 0050f2e0  8b442404             mov eax, dword ptr [esp + 4]
// 0050f2e4  83f807               cmp eax, 7
// 0050f2e7  7752                 ja 0x50f33b
// 0050f2e9  ff248540f35000       jmp dword ptr [eax*4 + 0x50f340]
// 0050f2f0  8b442408             mov eax, dword ptr [esp + 8]
// 0050f2f4  50                   push eax
// 0050f2f5  e8f6f7ffff           call 0x50eaf0
// 0050f2fa  c20800               ret 8
// 0050f2fd  8b542408             mov edx, dword ptr [esp + 8]
// 0050f301  52                   push edx
// 0050f302  e829c7ffff           call 0x50ba30
// 0050f307  c20800               ret 8
// 0050f30a  8b442408             mov eax, dword ptr [esp + 8]
// 0050f30e  50                   push eax
// 0050f30f  e8ecc3ffff           call 0x50b700
// 0050f314  c20800               ret 8
// 0050f317  8b542408             mov edx, dword ptr [esp + 8]
// 0050f31b  52                   push edx
// 0050f31c  e87ff5ffff           call 0x50e8a0
// 0050f321  c20800               ret 8
// 0050f324  8b442408             mov eax, dword ptr [esp + 8]
// 0050f328  50                   push eax
// 0050f329  e8c2bbffff           call 0x50aef0
// 0050f32e  c20800               ret 8
// 0050f331  8b542408             mov edx, dword ptr [esp + 8]
// 0050f335  52                   push edx
// 0050f336  e865beffff           call 0x50b1a0
// 0050f33b  c20800               ret 8
// 0050f33e  8bff                 mov edi, edi
// 0050f340  17                   pop ss
// 0050f341  f350                 push eax
// 0050f343  0024f3               add byte ptr [ebx + esi*8], ah
// 0050f346  50                   push eax
// 0050f347  0031                 add byte ptr [ecx], dh
// 0050f349  f350                 push eax
// 0050f34b  003b                 add byte ptr [ebx], bh
// 0050f34d  f350                 push eax
// 0050f34f  003b                 add byte ptr [ebx], bh
// 0050f351  f350                 push eax
// 0050f353  000a                 add byte ptr [edx], cl
// 0050f355  f350                 push eax
// 0050f357  00f0                 add al, dh
// 0050f359  f250                 push eax
// 0050f35b  00fd                 add ch, bh
// 0050f35d  f250                 push eax
// library g3d-6.09-rbx2008/G3Dcpp\roc_export_df9dd825b863ce4d.cpp (function ?encode@GImage@G3D@@QBEXW4Format@12@AAVBinaryOutput@2@@Z)

// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS /EHsc /MD
// roc-lib: g3d-6.09-rbx2008 G3Dcpp/roc_export_df9dd825b863ce4d.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 0.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0050f2e0 128 bytes unit=seg_00500000

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "G3D/GImage.h"

namespace G3D {

void GImage::encode(Format format, BinaryOutput& out) const {
    switch (format) {
    case JPEG:
        encodeJPEG(out);
        break;

    case BMP:
        encodeBMP(out);
        break;

    case TGA:
        encodeTGA(out);
        break;

    case PNG:
        encodePNG(out);
        break;

    case PPM_ASCII:
        encodePPMASCII(out);
        break;

    case PPM:
        encodePPM(out);
        break;

    default:
        break;
    }
}

} // namespace G3D

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.