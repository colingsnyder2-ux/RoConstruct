You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_00401de0 at 0x00401de0   (demangled: ?)
Target ABI from its own code: __thiscall, 2 stack argument dword(s) (ret 8). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00401de0 push esi
00401de1 mov esi, ecx
00401de3 mov eax, dword ptr [esi]
00401de5 push edi
00401de6 mov edi, dword ptr [esp + 0x10]
00401dea lea ecx, [eax + edi + 1]
00401dee cmp ecx, eax
00401df0 jle 0x401e6f
00401df2 cmp ecx, edi
00401df4 jle 0x401e6f
00401df6 cmp ecx, dword ptr [esi + 4]
00401df9 jl 0x401e30
00401dfb jmp 0x401e00
00401dfd lea ecx, [ecx]
00401e00 mov eax, dword ptr [esi + 4]
00401e03 cmp eax, 0x3fffffff
00401e08 jg 0x401e6f
00401e0a add eax, eax
00401e0c cmp ecx, eax
00401e0e mov dword ptr [esi + 4], eax
00401e11 jge 0x401e00
00401e13 xor ecx, ecx
00401e15 mov edx, dword ptr [esi + 8]
00401e18 ja 0x401e6f
00401e1a jb 0x401e21
00401e1c cmp eax, -1
00401e1f ja 0x401e6f
00401e21 push eax
00401e22 push edx
00401e23 call dword ptr [0x804110] ; ole32!CoTaskMemRealloc
00401e29 test eax, eax
00401e2b je 0x401e6f
00401e2d mov dword ptr [esi + 8], eax
00401e30 mov eax, dword ptr [esi]
00401e32 test eax, eax
00401e34 jl 0x401e6f
00401e36 mov edx, dword ptr [esi + 4]
00401e39 cmp eax, edx
00401e3b jge 0x401e6f
00401e3d mov ecx, edx
00401e3f sub ecx, eax
00401e41 cmp ecx, edx
00401e43 jg 0x401e6f
00401e45 mov edx, dword ptr [esp + 0xc]
00401e49 push edi
00401e4a push edx
00401e4b push ecx
00401e4c mov ecx, dword ptr [esi + 8]
00401e4f add ecx, eax
00401e51 push ecx
00401e52 call 0x401810 ; ?tcsncpy_s@Checked@ATL@@YAHPADIPBDI@Z
00401e57 mov edx, dword ptr [esi + 8]
00401e5a add esp, 0x10
00401e5d add dword ptr [esi], edi
00401e5f mov eax, dword ptr [esi]
00401e61 pop edi
00401e62 mov byte ptr [eax + edx], 0
00401e66 mov eax, 1
00401e6b pop esi
00401e6c ret 8
00401e6f pop edi
00401e70 xor eax, eax
00401e72 pop esi
00401e73 ret 8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 00401de0  unit: VCWorkspace::?$CComObject  size: 150 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 00401de0
//
// 00401de0  56                   push esi
// 00401de1  8bf1                 mov esi, ecx
// 00401de3  8b06                 mov eax, dword ptr [esi]
// 00401de5  57                   push edi
// 00401de6  8b7c2410             mov edi, dword ptr [esp + 0x10]
// 00401dea  8d4c3801             lea ecx, [eax + edi + 1]
// 00401dee  3bc8                 cmp ecx, eax
// 00401df0  7e7d                 jle 0x401e6f
// 00401df2  3bcf                 cmp ecx, edi
// 00401df4  7e79                 jle 0x401e6f
// 00401df6  3b4e04               cmp ecx, dword ptr [esi + 4]
// 00401df9  7c35                 jl 0x401e30
// 00401dfb  eb03                 jmp 0x401e00
// 00401dfd  8d4900               lea ecx, [ecx]
// 00401e00  8b4604               mov eax, dword ptr [esi + 4]
// 00401e03  3dffffff3f           cmp eax, 0x3fffffff
// 00401e08  7f65                 jg 0x401e6f
// 00401e0a  03c0                 add eax, eax
// 00401e0c  3bc8                 cmp ecx, eax
// 00401e0e  894604               mov dword ptr [esi + 4], eax
// 00401e11  7ded                 jge 0x401e00
// 00401e13  33c9                 xor ecx, ecx
// 00401e15  8b5608               mov edx, dword ptr [esi + 8]
// 00401e18  7755                 ja 0x401e6f
// 00401e1a  7205                 jb 0x401e21
// 00401e1c  83f8ff               cmp eax, -1
// 00401e1f  774e                 ja 0x401e6f
// 00401e21  50                   push eax
// 00401e22  52                   push edx
// 00401e23  ff1510418000         call dword ptr [0x804110]
// 00401e29  85c0                 test eax, eax
// 00401e2b  7442                 je 0x401e6f
// 00401e2d  894608               mov dword ptr [esi + 8], eax
// 00401e30  8b06                 mov eax, dword ptr [esi]
// 00401e32  85c0                 test eax, eax
// 00401e34  7c39                 jl 0x401e6f
// 00401e36  8b5604               mov edx, dword ptr [esi + 4]
// 00401e39  3bc2                 cmp eax, edx
// 00401e3b  7d32                 jge 0x401e6f
// 00401e3d  8bca                 mov ecx, edx
// 00401e3f  2bc8                 sub ecx, eax
// 00401e41  3bca                 cmp ecx, edx
// 00401e43  7f2a                 jg 0x401e6f
// 00401e45  8b54240c             mov edx, dword ptr [esp + 0xc]
// 00401e49  57                   push edi
// 00401e4a  52                   push edx
// 00401e4b  51                   push ecx
// 00401e4c  8b4e08               mov ecx, dword ptr [esi + 8]
// 00401e4f  03c8                 add ecx, eax
// 00401e51  51                   push ecx
// 00401e52  e8b9f9ffff           call 0x401810
// 00401e57  8b5608               mov edx, dword ptr [esi + 8]
// 00401e5a  83c410               add esp, 0x10
// 00401e5d  013e                 add dword ptr [esi], edi
// 00401e5f  8b06                 mov eax, dword ptr [esi]
// 00401e61  5f                   pop edi
// 00401e62  c6041000             mov byte ptr [eax + edx], 0
// 00401e66  b801000000           mov eax, 1
// 00401e6b  5e                   pop esi
// 00401e6c  c20800               ret 8
// 00401e6f  5f                   pop edi
// 00401e70  33c0                 xor eax, eax
// 00401e72  5e                   pop esi
// 00401e73  c20800               ret 8
// library atl-8.0/atl.cpp (function ?Append@CParseBuffer@CRegParser@ATL@@QAEHPBDH@Z)

// roc-lang: cpp
// roc-cl: 50727
// roc-flags: /O2 /GS- /MD
// roc-lib: atl-8.0 atl.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 89.9% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 00401de0 150 bytes unit=VCWorkspace::?$CComObject
candidate @fn_00401de0@16 148 bytes: first divergence at insn 7 (00401df0)
--- target
+++ candidate
@@ -6,14 +6,14 @@
 lea ecx, [eax + edi + 1]
 cmp ecx, eax
-jle 0x401e6f
+jle 0x401e6d
 cmp ecx, edi
-jle 0x401e6f
+jle 0x401e6d
 cmp ecx, dword ptr [esi + 4]
-jl 0x401e30
+jl 0x401e2e
 jmp 0x401e00
 lea ecx, [ecx]
 mov eax, dword ptr [esi + 4]
 cmp eax, 0x3fffffff
-jg 0x401e6f
+jg 0x401e6d
 add eax, eax
 cmp ecx, eax
@@ -21,25 +21,24 @@
 jge 0x401e00
 xor ecx, ecx
-mov edx, dword ptr [esi + 8]
-ja 0x401e6f
-jb 0x401e21
+ja 0x401e6d
 cmp eax, -1
-ja 0x401e6f
+ja 0x401e6d
 push eax
-push edx
+mov eax, dword ptr [esi + 8]
+push eax
 call dword ptr [0]
 test eax, eax
-je 0x401e6f
+je 0x401e6d
 mov dword ptr [esi + 8], eax
 mov eax, dword ptr [esi]
 test eax, eax
-jl 0x401e6f
+jl 0x401e6d
 mov edx, dword ptr [esi + 4]
 cmp eax, edx
-jge 0x401e6f
+jge 0x401e6d
 mov ecx, edx
 sub ecx, eax
 cmp ecx, edx
-jg 0x401e6f
+jg 0x401e6d
 mov edx, dword ptr [esp + 0xc]
 push edi

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <windows.h>

// ATL CRegParser::CParseBuffer layout
struct CParseBuffer {
    int m_nPos;      // +0
    int m_nBufSize;  // +4
    char* m_pBuf;    // +8
};

extern "C" int fn_00401810(char* dst, unsigned size, const char* src, unsigned count); // Checked::tcsncpy_s (cdecl)

extern "C" int __fastcall fn_00401de0(CParseBuffer* self, int unusedEdx, const char* pch, int nChars)
{
    int newSize = self->m_nPos + nChars + 1;
    if (newSize <= self->m_nPos || newSize <= nChars)
        return 0;

    if (newSize >= self->m_nBufSize) {
        do {
            if (self->m_nBufSize > 0x3fffffff)
                return 0;
            self->m_nBufSize *= 2;
        } while (newSize >= self->m_nBufSize);

        // INFERRED: ATL AtlMultiply(size_t) 64-bit overflow check on m_nBufSize * sizeof(char)
        char* pTemp;
        unsigned long long ull = (unsigned long long)(unsigned)self->m_nBufSize * (unsigned long long)sizeof(char);
        if (ull > 0xFFFFFFFFull)
            return 0;
        pTemp = (char*)CoTaskMemRealloc(self->m_pBuf, (ULONG)ull);
        if (pTemp == 0)
            return 0;
        self->m_pBuf = pTemp;
    }

    if (self->m_nPos < 0 || self->m_nPos >= self->m_nBufSize)
        return 0;
    if (self->m_nBufSize - self->m_nPos > self->m_nBufSize)
        return 0;

    fn_00401810(self->m_pBuf + self->m_nPos, self->m_nBufSize - self->m_nPos, pch, nChars);
    self->m_nPos += nChars;
    self->m_pBuf[self->m_nPos] = 0;
    return 1;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.