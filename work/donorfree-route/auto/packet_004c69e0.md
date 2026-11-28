You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004c69e0 at 0x004c69e0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004c69e0 mov eax, dword ptr [esp + 4]
004c69e4 mov edx, dword ptr [eax + 4]
004c69e7 push ebx
004c69e8 push ebp
004c69e9 push esi
004c69ea push edi
004c69eb mov edi, eax
004c69ed test edx, edx
004c69ef jne 0x4c6a29
004c69f1 mov ebx, dword ptr [eax + 8]
004c69f4 mov ecx, dword ptr [edi]
004c69f6 mov esi, ecx
004c69f8 and esi, 0xfffffffe
004c69fb test ebx, ebx
004c69fd je 0x4c6a0a
004c69ff mov edx, dword ptr [ebx]
004c6a01 xor edx, ecx
004c6a03 and edx, 1
004c6a06 xor edx, ecx
004c6a08 mov dword ptr [ebx], edx
004c6a0a mov ecx, dword ptr [esp + 0x18]
004c6a0e mov edx, dword ptr [ecx]
004c6a10 and edx, 0xfffffffe
004c6a13 cmp edx, eax
004c6a15 jne 0x4c6aeb
004c6a1b mov edx, dword ptr [ecx]
004c6a1d and edx, 1
004c6a20 or edx, ebx
004c6a22 mov dword ptr [ecx], edx
004c6a24 jmp 0x4c6afd
004c6a29 mov ecx, dword ptr [eax + 8]
004c6a2c test ecx, ecx
004c6a2e jne 0x4c6a34
004c6a30 mov ebx, edx
004c6a32 jmp 0x4c69f4
004c6a34 mov edi, ecx
004c6a36 mov ecx, dword ptr [edi + 4]
004c6a39 test ecx, ecx
004c6a3b je 0x4c6a49
004c6a3d lea ecx, [ecx]
004c6a40 mov edi, ecx
004c6a42 mov ecx, dword ptr [edi + 4]
004c6a45 test ecx, ecx
004c6a47 jne 0x4c6a40
004c6a49 mov ebx, dword ptr [edi + 8]
004c6a4c cmp edi, eax
004c6a4e je 0x4c69f4
004c6a50 mov ecx, dword ptr [edx]
004c6a52 and ecx, 1
004c6a55 or ecx, edi
004c6a57 mov dword ptr [edx], ecx
004c6a59 mov edx, dword ptr [eax + 4]
004c6a5c mov dword ptr [edi + 4], edx
004c6a5f cmp edi, dword ptr [eax + 8]
004c6a62 je 0x4c6a96
004c6a64 mov ecx, dword ptr [edi]
004c6a66 mov esi, ecx
004c6a68 and esi, 0xfffffffe
004c6a6b test ebx, ebx
004c6a6d je 0x4c6a7a
004c6a6f mov edx, dword ptr [ebx]
004c6a71 xor edx, ecx
004c6a73 and edx, 1
004c6a76 xor edx, ecx
004c6a78 mov dword ptr [ebx], edx
004c6a7a mov ecx, dword ptr [edi]
004c6a7c and ecx, 0xfffffffe
004c6a7f mov dword ptr [ecx + 4], ebx
004c6a82 mov edx, dword ptr [eax + 8]
004c6a85 mov dword ptr [edi + 8], edx
004c6a88 mov ecx, dword ptr [eax + 8]
004c6a8b mov edx, dword ptr [ecx]
004c6a8d and edx, 1
004c6a90 or edx, edi
004c6a92 mov dword ptr [ecx], edx
004c6a94 jmp 0x4c6a98
004c6a96 mov esi, edi
004c6a98 mov ecx, dword ptr [esp + 0x18]
004c6a9c mov edx, dword ptr [ecx]
004c6a9e and edx, 0xfffffffe
004c6aa1 cmp edx, eax
004c6aa3 jne 0x4c6ab0
004c6aa5 mov edx, dword ptr [ecx]
004c6aa7 and edx, 1
004c6aaa or edx, edi
004c6aac mov dword ptr [ecx], edx
004c6aae jmp 0x4c6ac2
004c6ab0 mov ecx, dword ptr [eax]
004c6ab2 and ecx, 0xfffffffe
004c6ab5 cmp dword ptr [ecx + 4], eax
004c6ab8 jne 0x4c6abf
004c6aba mov dword ptr [ecx + 4], edi
004c6abd jmp 0x4c6ac2
004c6abf mov dword ptr [ecx + 8], edi
004c6ac2 mov ecx, dword ptr [edi]
004c6ac4 xor ecx, dword ptr [eax]
004c6ac6 and ecx, 1
004c6ac9 xor ecx, dword ptr [eax]
004c6acb mov dword ptr [edi], ecx
004c6acd mov ebp, dword ptr [edi]
004c6acf mov edx, dword ptr [eax]
004c6ad1 and edx, 1
004c6ad4 and ebp, 0xfffffffe
004c6ad7 or ebp, edx
004c6ad9 mov dword ptr [edi], ebp
004c6adb mov edx, dword ptr [eax]
004c6add and ecx, 1
004c6ae0 and edx, 0xfffffffe
004c6ae3 or edx, ecx
004c6ae5 mov dword ptr [eax], edx
004c6ae7 mov edi, eax
004c6ae9 jmp 0x4c6b5b
004c6aeb mov ecx, dword ptr [eax]
004c6aed and ecx, 0xfffffffe
004c6af0 cmp dword ptr [ecx + 4], eax
004c6af3 jne 0x4c6afa
004c6af5 mov dword ptr [ecx + 4], ebx
004c6af8 jmp 0x4c6afd
004c6afa mov dword ptr [ecx + 8], ebx
004c6afd mov ebp, dword ptr [esp + 0x1c]
004c6b01 cmp dword ptr [ebp], eax
004c6b04 jne 0x4c6b2c
004c6b06 cmp dword ptr [eax + 8], 0
004c6b0a jne 0x4c6b16
004c6b0c mov ecx, dword ptr [eax]
004c6b0e and ecx, 0xfffffffe
004c6b11 mov dword ptr [ebp], ecx
004c6b14 jmp 0x4c6b2c
004c6b16 mov ecx, dword ptr [ebx + 4]
004c6b19 mov edx, ebx
004c6b1b test ecx, ecx
004c6b1d je 0x4c6b29
004c6b1f nop
004c6b20 mov edx, ecx
004c6b22 mov ecx, dword ptr [edx + 4]
004c6b25 test ecx, ecx
004c6b27 jne 0x4c6b20
004c6b29 mov dword ptr [ebp], edx
004c6b2c mov edx, dword ptr [esp + 0x20]
004c6b30 cmp dword ptr [edx], eax
004c6b32 jne 0x4c6b5b
004c6b34 cmp dword ptr [eax + 4], 0
004c6b38 jne 0x4c6b43
004c6b3a mov eax, dword ptr [eax]
004c6b3c and eax, 0xfffffffe
004c6b3f mov dword ptr [edx], eax
004c6b41 jmp 0x4c6b5b
004c6b43 mov eax, dword ptr [ebx + 8]
004c6b46 mov ecx, ebx
004c6b48 test eax, eax
004c6b4a je 0x4c6b59
004c6b4c lea esp, [esp]
004c6b50 mov ecx, eax
004c6b52 mov eax, dword ptr [ecx + 8]
004c6b55 test eax, eax
004c6b57 jne 0x4c6b50
004c6b59 mov dword ptr [edx], ecx
004c6b5b test byte ptr [edi], 1
004c6b5e je 0x4c6cd3
004c6b64 mov ecx, dword ptr [esp + 0x18]
004c6b68 mov edx, dword ptr [ecx]
004c6b6a and edx, 0xfffffffe
004c6b6d cmp ebx, edx
004c6b6f je 0x4c6cc5
004c6b75 test ebx, ebx
004c6b77 je 0x4c6b82
004c6b79 test byte ptr [ebx], 1
004c6b7c je 0x4c6cc5
004c6b82 mov eax, dword ptr [esi + 4]
004c6b85 cmp ebx, eax
004c6b87 jne 0x4c6c21
004c6b8d mov eax, dword ptr [esi + 8]
004c6b90 test byte ptr [eax], 1
004c6b93 jne 0x4c6bac
004c6b95 or dword ptr [eax], 1
004c6b98 and dword ptr [esi], 0xfffffffe
004c6b9b mov eax, dword ptr [esp + 0x18]
004c6b9f push eax
004c6ba0 push esi
004c6ba1 call 0x4c6770 ; func_004c6770
004c6ba6 mov eax, dword ptr [esi + 8]
004c6ba9 add esp, 8
004c6bac mov ecx, dword ptr [eax + 4]
004c6baf test ecx, ecx
004c6bb1 je 0x4c6bb8
004c6bb3 test byte ptr [ecx], 1
004c6bb6 je 0x4c6bcc
004c6bb8 mov ecx, dword ptr [eax + 8]
004c6bbb test ecx, ecx
004c6bbd je 0x4c6c55
004c6bc3 test byte ptr [ecx], 1
004c6bc6 jne 0x4c6c55
004c6bcc mov ecx, dword ptr [eax + 8]
004c6bcf test ecx, ecx
004c6bd1 je 0x4c6bd8
004c6bd3 test byte ptr [ecx], 1
004c6bd6 je 0x4c6bf6
004c6bd8 mov ecx, dword ptr [eax + 4]
004c6bdb test ecx, ecx
004c6bdd je 0x4c6be2
004c6bdf or dword ptr [ecx], 1
004c6be2 and dword ptr [eax], 0xfffffffe
004c6be5 mov ecx, dword ptr [esp + 0x18]
004c6be9 push ecx
004c6bea push eax
004c6beb call 0x4c67f0 ; func_004c67f0
004c6bf0 mov eax, dword ptr [esi + 8]
004c6bf3 add esp, 8
004c6bf6 mov edx, dword ptr [eax]
004c6bf8 mov ecx, dword ptr [esi]
004c6bfa and ecx, 1
004c6bfd and edx, 0xfffffffe
004c6c00 or edx, ecx
004c6c02 mov dword ptr [eax], edx
004c6c04 or dword ptr [esi], 1
004c6c07 mov eax, dword ptr [eax + 8]
004c6c0a test eax, eax
004c6c0c je 0x4c6c11
004c6c0e or dword ptr [eax], 1
004c6c11 mov eax, dword ptr [esp + 0x18]
004c6c15 push eax
004c6c16 push esi
004c6c17 call 0x4c6770 ; func_004c6770
004c6c1c jmp 0x4c6cc2
004c6c21 test byte ptr [eax], 1
004c6c24 jne 0x4c6c3d
004c6c26 or dword ptr [eax], 1
004c6c29 and dword ptr [esi], 0xfffffffe
004c6c2c mov ecx, dword ptr [esp + 0x18]
004c6c30 push ecx
004c6c31 push esi
004c6c32 call 0x4c67f0 ; func_004c67f0
004c6c37 mov eax, dword ptr [esi + 4]
004c6c3a add esp, 8
004c6c3d mov ecx, dword ptr [eax + 8]
004c6c40 test ecx, ecx
004c6c42 je 0x4c6c49
004c6c44 test byte ptr [ecx], 1
004c6c47 je 0x4c6c72
004c6c49 mov ecx, dword ptr [eax + 4]
004c6c4c test ecx, ecx
004c6c4e je 0x4c6c55
004c6c50 test byte ptr [ecx], 1
004c6c53 je 0x4c6c72
004c6c55 and dword ptr [eax], 0xfffffffe
004c6c58 mov edx, dword ptr [esp + 0x18]
004c6c5c mov eax, dword ptr [edx]
004c6c5e mov ebx, esi
004c6c60 mov esi, dword ptr [esi]
004c6c62 and eax, 0xfffffffe
004c6c65 and esi, 0xfffffffe
004c6c68 cmp ebx, eax
004c6c6a jne 0x4c6b75
004c6c70 jmp 0x4c6cc5
004c6c72 mov ecx, dword ptr [eax + 4]
004c6c75 test ecx, ecx
004c6c77 je 0x4c6c7e
004c6c79 test byte ptr [ecx], 1
004c6c7c je 0x4c6c9c
004c6c7e mov ecx, dword ptr [eax + 8]
004c6c81 test ecx, ecx
004c6c83 je 0x4c6c88
004c6c85 or dword ptr [ecx], 1
004c6c88 and dword ptr [eax], 0xfffffffe
004c6c8b mov ecx, dword ptr [esp + 0x18]
004c6c8f push ecx
004c6c90 push eax
004c6c91 call 0x4c6770 ; func_004c6770
004c6c96 mov eax, dword ptr [esi + 4]
004c6c99 add esp, 8
004c6c9c mov edx, dword ptr [eax]
004c6c9e mov ecx, dword ptr [esi]
004c6ca0 and ecx, 1
004c6ca3 and edx, 0xfffffffe
004c6ca6 or edx, ecx
004c6ca8 mov dword ptr [eax], edx
004c6caa or dword ptr [esi], 1
004c6cad mov eax, dword ptr [eax + 4]
004c6cb0 test eax, eax
004c6cb2 je 0x4c6cb7
004c6cb4 or dword ptr [eax], 1
004c6cb7 mov eax, dword ptr [esp + 0x18]
004c6cbb push eax
004c6cbc push esi
004c6cbd call 0x4c67f0 ; func_004c67f0
004c6cc2 add esp, 8
004c6cc5 mov eax, edi
004c6cc7 test ebx, ebx
004c6cc9 je 0x4c6cd5
004c6ccb or dword ptr [ebx], 1
004c6cce pop edi
004c6ccf pop esi
004c6cd0 pop ebp
004c6cd1 pop ebx
004c6cd2 ret
004c6cd3 mov eax, edi
004c6cd5 pop edi
004c6cd6 pop esi
004c6cd7 pop ebp
004c6cd8 pop ebx
004c6cd9 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004c6770: __thiscall member helper (ecx = object) taking 6 stack arg(s): extern "C" int __fastcall fn_004c6770(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
fn_004c67f0: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004c67f0(void* self, int unusedEdx, int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from openrbx-raknet roc_profiled_ordered_index_8a30f7d3ed242e0d.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /EHsc /MD
// roc-lib: openrbx-raknet roc_profiled_ordered_index_8a30f7d3ed242e0d.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 66.4% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 004c69e0 762 bytes unit=ProfiledRakPeer
candidate _fn_004c69e0 713 bytes: first divergence at insn 6 (004c69eb)
--- target
+++ candidate
@@ -5,150 +5,150 @@
 push esi
 push edi
-mov edi, eax
+mov ebp, eax
 test edx, edx
-jne 0x4c6a29
-mov ebx, dword ptr [eax + 8]
-mov ecx, dword ptr [edi]
+jne 0x4c6a2a
+mov edi, dword ptr [eax + 8]
+mov ecx, dword ptr [ebp]
 mov esi, ecx
 and esi, 0xfffffffe
-test ebx, ebx
-je 0x4c6a0a
-mov edx, dword ptr [ebx]
-xor edx, ecx
-and edx, 1
-xor edx, ecx
-mov dword ptr [ebx], edx
-mov ecx, dword ptr [esp + 0x18]
+test edi, edi
+je 0x4c6a0b
+mov edx, dword ptr [edi]
+xor edx, ecx
+and edx, 1
+xor edx, ecx
+mov dword ptr [edi], edx
+mov edx, dword ptr [esp + 0x18]
+mov ecx, dword ptr [edx]
+mov ebx, ecx
+and ebx, 0xfffffffe
+cmp ebx, eax
+jne 0x4c6aec
+and ecx, 1
+or ecx, edi
+mov dword ptr [edx], ecx
+jmp 0x4c6afe
+mov ecx, dword ptr [eax + 8]
+test ecx, ecx
+jne 0x4c6a35
+mov edi, edx
+jmp 0x4c69f4
+mov ebp, ecx
+mov ecx, dword ptr [ebp + 4]
+test ecx, ecx
+je 0x4c6a49
+mov edi, edi
+mov ebp, ecx
+mov ecx, dword ptr [ebp + 4]
+test ecx, ecx
+jne 0x4c6a40
+mov edi, dword ptr [ebp + 8]
+cmp ebp, eax
+je 0x4c69f4
+mov ecx, dword ptr [edx]
+and ecx, 1
+or ecx, ebp
+mov dword ptr [edx], ecx
+mov edx, dword ptr [eax + 4]
+mov dword ptr [ebp + 4], edx
+cmp ebp, dword ptr [eax + 8]
+je 0x4c6a98
+mov ecx, dword ptr [ebp]
+mov esi, ecx
+and esi, 0xfffffffe
+test edi, edi
+je 0x4c6a7b
+mov edx, dword ptr [edi]
+xor edx, ecx
+and edx, 1
+xor edx, ecx
+mov dword ptr [edi], edx
+mov ecx, dword ptr [ebp]
+and ecx, 0xfffffffe
+mov dword ptr [ecx + 4], edi
+mov edx, dword ptr [eax + 8]
+mov dword ptr [ebp + 8], edx
+mov ecx, dword ptr [eax + 8]
 mov edx, dword ptr [ecx]
+and edx, 1
+or edx, ebp
+mov dword ptr [ecx], edx
+jmp 0x4c6a9a
+mov esi, ebp
+mov ebx, dword ptr [esp + 0x18]
+mov ecx, dword ptr [ebx]
+mov edx, ecx
 and edx, 0xfffffffe
 cmp edx, eax
-jne 0x4c6aeb
-mov edx, dword ptr [ecx]
-and edx, 1
-or edx, ebx
-mov dword ptr [ecx], edx
-jmp 0x4c6afd
-mov ecx, dword ptr [eax + 8]
-test ecx, ecx
-jne 0x4c6a34
-mov ebx, edx
-jmp 0x4c69f4
-mov edi, ecx
+jne 0x4c6ab2
+and ecx, 1
+or ecx, ebp
+mov dword ptr [ebx], ecx
+jmp 0x4c6ac4
+mov ecx, dword ptr [eax]
+and ecx, 0xfffffffe
+cmp dword ptr [ecx + 4], eax
+jne 0x4c6ac1
+mov dword ptr [ecx + 4], ebp
+jmp 0x4c6ac4
+mov dword ptr [ecx + 8], ebp
+mov edx, dword ptr [eax]
+mov ecx, dword ptr [ebp]
+xor ecx, edx
+and ecx, 1
+xor ecx, edx
+mov dword ptr [ebp], ecx
+mov edx, dword ptr [eax]
+xor edx, ecx
+and edx, 1
+xor edx, ecx
+mov dword ptr [ebp], edx
+mov edx, dword ptr [eax]
+xor edx, ecx
+and edx, 1
+xor dword ptr [eax], edx
+mov ebp, eax
+jmp 0x4c6b5f
+mov ecx, dword ptr [eax]
+and ecx, 0xfffffffe
+cmp dword ptr [ecx + 4], eax
+jne 0x4c6afb
+mov dword ptr [ecx + 4], edi
+jmp 0x4c6afe
+mov dword ptr [ecx + 8], edi
+mov ebx, dword ptr [esp + 0x1c]
+cmp dword ptr [ebx], eax
+jne 0x4c6b2b
+cmp dword ptr [eax + 8], 0
+jne 0x4c6b15
+mov ecx, dword ptr [eax]
+and ecx, 0xfffffffe
+mov dword ptr [ebx], ecx
+jmp 0x4c6b2b
 mov ecx, dword ptr [edi + 4]
-test ecx, ecx
-je 0x4c6a49
-lea ecx, [ecx]
-mov edi, ecx
-mov ecx, dword ptr [edi + 4]
-test ecx, ecx
-jne 0x4c6a40
-mov ebx, dword ptr [edi + 8]
-cmp edi, eax
-je 0x4c69f4
-mov ecx, dword ptr [edx]
-and ecx, 1
-or ecx, edi
-mov dword ptr [edx], ecx
-mov edx, dword ptr [eax + 4]
-mov dword ptr [edi + 4], edx
-cmp edi, dword ptr [eax + 8]
-je 0x4c6a96
-mov ecx, dword ptr [edi]
-mov esi, ecx
-and esi, 0xfffffffe
-test ebx, ebx
-je 0x4c6a7a
-mov edx, dword ptr [ebx]
-xor edx, ecx
-and edx, 1
-xor edx, ecx
-mov dword ptr [ebx], edx
-mov ecx, dword ptr [edi]
-and ecx, 0xfffffffe
-mov dword ptr [ecx + 4], ebx
-mov edx, dword ptr [eax + 8]
-mov dword ptr [edi + 8], edx
-mov ecx, dword ptr [eax + 8]
-mov edx, dword ptr [ecx]
-and edx, 1
-or edx, edi
-mov dword ptr [ecx], edx
-jmp 0x4c6a98
-mov esi, edi
-mov ecx, dword ptr [esp + 0x18]
-mov edx, dword ptr [ecx]
-and edx, 0xfffffffe
-cmp edx, eax
-jne 0x4c6ab0
-mov edx, dword ptr [ecx]
-and edx, 1
-or edx, edi
-mov dword ptr [ecx], edx
-jmp 0x4c6ac2
-mov ecx, dword ptr [eax]
-and ecx, 0xfffffffe
-cmp dword ptr [ecx + 4], eax
-jne 0x4c6abf
-mov dword ptr [ecx + 4], edi
-jmp 0x4c6ac2
-mov dword ptr [ecx + 8], edi
-mov ecx, dword ptr [edi]
-xor ecx, dword ptr [eax]
-and ecx, 1
-xor ecx, dword ptr [eax]
-mov dword ptr [edi], ecx
-mov ebp, dword ptr [edi]
-mov edx, dword ptr [eax]
-and edx, 1
-and ebp, 0xfffffffe
-or ebp, edx
-mov dword ptr [edi], ebp
-mov edx, dword ptr [eax]
-and ecx, 1
-and edx, 0xfffffffe
-or edx, ecx
-mov dword ptr [eax], edx
-mov edi, eax
-jmp 0x4c6b5b
-mov ecx, dword ptr [eax]
-and ecx, 0xfffffffe
-cmp dword ptr [ecx + 4], eax
-jne 0x4c6afa
-mov dword ptr [ecx + 4], ebx
-jmp 0x4c6afd
-mov dword ptr [ecx + 8], ebx
-mov ebp, dword ptr [esp + 0x1c]
-cmp dword ptr [ebp], eax
-jne 0x4c6b2c
-cmp dword ptr [eax + 8], 0
-jne 0x4c6b16
-mov ecx, dword ptr [eax]
-and ecx, 0xfffffffe
-mov dword ptr [ebp], ecx
-jmp 0x4c6b2c
-mov ecx, dword ptr [ebx + 4]
-
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: red-black tree "rebalance for erase" (SGI style) over nodes whose
// first word packs parent pointer | colour bit (bit0 set = black).
struct RbNode {
    unsigned pc;
    RbNode* left;
    RbNode* right;
};

// Declared cdecl: the disassembly shows the caller cleaning two pushed args.
extern "C" int fn_004c6770(RbNode* node, RbNode* header);   // rotate left
extern "C" int fn_004c67f0(RbNode* node, RbNode* header);   // rotate right

static inline RbNode* P(RbNode* n) { return (RbNode*)(n->pc & 0xfffffffeu); }
static inline void SetP(RbNode* n, RbNode* p) { n->pc = (n->pc & 1u) | (unsigned)p; }
static inline bool Black(RbNode* n) { return (n->pc & 1u) != 0; }

extern "C" RbNode* fn_004c69e0(RbNode* z, RbNode* header, RbNode** leftmost, RbNode** rightmost)
{
    RbNode* y = z;
    RbNode* x;
    RbNode* xp;

    if (y->left == 0) {
        x = y->right;
    } else if (y->right == 0) {
        x = y->left;
    } else {
        y = y->right;
        while (y->left != 0)
            y = y->left;
        x = y->right;
    }

    // INFERRED: branch order follows the SGI original (y != z first).
    if (y != z) {
        SetP(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xp = P(y);
            if (x)
                x->pc = ((x->pc ^ y->pc) & 1u) ^ y->pc;
            P(y)->left = x;
            y->right = z->right;
            SetP(z->right, y);
        } else {
            xp = y;
        }
        if (P(header) == z) {
            header->pc = (header->pc & 1u) | (unsigned)y;
        } else {
            RbNode* p = P(z);
            if (p->left == z)
                p->left = y;
            else
                p->right = y;
        }
        y->pc = ((y->pc ^ z->pc) & 1u) ^ z->pc;
        // swap colours of y and z
        unsigned yc = y->pc;
        y->pc = (y->pc & 0xfffffffeu) | (z->pc & 1u);
        z->pc = (z->pc & 0xfffffffeu) | (yc & 1u);
        y = z;
    } else {
        xp = P(y);
        if (x)
            x->pc = ((x->pc ^ y->pc) & 1u) ^ y->pc;
        if (P(header) == z) {
            header->pc = (header->pc & 1u) | (unsigned)x;
        } else {
            RbNode* p = P(z);
            if (p->left == z)
                p->left = x;
            else
                p->right = x;
        }
        if (*leftmost == z) {
            if (z->right == 0) {
                *leftmost = P(z);
            } else {
                RbNode* m = x;
                while (m->left != 0)
                    m = m->left;
                *leftmost = m;
            }
        }
        if (*rightmost == z) {
            if (z->left == 0) {
                *rightmost = P(z);
            } else {
                RbNode* m = x;
                while (m->right != 0)
                    m = m->right;
                *rightmost = m;
            }
        }
    }

    if (Black(y)) {
        while (x != P(header)) {
            if (x != 0 && !Black(x))
                break;
            if (x == xp->left) {
                RbNode* w = xp->right;
                if (!Black(w)) {
                    w->pc |= 1u;
                    xp->pc &= 0xfffffffeu;
                    fn_004c6770(xp, header);
                    w = xp->right;
                }
                if ((w->left == 0 || Black(w->left)) &&
                    (w->right == 0 || Black(w->right))) {
                    w->pc &= 0xfffffffeu;
                    x = xp;
                    xp = P(xp);
                } else {
                    if (w->right == 0 || Black(w->right)) {
                        if (w->left)
                            w->left->pc |= 1u;
                        w->pc &= 0xfffffffeu;
                        fn_004c67f0(w, header);
                        w = xp->right;
                    }
                    w->pc = (w->pc & 0xfffffffeu) | (xp->pc & 1u);
                    xp->pc |= 1u;
                    if (w->right)
                        w->right->pc |= 1u;
                    fn_004c6770(xp, header);
                    break;
                }
            } else {
                RbNode* w = xp->left;
                if (!Black(w)) {
                    w->pc |= 1u;
                    xp->pc &= 0xfffffffeu;
                    fn_004c67f0(xp, header);
                    w = xp->left;
                }
                if ((w->right == 0 || Black(w->right)) &&
                    (w->left == 0 || Black(w->left))) {
                    w->pc &= 0xfffffffeu;
                    x = xp;
                    xp = P(xp);
                } else {
                    if (w->left == 0 || Black(w->left)) {
                        if (w->right)
                            w->right->pc |= 1u;
                        w->pc &= 0xfffffffeu;
                        fn_004c6770(w, header);
                        w = xp->left;
                    }
                    w->pc = (w->pc & 0xfffffffeu) | (xp->pc & 1u);
                    xp->pc |= 1u;
                    if (w->left)
                        w->left->pc |= 1u;
                    fn_004c67f0(xp, header);
                    break;
                }
            }
        }
        if (x)
            x->pc |= 1u;
    }
    return y;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.