You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_006f4e60 at 0x006f4e60   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
006f4e60 push -1
006f4e62 push 0x7e3572
006f4e67 mov eax, dword ptr fs:[0]
006f4e6d push eax
006f4e6e sub esp, 8
006f4e71 push ebp
006f4e72 push esi
006f4e73 push edi
006f4e74 mov eax, dword ptr [0x965cc0]
006f4e79 xor eax, esp
006f4e7b push eax
006f4e7c lea eax, [esp + 0x18]
006f4e80 mov dword ptr fs:[0], eax
006f4e86 lea ecx, [esp + 0x10]
006f4e8a mov dword ptr [esp + 0x14], 0
006f4e92 call dword ptr [0x803f04] ; mfc90!#316
006f4e98 mov edi, dword ptr [esp + 0x2c]
006f4e9c mov ecx, edi
006f4e9e mov dword ptr [esp + 0x20], 0
006f4ea6 call dword ptr [0x803ee0] ; mfc90!#910
006f4eac mov ecx, edi
006f4eae mov esi, eax
006f4eb0 call dword ptr [0x802fe0] ; mfc90!#3178
006f4eb6 add eax, eax
006f4eb8 push eax
006f4eb9 lea ecx, [esp + 0x14]
006f4ebd call dword ptr [0x803384] ; mfc90!#2691
006f4ec3 mov edi, eax
006f4ec5 mov al, byte ptr [esi]
006f4ec7 test al, al
006f4ec9 je 0x6f4ef7
006f4ecb mov ebp, dword ptr [0x80280c] ; MSVCR90!_ismbblead
006f4ed1 cmp al, 0x26
006f4ed3 jne 0x6f4ed8
006f4ed5 mov byte ptr [edi], al
006f4ed7 inc edi
006f4ed8 movsx eax, byte ptr [esi]
006f4edb push eax
006f4edc call ebp
006f4ede add esp, 4
006f4ee1 test eax, eax
006f4ee3 je 0x6f4eeb
006f4ee5 mov cl, byte ptr [esi]
006f4ee7 mov byte ptr [edi], cl
006f4ee9 inc edi
006f4eea inc esi
006f4eeb mov dl, byte ptr [esi]
006f4eed inc esi
006f4eee mov byte ptr [edi], dl
006f4ef0 mov al, byte ptr [esi]
006f4ef2 inc edi
006f4ef3 test al, al
006f4ef5 jne 0x6f4ed1
006f4ef7 push -1
006f4ef9 lea ecx, [esp + 0x14]
006f4efd mov byte ptr [edi], 0
006f4f00 call dword ptr [0x803380] ; mfc90!#5835
006f4f06 lea ecx, [esp + 0x14]
006f4f0a call dword ptr [0x803f04] ; mfc90!#316
006f4f10 mov esi, dword ptr [esp + 0x30]
006f4f14 mov byte ptr [esp + 0x20], 1
006f4f19 test esi, esi
006f4f1b jne 0x6f4f24
006f4f1d lea eax, [esp + 0x10]
006f4f21 push eax
006f4f22 jmp 0x6f4f7f
006f4f24 cmp esi, 0xa
006f4f27 lea ecx, [esp + 0x10]
006f4f2b jge 0x6f4f41
006f4f2d call dword ptr [0x803ee0] ; mfc90!#910
006f4f33 push eax
006f4f34 push esi
006f4f35 push 0x859644 ; '&%i %s'
006f4f3a lea ecx, [esp + 0x20]
006f4f3e push ecx
006f4f3f jmp 0x6f4f71
006f4f41 jne 0x6f4f5f
006f4f43 call dword ptr [0x803ee0] ; mfc90!#910
006f4f49 push eax
006f4f4a lea edx, [esp + 0x18]
006f4f4e push 0x85963c ; '1&0 %s'
006f4f53 push edx
006f4f54 call dword ptr [0x803edc] ; mfc90!#2539
006f4f5a add esp, 0xc
006f4f5d jmp 0x6f4f7a
006f4f5f call dword ptr [0x803ee0] ; mfc90!#910
006f4f65 push eax
006f4f66 push esi
006f4f67 push 0x859634 ; '%i %s'
006f4f6c lea eax, [esp + 0x20]
006f4f70 push eax
006f4f71 call dword ptr [0x803edc] ; mfc90!#2539
006f4f77 add esp, 0x10
006f4f7a lea ecx, [esp + 0x14]
006f4f7e push ecx
006f4f7f mov esi, dword ptr [esp + 0x2c]
006f4f83 mov ecx, esi
006f4f85 call dword ptr [0x803ed4] ; mfc90!#300
006f4f8b lea ecx, [esp + 0x14]
006f4f8f call dword ptr [0x803f14] ; mfc90!#601
006f4f95 lea ecx, [esp + 0x10]
006f4f99 call dword ptr [0x803f14] ; mfc90!#601
006f4f9f mov eax, esi
006f4fa1 mov ecx, dword ptr [esp + 0x18]
006f4fa5 mov dword ptr fs:[0], ecx
006f4fac pop ecx
006f4fad pop edi
006f4fae pop esi
006f4faf pop ebp
006f4fb0 add esp, 0x14
006f4fb3 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from xtp-11.2.2-shared-mfc-string-calls roc_espclaude_3b1ba1467e3c49e0.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by EspClaude
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /MD /GS /EHsc /Ob1
// roc-lib: xtp-11.2.2-shared-mfc-string-calls roc_espclaude_3b1ba1467e3c49e0.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 59.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 006f4e60 340 bytes unit=CXTPControlWindowList
candidate _fn_006f4e60 331 bytes: first divergence at insn 4 (006f4e6e)
--- target
+++ candidate
@@ -3,19 +3,14 @@
 mov eax, dword ptr fs:[0]
 push eax
+mov dword ptr fs:[0], esp
 sub esp, 8
-push ebp
 push esi
 push edi
-mov eax, dword ptr [0]
-xor eax, esp
-push eax
-lea eax, [esp + 0x18]
-mov dword ptr fs:[0], eax
-lea ecx, [esp + 0x10]
-mov dword ptr [esp + 0x14], 0
+lea ecx, [esp + 8]
+mov dword ptr [esp + 0xc], 0
 call dword ptr [0]
-mov edi, dword ptr [esp + 0x2c]
+mov edi, dword ptr [esp + 0x24]
 mov ecx, edi
-mov dword ptr [esp + 0x20], 0
+mov dword ptr [esp + 0x18], 0
 call dword ptr [0]
 mov ecx, edi
@@ -24,13 +19,14 @@
 add eax, eax
 push eax
-lea ecx, [esp + 0x14]
+lea ecx, [esp + 0xc]
 call dword ptr [0]
 mov edi, eax
 mov al, byte ptr [esi]
 test al, al
-je 0x6f4ef7
+je 0x6f4eed
+push ebp
 mov ebp, dword ptr [0]
 cmp al, 0x26
-jne 0x6f4ed8
+jne 0x6f4ecd
 mov byte ptr [edi], al
 inc edi
@@ -40,5 +36,5 @@
 add esp, 4
 test eax, eax
-je 0x6f4eeb
+je 0x6f4ee0
 mov cl, byte ptr [esi]
 mov byte ptr [edi], cl
@@ -51,61 +47,59 @@
 inc edi
 test al, al
-jne 0x6f4ed1
+jne 0x6f4ec6
+pop ebp
 push -1
-lea ecx, [esp + 0x14]
+lea ecx, [esp + 0xc]
 mov byte ptr [edi], 0
 call dword ptr [0]
-lea ecx, [esp + 0x14]
+lea ecx, [esp + 0xc]
 call dword ptr [0]
-mov esi, dword ptr [esp + 0x30]
-mov byte ptr [esp + 0x20], 1
+mov esi, dword ptr [esp + 0x28]
+mov byte ptr [esp + 0x18], 1
 test esi, esi
-jne 0x6f4f24
-lea eax, [esp + 0x10]
-push eax
-jmp 0x6f4f7f
+je 0x6f4fa5
 cmp esi, 0xa
-lea ecx, [esp + 0x10]
-jge 0x6f4f41
+lea ecx, [esp + 8]
+jge 0x6f4f73
 call dword ptr [0]
 push eax
 push esi
 push 0
-lea ecx, [esp + 0x20]
-push ecx
-jmp 0x6f4f71
-jne 0x6f4f5f
+lea eax, [esp + 0x18]
+push eax
+call dword ptr [0]
+add esp, 0x10
+lea eax, [esp + 0xc]
+mov esi, dword ptr [esp + 0x20]
+push eax
+mov ecx, esi
+call dword ptr [0]
+lea ecx, [esp + 0xc]
+call dword ptr [0]
+lea ecx, [esp + 8]
+call dword ptr [0]
+mov ecx, dword ptr [esp + 0x10]
+pop edi
+mov eax, esi
+pop esi
+mov dword ptr fs:[0], ecx
+add esp, 0x14
+ret 
+jne 0x6f4f91
 call dword ptr [0]
 push eax
-lea edx, [esp + 0x18]
+lea ecx, [esp + 0x10]
 push 0
-push edx
+push ecx
 call dword ptr [0]
 add esp, 0xc
-jmp 0x6f4f7a
+jmp 0x6f4f3b
 call dword ptr [0]
 push eax
 push esi
 push 0
-lea eax, [esp + 0x20]
-push eax
-call dword ptr [0]
-add esp, 0x10
-lea ecx, [esp + 0x14]
-push ecx
-mov esi, dword ptr [esp + 0x2c]
-mov ecx, esi
-call dword ptr [0]
-lea ecx, [esp + 0x14]
-call dword ptr [0]
-lea ecx, [esp + 0x10]
-call dword ptr [0]
-mov eax, esi
-mov ecx, dword ptr [esp + 0x18]
-mov dword ptr fs:[0], ecx
-pop ecx
-pop edi
-pop esi
-pop ebp
-add esp, 0x14
-ret 
+lea edx, [esp + 0x18]
+push edx
+jmp 0x6f4f32
+lea eax, [esp + 8]
+jmp 0x6f4f3f

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <afx.h>
#include <mbctype.h>

// INFERRED: The supplied analog is empty. Accessor calls and return structure
// follow the disassembly; byte-exact code generation has not been verified.
#pragma inline_depth(0)

extern "C" CString __cdecl fn_006f4e60(const CString& text, int number)
{
    CString escaped;
    const char* src = text;
    char* dst = escaped.GetBuffer(text.GetLength() * 2);

    while (*src)
    {
        if (*src == '&')
            *dst++ = *src;
        if (_ismbblead(*src))
            *dst++ = *src++;
        *dst++ = *src++;
    }

    *dst = 0;
    escaped.ReleaseBuffer(-1);

    CString result;
    if (number != 0)
    {
        if (number < 10)
            result.Format("&%i %s", number, (const char*)escaped);
        else if (number == 10)
            result.Format("1&0 %s", (const char*)escaped);
        else
            result.Format("%i %s", number, (const char*)escaped);
    }

    return number == 0 ? escaped : result;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.