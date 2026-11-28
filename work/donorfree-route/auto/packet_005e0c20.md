You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005e0c20 at 0x005e0c20   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005e0c20 push -1
005e0c22 push 0x7d63cd
005e0c27 mov eax, dword ptr fs:[0]
005e0c2d push eax
005e0c2e mov dword ptr fs:[0], esp
005e0c35 sub esp, 0x1c0
005e0c3b push ebx
005e0c3c push ebp
005e0c3d xor ebx, ebx
005e0c3f push esi
005e0c40 mov esi, dword ptr [esp + 0x1e0]
005e0c47 push edi
005e0c48 mov dword ptr [esp + 0x24], ebx
005e0c4c mov dword ptr [esp + 0x20], ebx
005e0c50 mov dword ptr [esp + 0x2c], ebx
005e0c54 cmp dword ptr [esi + 0x14], ebx
005e0c57 ja 0x5e0c5f
005e0c59 call dword ptr [0x80253c] ; MSVCP90!?_Xran@_String_base@std@@SAXXZ
005e0c5f cmp dword ptr [esi + 0x18], 0x10
005e0c63 jb 0x5e0c6a
005e0c65 mov eax, dword ptr [esi + 4]
005e0c68 jmp 0x5e0c6d
005e0c6a lea eax, [esi + 4]
005e0c6d cmp byte ptr [eax], 0x2d
005e0c70 lea ecx, [esp + 0xa8]
005e0c77 sete byte ptr [esp + 0x13]
005e0c7c xor edi, edi
005e0c7e xor ebp, ebp
005e0c80 mov dword ptr [esp + 0x14], ebx
005e0c84 mov byte ptr [esp + 0x18], 0x2d
005e0c89 mov byte ptr [esp + 0x19], 0x3a
005e0c8e mov byte ptr [esp + 0x1a], 0x2c
005e0c93 mov byte ptr [esp + 0x1b], 0x2e
005e0c98 mov byte ptr [esp + 0x1c], bl
005e0c9c call dword ptr [0x802460] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0ca2 lea eax, [esp + 0x18]
005e0ca6 push eax
005e0ca7 lea ecx, [esp + 0xc8]
005e0cae mov dword ptr [esp + 0x1dc], ebx
005e0cb5 call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
005e0cbb mov byte ptr [esp + 0xe0], 0
005e0cc3 mov byte ptr [esp + 0xe1], 0
005e0ccb mov dword ptr [esp + 0xe4], ebx
005e0cd2 mov byte ptr [esp + 0xe8], 0
005e0cda lea ecx, [esp + 0xec]
005e0ce1 push ecx
005e0ce2 mov ecx, esi
005e0ce4 mov dword ptr [esp + 0x1dc], 2
005e0cef call dword ptr [0x802494] ; MSVCP90!?begin@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBE?AV?$_String_const_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ
005e0cf5 lea edx, [esp + 0xf4]
005e0cfc push edx
005e0cfd mov ecx, esi
005e0cff call dword ptr [0x802490] ; MSVCP90!?end@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBE?AV?$_String_const_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ
005e0d05 lea eax, [esp + 0xa8]
005e0d0c push eax
005e0d0d lea ecx, [esp + 0x100]
005e0d14 call 0x5df6d0 ; ??0?$char_separator@DU?$char_traits@D@std@@@boost@@QAE@ABV01@@Z
005e0d19 lea ecx, [esp + 0x34]
005e0d1d push ecx
005e0d1e lea ecx, [esp + 0xf0]
005e0d25 mov byte ptr [esp + 0x1dc], 3
005e0d2d call 0x5e0a10 ; ?begin@?$tokenizer@V?$char_separator@DU?$char_traits@D@std@@@boost@@V?$_String_const_itera
005e0d32 mov byte ptr [esp + 0x1d8], 4
005e0d3a lea ebx, [ebx]
005e0d40 lea edx, [esp + 0x15c]
005e0d47 push edx
005e0d48 lea ecx, [esp + 0xf0]
005e0d4f call 0x5e0ae0 ; ?end@?$tokenizer@V?$char_separator@DU?$char_traits@D@std@@@boost@@V?$_String_const_iterato
005e0d54 mov dl, byte ptr [esp + 0x88]
005e0d5b mov esi, eax
005e0d5d mov cl, byte ptr [esi + 0x54]
005e0d60 test cl, cl
005e0d62 je 0x5e0dbb
005e0d64 test dl, dl
005e0d66 je 0x5e0dbb
005e0d68 mov eax, dword ptr [esi + 0x44]
005e0d6b cmp eax, -4
005e0d6e je 0x5e0d80
005e0d70 cmp eax, ebx
005e0d72 je 0x5e0d7a
005e0d74 cmp eax, dword ptr [esp + 0x78]
005e0d78 je 0x5e0d80
005e0d7a call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
005e0d80 mov eax, dword ptr [esi + 0x48]
005e0d83 cmp eax, dword ptr [esp + 0x7c]
005e0d87 jne 0x5e0db7
005e0d89 mov eax, dword ptr [esi + 0x4c]
005e0d8c cmp eax, -4
005e0d8f je 0x5e0da4
005e0d91 cmp eax, ebx
005e0d93 je 0x5e0d9e
005e0d95 cmp eax, dword ptr [esp + 0x80]
005e0d9c je 0x5e0da4
005e0d9e call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
005e0da4 mov ecx, dword ptr [esi + 0x50]
005e0da7 cmp ecx, dword ptr [esp + 0x84]
005e0dae jne 0x5e0db7
005e0db0 mov eax, 1
005e0db5 jmp 0x5e0dc2
005e0db7 xor eax, eax
005e0db9 jmp 0x5e0dc2
005e0dbb xor eax, eax
005e0dbd cmp cl, dl
005e0dbf sete al
005e0dc2 test al, al
005e0dc4 sete bl
005e0dc7 lea ecx, [esp + 0x1b4]
005e0dce mov byte ptr [esp + 0x1d8], 5
005e0dd6 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0ddc lea ecx, [esp + 0x178]
005e0de3 mov byte ptr [esp + 0x1d8], 6
005e0deb call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0df1 lea ecx, [esp + 0x15c]
005e0df8 mov byte ptr [esp + 0x1d8], 4
005e0e00 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0e06 test bl, bl
005e0e08 je 0x5e0f44
005e0e0e mov ebx, dword ptr [esp + 0x14]
005e0e12 cmp ebx, 3
005e0e15 ja 0x5e0f08
005e0e1b jmp dword ptr [ebx*4 + 0x5e10ec]
005e0e22 lea edx, [esp + 0x8c]
005e0e29 push edx
005e0e2a call 0x5be120 ; func_005be120
005e0e2f add esp, 4
005e0e32 mov dword ptr [esp + 0x2c], eax
005e0e36 jmp 0x5e0f08
005e0e3b lea eax, [esp + 0x8c]
005e0e42 push eax
005e0e43 call 0x5e01b0 ; func_005e01b0
005e0e48 movzx ecx, ax
005e0e4b add esp, 4
005e0e4e mov dword ptr [esp + 0x24], ecx
005e0e52 jmp 0x5e0f08
005e0e57 lea edx, [esp + 0x8c]
005e0e5e push edx
005e0e5f call 0x5e01b0 ; func_005e01b0
005e0e64 movzx eax, ax
005e0e67 add esp, 4
005e0e6a mov dword ptr [esp + 0x20], eax
005e0e6e jmp 0x5e0f08
005e0e73 mov esi, dword ptr [esp + 0xa0]
005e0e7a cmp esi, 6
005e0e7d jl 0x5e0ec4
005e0e7f push 6
005e0e81 push 0
005e0e83 lea ecx, [esp + 0x148]
005e0e8a push ecx
005e0e8b lea ecx, [esp + 0x98]
005e0e92 call dword ptr [0x8023e0] ; MSVCP90!?substr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBE?AV12@II@Z
005e0e98 push eax
005e0e99 mov byte ptr [esp + 0x1dc], 7
005e0ea1 call 0x5e0020 ; func_005e0020
005e0ea6 add esp, 4
005e0ea9 lea ecx, [esp + 0x140]
005e0eb0 mov edi, eax
005e0eb2 mov ebp, edx
005e0eb4 mov byte ptr [esp + 0x1d8], 4
005e0ebc call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0ec2 jmp 0x5e0ed8
005e0ec4 lea edx, [esp + 0x8c]
005e0ecb push edx
005e0ecc call 0x5e0020 ; func_005e0020
005e0ed1 add esp, 4
005e0ed4 mov edi, eax
005e0ed6 mov ebp, edx
005e0ed8 cmp esi, 6
005e0edb jge 0x5e0f08
005e0edd mov ecx, 6
005e0ee2 sub ecx, esi
005e0ee4 mov eax, 1
005e0ee9 test ecx, ecx
005e0eeb jle 0x5e0efa
005e0eed lea ecx, [ecx]
005e0ef0 lea eax, [eax + eax*4]
005e0ef3 add eax, eax
005e0ef5 sub ecx, 1
005e0ef8 jne 0x5e0ef0
005e0efa push ebp
005e0efb cdq
005e0efc push edi
005e0efd push edx
005e0efe push eax
005e0eff call 0x6a16d0 ; __allmul
005e0f04 mov edi, eax
005e0f06 mov ebp, edx
005e0f08 mov ecx, dword ptr [esp + 0x84]
005e0f0f mov edx, dword ptr [esp + 0x80]
005e0f16 lea eax, [esp + 0x8c]
005e0f1d push eax
005e0f1e push ecx
005e0f1f push edx
005e0f20 lea eax, [esp + 0x84]
005e0f27 inc ebx
005e0f28 push eax
005e0f29 lea ecx, [esp + 0x44]
005e0f2d mov dword ptr [esp + 0x24], ebx
005e0f31 call 0x5dfa20 ; ??$?RV?$_String_const_iterator@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$basic_stri
005e0f36 mov byte ptr [esp + 0x88], al
005e0f3d xor ebx, ebx
005e0f3f jmp 0x5e0d40
005e0f44 lea ecx, [esp + 0x8c]
005e0f4b mov byte ptr [esp + 0x1d8], 8
005e0f53 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0f59 lea ecx, [esp + 0x50]
005e0f5d mov byte ptr [esp + 0x1d8], 9
005e0f65 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0f6b lea ecx, [esp + 0x34]
005e0f6f mov byte ptr [esp + 0x1d8], 3
005e0f77 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e0f7d movzx ecx, word ptr [esp + 0x20]
005e0f82 movzx edx, word ptr [esp + 0x24]
005e0f87 mov eax, dword ptr [esp + 0x2c]
005e0f8b push ebp
005e0f8c push edi
005e0f8d push ecx
005e0f8e push edx
005e0f8f push eax
005e0f90 call 0x55c930 ; ?to_tick_count@?$time_resolution_traits@Utime_resolution_traits_adapted64_impl@date_time@b
005e0f95 add esp, 0x14
005e0f98 cmp byte ptr [esp + 0x13], 0
005e0f9d je 0x5e105d
005e0fa3 or edi, 0xffffffff
005e0fa6 mov dword ptr [esp + 0x2c], eax
005e0faa mov dword ptr [esp + 0x30], edx
005e0fae mov dword ptr [esp + 0x14], edi
005e0fb2 test eax, eax
005e0fb4 jne 0x5e0fbe
005e0fb6 cmp edx, 0x80000000
005e0fbc je 0x5e0fd7
005e0fbe cmp eax, edi
005e0fc0 jne 0x5e0fca
005e0fc2 cmp edx, 0x7fffffff
005e0fc8 je 0x5e0fd7
005e0fca cmp eax, -2
005e0fcd jne 0x5e0ff4
005e0fcf cmp edx, 0x7fffffff
005e0fd5 jne 0x5e0ff4
005e0fd7 lea ecx, [esp + 0x14]
005e0fdb push ecx
005e0fdc lea edx, [esp + 0x28]
005e0fe0 push edx
005e0fe1 lea ecx, [esp + 0x34]
005e0fe5 call 0x5e03c0 ; ?mult_div_specials@?$int_adapter@_J@date_time@boost@@ABE?AV123@ABH@Z
005e0fea mov edx, dword ptr [esp + 0x28]
005e0fee mov eax, dword ptr [esp + 0x24]
005e0ff2 jmp 0x5e0ffb
005e0ff4 neg eax
005e0ff6 adc edx, 0
005e0ff9 neg edx
005e0ffb mov esi, dword ptr [esp + 0x1e0]
005e1002 mov dword ptr [esi], eax
005e1004 lea eax, [esp + 0xfc]
005e100b mov dword ptr [esi + 4], edx
005e100e mov dword ptr [esp + 0x14], eax
005e1012 lea ecx, [esp + 0x118]
005e1019 mov byte ptr [esp + 0x1d8], 0xa
005e1021 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e1027 lea ecx, [esp + 0xfc]
005e102e mov byte ptr [esp + 0x1d8], 2
005e1036 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e103c lea ecx, [esp + 0xc4]
005e1043 mov dword ptr [esp + 0x1d8], 0xb
005e104e call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e1054 mov dword ptr [esp + 0x1d8], edi
005e105b jmp 0x5e10c1
005e105d mov esi, dword ptr [esp + 0x1e0]
005e1064 lea ecx, [esp + 0xfc]
005e106b mov dword ptr [esi], eax
005e106d mov dword ptr [esi + 4], edx
005e1070 mov dword ptr [esp + 0x14], ecx
005e1074 lea ecx, [esp + 0x118]
005e107b mov byte ptr [esp + 0x1d8], 0xc
005e1083 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e1089 lea ecx, [esp + 0xfc]
005e1090 mov byte ptr [esp + 0x1d8], 2
005e1098 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e109e lea ecx, [esp + 0xc4]
005e10a5 mov dword ptr [esp + 0x1d8], 0xd
005e10b0 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e10b6 mov dword ptr [esp + 0x1d8], 0xffffffff
005e10c1 lea ecx, [esp + 0xa8]
005e10c8 call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005e10ce mov ecx, dword ptr [esp + 0x1d0]
005e10d5 pop edi
005e10d6 mov eax, esi
005e10d8 pop esi
005e10d9 pop ebp
005e10da pop ebx
005e10db mov dword ptr fs:[0], ecx
005e10e2 add esp, 0x1cc
005e10e8 ret
005e10e9 lea ecx, [ecx]
005e10ec and cl, byte ptr [esi]
005e10ee pop esi
005e10ef add byte ptr [ebx], bh
005e10f1 push cs
005e10f2 pop esi
005e10f3 add byte ptr [edi + 0xe], dl
005e10f6 pop esi
005e10f7 add byte ptr [ebx + 0xe], dh
005e10fa pop esi
005e10fb add ah, cl
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_005be120: cdecl (caller pops), 1 arg(s): extern "C" int fn_005be120(int a1);
fn_005e01b0: cdecl (caller pops), 1 arg(s): extern "C" int fn_005e01b0(int a1);
fn_005e0020: cdecl (caller pops), 1 arg(s): extern "C" int fn_005e0020(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs roc_unit_90b7c5827cc97187.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs roc_unit_90b7c5827cc97187.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 54.4% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 005e0c20 1244 bytes unit=RBX::VLighting::?$FactoryProduct
candidate _fn_005e0c20 1148 bytes: first divergence at insn 5 (005e0c35)
--- target
+++ candidate
@@ -4,100 +4,97 @@
 push eax
 mov dword ptr fs:[0], esp
-sub esp, 0x1c0
+sub esp, 0x1bc
 push ebx
 push ebp
+push esi
 xor ebx, ebx
-push esi
-mov esi, dword ptr [esp + 0x1e0]
 push edi
+mov edi, dword ptr [esp + 0x1dc]
+mov dword ptr [esp + 0x28], ebx
 mov dword ptr [esp + 0x24], ebx
+mov dword ptr [esp + 0x14], ebx
+cmp dword ptr [edi + 0x14], ebx
+ja 0x5e0c5f
+call dword ptr [0]
+cmp dword ptr [edi + 0x18], 0x10
+jb 0x5e0c6a
+mov eax, dword ptr [edi + 4]
+jmp 0x5e0c6d
+lea eax, [edi + 4]
+cmp byte ptr [eax], 0x2d
+lea ecx, [esp + 0xa4]
+sete byte ptr [esp + 0x13]
+xor ebp, ebp
+mov dword ptr [esp + 0x1c], ebx
 mov dword ptr [esp + 0x20], ebx
-mov dword ptr [esp + 0x2c], ebx
-cmp dword ptr [esi + 0x14], ebx
-ja 0x5e0c5f
-call dword ptr [0]
-cmp dword ptr [esi + 0x18], 0x10
-jb 0x5e0c6a
-mov eax, dword ptr [esi + 4]
-jmp 0x5e0c6d
-lea eax, [esi + 4]
-cmp byte ptr [eax], 0x2d
-lea ecx, [esp + 0xa8]
-sete byte ptr [esp + 0x13]
-xor edi, edi
-xor ebp, ebp
-mov dword ptr [esp + 0x14], ebx
-mov byte ptr [esp + 0x18], 0x2d
-mov byte ptr [esp + 0x19], 0x3a
-mov byte ptr [esp + 0x1a], 0x2c
-mov byte ptr [esp + 0x1b], 0x2e
-mov byte ptr [esp + 0x1c], bl
-call dword ptr [0]
-lea eax, [esp + 0x18]
-push eax
-lea ecx, [esp + 0xc8]
-mov dword ptr [esp + 0x1dc], ebx
-call dword ptr [0]
-mov byte ptr [esp + 0xe0], 0
-mov byte ptr [esp + 0xe1], 0
-mov dword ptr [esp + 0xe4], ebx
-mov byte ptr [esp + 0xe8], 0
-lea ecx, [esp + 0xec]
-push ecx
-mov ecx, esi
-mov dword ptr [esp + 0x1dc], 2
-call dword ptr [0]
-lea edx, [esp + 0xf4]
-push edx
-mov ecx, esi
-call dword ptr [0]
-lea eax, [esp + 0xa8]
-push eax
-lea ecx, [esp + 0x100]
-call <out>
-lea ecx, [esp + 0x34]
-push ecx
-lea ecx, [esp + 0xf0]
-mov byte ptr [esp + 0x1dc], 3
-call <out>
-mov byte ptr [esp + 0x1d8], 4
-lea ebx, [ebx]
-lea edx, [esp + 0x15c]
-push edx
-lea ecx, [esp + 0xf0]
-call <out>
-mov dl, byte ptr [esp + 0x88]
+call dword ptr [0]
+push 0
+lea ecx, [esp + 0xc4]
+mov dword ptr [esp + 0x1d8], ebx
+call dword ptr [0]
+mov byte ptr [esp + 0xdc], 0
+mov byte ptr [esp + 0xdd], 0
+mov dword ptr [esp + 0xe0], ebx
+mov byte ptr [esp + 0xe4], 0
+lea eax, [esp + 0x104]
+push eax
+mov ecx, edi
+mov dword ptr [esp + 0x1d8], 2
+call dword ptr [0]
+lea ecx, [esp + 0x10c]
+push ecx
+mov ecx, edi
+call dword ptr [0]
+lea edx, [esp + 0xa4]
+push edx
+lea ecx, [esp + 0x118]
+call <out>
+lea eax, [esp + 0x30]
+push eax
+lea ecx, [esp + 0x108]
+mov byte ptr [esp + 0x1d8], 3
+call <out>
+mov byte ptr [esp + 0x1d4], 4
+jmp 0x5e0d30
+lea esp, [esp]
+lea ecx, [ecx]
+lea ecx, [esp + 0x158]
+push ecx
+lea ecx, [esp + 0x108]
+call <out>
 mov esi, eax
 mov cl, byte ptr [esi + 0x54]
+mov dl, byte ptr [esp + 0x84]
+mov byte ptr [esp + 0x1d4], 5
 test cl, cl
-je 0x5e0dbb
+je 0x5e0db0
 test dl, dl
-je 0x5e0dbb
+je 0x5e0db0
 mov eax, dword ptr [esi + 0x44]
 cmp eax, -4
-je 0x5e0d80
+je 0x5e0d78
 cmp eax, ebx
-je 0x5e0d7a
-cmp eax, dword ptr [esp + 0x78]
-je 0x5e0d80
-call dword ptr [0]
-mov eax, dword ptr [esi + 0x48]
-cmp eax, dword ptr [esp + 0x7c]
-jne 0x5e0db7
+je 0x5e0d72
+cmp eax, dword ptr [esp + 0x74]
+je 0x5e0d78
+call dword ptr [0]
+mov edx, dword ptr [esi + 0x48]
+cmp edx, dword ptr [esp + 0x78]
+jne 0x5e0dac
 mov eax, dword ptr [esi + 0x4c]
 cmp eax, -4
-je 0x5e0da4
+je 0x5e0d99
 cmp eax, ebx
-je 0x5e0d9e
+je 0x5e0d93
+cmp eax, dword ptr [esp + 0x7c]
+je 0x5e0d99
+call dword ptr [0]
+mov eax, dword ptr [esi + 0x50]
 cmp eax, dword ptr [esp + 0x80]
-je 0x5e0da4
-call dword ptr [0]
-mov ecx, dword ptr [esi + 0x50]
-cmp ecx, dword ptr [esp + 0x84]
-jne 0x5e0db7
+jne 0x5e0dac
 mov eax, 1
-jmp 0x5e0dc2
+jmp 0x5e0db7
 xor eax, eax
-jmp 0x5e0dc2
+jmp 0x5e0db7
 xor eax, eax
 cmp cl, dl
@@ -105,113 +102,120 @@
 test al, al
 sete bl
-lea ecx, [esp + 0x1b4]
-mov byte ptr [esp + 0x1d8], 5
-call dword ptr [0]
-lea ecx, [esp + 0x178]
-mov byte ptr [esp + 0x1d8], 6
-call dword ptr [0]
-lea ecx, [esp + 0x15c]
-mov byte ptr [esp + 0x1d8], 4
+lea ecx, [esp + 0x1b0]
+mov byte ptr [esp + 0x1d4], 6
+call dword ptr [0]
+lea ecx, [esp + 0x174]
+mov byte ptr [esp + 0x1d4], 7
+call dword ptr [0]
+lea ecx, [esp + 0x158]
+mov byte ptr [esp + 0x1d4], 4
 call dword ptr [0]
 test bl, bl
-je 0x5e0f44
-mov ebx, dword ptr [esp + 0x14]
-cmp ebx, 3
-ja 0x5e0f08
-jmp dword ptr [ebx*4]
-lea edx, [esp + 0x8c]
-push edx
-call <out>
-add esp, 4
-mov dword ptr [esp + 0x2c], eax
-jmp 0x5e0f08
-lea eax, [esp + 0x8c]
-push eax
-call <out>
-movzx ecx, ax
-add esp, 4
-mov dword ptr [esp + 0x24], ecx
-jmp 0x5e0f08
-lea edx, [esp + 0x8c]
+je 0x5e0f52
+mov eax, dword ptr [esp + 0x20]
+cmp eax, 3
+ja 0x5e0f1a
+jmp dword ptr [eax*4]
+lea ecx, [esp + 0x88]
+push ecx
+call <out>
+add esp, 4
+mov dword ptr [esp + 0x14], eax
+jmp 0x5e0f1a
+lea edx, [esp + 0x88]
 push edx
 call <out>
 movzx eax, ax
 add esp, 4
-mov dword ptr [esp + 0x20], eax
-jmp 0x5e0f08
-mov esi, dword p
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: this is boost::date_time::parse_delimited_time_duration<posix_time::time_duration>.
// INFERRED: the disassembly reads the string from the first stack slot and stores the 64-bit
// result through that same slot, so I model it as one std::string* that is overwritten.
#include <string>
#include <boost/tokenizer.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>

extern "C" int fn_005be120(int a1);
extern "C" int fn_005e01b0(int a1);
extern "C" long long fn_005e0020(int a1);

extern "C" long long* fn_005e0c20(std::string* sp)
{
    const std::string& s = *sp;
    unsigned short min = 0, sec = 0;
    int hour = 0;
    bool is_neg = (s.at(0) == '-');
    long long fs = 0;
    int pos = 0;

    boost::char_separator<char> sep("-:,.");
    typedef boost::tokenizer<boost::char_separator<char> > Tok;
    Tok tok(s, sep);
    for (Tok::iterator beg = tok.begin(); beg != tok.end(); ++beg) {
        switch (pos) {
        case 0:
            hour = fn_005be120((int)&*beg);
            break;
        case 1:
            min = (unsigned short)fn_005e01b0((int)&*beg);
            break;
        case 2:
            sec = (unsigned short)fn_005e01b0((int)&*beg);
            break;
        case 3: {
            int digits = static_cast<int>(beg->length());
            if (digits >= 6) {
                std::string sub = beg->substr(0, 6);
                fs = fn_005e0020((int)&sub);
            } else {
                fs = fn_005e0020((int)&*beg);
            }
            if (digits < 6) {
                int n = 6 - digits;
                long long m = 1;
                for (int i = n; i > 0; --i)
                    m *= 10;
                fs *= m;
            }
            break;
        }
        }
        pos++;
    }
    boost::posix_time::time_duration td(hour, min, sec, fs);
    if (is_neg)
        td = -td;
    *(long long*)sp = td.ticks();
    return (long long*)sp;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.