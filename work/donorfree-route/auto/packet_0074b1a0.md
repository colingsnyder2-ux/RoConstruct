You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0074b1a0 at 0x0074b1a0   (demangled: ?)
Target ABI from its own code: __thiscall, 9 stack argument dword(s) (ret 36). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>, <arg4>, <arg5>, <arg6>, <arg7>, <arg8>, <arg9>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0074b1a0 push -1
0074b1a2 push 0x7e8381
0074b1a7 mov eax, dword ptr fs:[0]
0074b1ad push eax
0074b1ae sub esp, 0x58
0074b1b1 push ebx
0074b1b2 push ebp
0074b1b3 push esi
0074b1b4 push edi
0074b1b5 mov eax, dword ptr [0x965cc0]
0074b1ba xor eax, esp
0074b1bc push eax
0074b1bd lea eax, [esp + 0x6c]
0074b1c1 mov dword ptr fs:[0], eax
0074b1c7 mov dword ptr [esp + 0x50], ecx
0074b1cb mov ecx, dword ptr [esp + 0x7c]
0074b1cf mov ebx, dword ptr [ecx + 0x24]
0074b1d2 mov ebp, dword ptr [ecx + 0x10]
0074b1d5 mov eax, dword ptr [esp + 0x88]
0074b1dc mov ecx, dword ptr [ecx + 0x28]
0074b1df mov esi, dword ptr [esp + 0x84]
0074b1e6 mov edx, dword ptr [esp + 0x90]
0074b1ed mov dword ptr [esp + 0x60], eax
0074b1f1 mov eax, dword ptr [esp + 0x8c]
0074b1f8 and ecx, 3
0074b1fb mov dword ptr [esp + 0x1c], ebx
0074b1ff mov dword ptr [esp + 0x48], ebp
0074b203 mov dword ptr [esp + 0x5c], esi
0074b207 mov dword ptr [esp + 0x64], eax
0074b20b mov dword ptr [esp + 0x68], edx
0074b20f test cl, 2
0074b212 je 0x74b21d
0074b214 sub eax, dword ptr [esp + 0x9c]
0074b21b jmp 0x74b232
0074b21d test cl, 1
0074b220 je 0x74b23a
0074b222 sub eax, esi
0074b224 sub eax, dword ptr [esp + 0x9c]
0074b22b cdq
0074b22c sub eax, edx
0074b22e sar eax, 1
0074b230 add eax, esi
0074b232 cmp eax, esi
0074b234 mov dword ptr [esp + 0x5c], eax
0074b238 jg 0x74b240
0074b23a mov eax, esi
0074b23c mov dword ptr [esp + 0x5c], eax
0074b240 mov edi, dword ptr [esp + 0x94]
0074b247 mov dword ptr [esp + 0x2c], eax
0074b24b mov eax, dword ptr [ebp]
0074b24e mov edx, dword ptr [eax + 0xb8]
0074b254 mov ecx, ebp
0074b256 mov dword ptr [esp + 0x20], edi
0074b25a call edx
0074b25c lea ecx, [esp + 0x9c]
0074b263 mov dword ptr [esp + 0x38], eax
0074b267 call dword ptr [0x803f04] ; mfc90!#316
0074b26d xor esi, esi
0074b26f lea ecx, [esp + 0x18]
0074b273 mov dword ptr [esp + 0x74], esi
0074b277 call dword ptr [0x803f04] ; mfc90!#316
0074b27d lea ecx, [esp + 0x14]
0074b281 call dword ptr [0x803f04] ; mfc90!#316
0074b287 mov ebp, dword ptr [esp + 0x80]
0074b28e push 0x812e58
0074b293 lea eax, [esp + 0x34]
0074b297 push ebp
0074b298 push eax
0074b299 mov byte ptr [esp + 0x80], 2
0074b2a1 call 0x40e160 ; ??HATL@@YA?AV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@0@ABV10@PBD@Z
0074b2a6 add esp, 0xc
0074b2a9 lea ecx, [esp + 0x30]
0074b2ad mov byte ptr [esp + 0x74], 3
0074b2b2 call dword ptr [0x802fe0] ; mfc90!#3178
0074b2b8 push eax
0074b2b9 lea ecx, [esp + 0x34]
0074b2bd call dword ptr [0x803384] ; mfc90!#2691
0074b2c3 push 1
0074b2c5 push 0x812e58
0074b2ca push ebx
0074b2cb mov dword ptr [esp + 0x48], eax
0074b2cf call 0x746ae0 ; ?GetTextExtentX@@YAHPAVCDC@@PADH@Z
0074b2d4 add esp, 0xc
0074b2d7 cmp edi, dword ptr [esp + 0x98]
0074b2de mov dword ptr [esp + 0x44], eax
0074b2e2 jg 0x74b6ff
0074b2e8 jmp 0x74b2f0
0074b2ea lea ebx, [ebx]
0074b2f0 mov ecx, dword ptr [esp + 0x20]
0074b2f4 mov edx, dword ptr [esp + 0x3c]
0074b2f8 mov al, byte ptr [edx + ecx]
0074b2fb inc ecx
0074b2fc mov byte ptr [esp + 0x40], al
0074b300 mov dword ptr [esp + 0x20], ecx
0074b304 test al, al
0074b306 je 0x74b6ff
0074b30c cmp al, 0x20
0074b30e je 0x74b32f
0074b310 cmp al, 9
0074b312 je 0x74b32f
0074b314 cmp al, 0xa
0074b316 je 0x74b32f
0074b318 mov eax, dword ptr [esp + 0x40]
0074b31c push eax
0074b31d lea ecx, [esp + 0xa0]
0074b324 call dword ptr [0x803e40] ; mfc90!#942
0074b32a jmp 0x74b6ee
0074b32f lea ecx, [esp + 0x9c]
0074b336 call dword ptr [0x802fd8] ; mfc90!#4311
0074b33c test al, al
0074b33e jne 0x74b6ee
0074b344 test esi, esi
0074b346 je 0x74b39b
0074b348 push 0x812e58
0074b34d lea ecx, [esp + 0x28]
0074b351 call dword ptr [0x803f10] ; mfc90!#310
0074b357 mov esi, dword ptr [ebx]
0074b359 push 0
0074b35b lea ecx, [esp + 0x60]
0074b35f push ecx
0074b360 lea ecx, [esp + 0x2c]
0074b364 mov byte ptr [esp + 0x7c], 4
0074b369 add esi, 0x70
0074b36c call dword ptr [0x802fe0] ; mfc90!#3178
0074b372 push eax
0074b373 lea ecx, [esp + 0x30]
0074b377 call dword ptr [0x803ee0] ; mfc90!#910
0074b37d mov edx, dword ptr [esi]
0074b37f push eax
0074b380 mov ecx, ebx
0074b382 call edx
0074b384 lea ecx, [esp + 0x24]
0074b388 mov byte ptr [esp + 0x74], 3
0074b38d call dword ptr [0x803f14] ; mfc90!#601
0074b393 mov eax, dword ptr [esp + 0x44]
0074b397 add dword ptr [esp + 0x5c], eax
0074b39b xor eax, eax
0074b39d cmp dword ptr [esp + 0x38], eax
0074b3a1 mov dword ptr [esp + 0x34], eax
0074b3a5 jle 0x74b696
0074b3ab mov ecx, dword ptr [esp + 0x48]
0074b3af mov edx, dword ptr [ecx]
0074b3b1 push eax
0074b3b2 mov eax, dword ptr [edx + 0xbc]
0074b3b8 call eax
0074b3ba mov edi, eax
0074b3bc mov esi, dword ptr [edi + 0x30]
0074b3bf test esi, esi
0074b3c1 jl 0x74b67f
0074b3c7 mov ecx, ebp
0074b3c9 call dword ptr [0x802fe0] ; mfc90!#3178
0074b3cf dec eax
0074b3d0 cmp esi, eax
0074b3d2 jg 0x74b67f
0074b3d8 cmp dword ptr [edi + 0x34], 1
0074b3dc jle 0x74b67f
0074b3e2 mov ecx, ebp
0074b3e4 call dword ptr [0x802fe0] ; mfc90!#3178
0074b3ea mov ecx, dword ptr [edi + 0x34]
0074b3ed add ecx, esi
0074b3ef cmp ecx, eax
0074b3f1 jg 0x74b67f
0074b3f7 mov eax, dword ptr [esp + 0x94]
0074b3fe xor ebx, ebx
0074b400 cmp eax, esi
0074b402 jle 0x74b45d
0074b404 sub eax, esi
0074b406 push eax
0074b407 push esi
0074b408 lea edx, [esp + 0x30]
0074b40c push edx
0074b40d mov ecx, ebp
0074b40f call dword ptr [0x803a3c] ; mfc90!#4507
0074b415 lea ecx, [esp + 0x28]
0074b419 mov byte ptr [esp + 0x74], 5
0074b41e call dword ptr [0x802fe0] ; mfc90!#3178
0074b424 push eax
0074b425 lea ecx, [esp + 0x2c]
0074b429 call dword ptr [0x803384] ; mfc90!#2691
0074b42f push 0x812e58
0074b434 push eax
0074b435 call dword ptr [0x802614] ; MSVCR90!_mbsspnp
0074b43b add esp, 8
0074b43e test eax, eax
0074b440 jne 0x74b445
0074b442 lea ebx, [eax + 1]
0074b445 lea ecx, [esp + 0x28]
0074b449 mov byte ptr [esp + 0x74], 3
0074b44e call dword ptr [0x803f14] ; mfc90!#601
0074b454 cmp esi, dword ptr [esp + 0x94]
0074b45b jl 0x74b46b
0074b45d mov eax, dword ptr [edi + 0x34]
0074b460 add eax, esi
0074b462 cmp eax, dword ptr [esp + 0x98]
0074b469 jle 0x74b473
0074b46b test ebx, ebx
0074b46d je 0x74b67f
0074b473 mov ecx, dword ptr [edi + 0x34]
0074b476 push ecx
0074b477 push esi
0074b478 lea edx, [esp + 0x88]
0074b47f push edx
0074b480 mov ecx, ebp
0074b482 call dword ptr [0x803a3c] ; mfc90!#4507
0074b488 lea ecx, [esp + 0x80]
0074b48f mov byte ptr [esp + 0x74], 6
0074b494 call dword ptr [0x80381c] ; mfc90!#6676
0074b49a push 0
0074b49c lea ecx, [esp + 0x84]
0074b4a3 call dword ptr [0x803ee0] ; mfc90!#910
0074b4a9 push eax
0074b4aa lea ecx, [esp + 0xa4]
0074b4b1 call dword ptr [0x803a98] ; mfc90!#2481
0074b4b7 cmp eax, -1
0074b4ba je 0x74b66d
0074b4c0 mov ebx, dword ptr [esp + 0x20]
0074b4c4 cmp esi, ebx
0074b4c6 jge 0x74b66d
0074b4cc lea ecx, [esp + 0x9c]
0074b4d3 call dword ptr [0x802fe0] ; mfc90!#3178
0074b4d9 mov ecx, esi
0074b4db sub ecx, ebx
0074b4dd lea edx, [eax + ecx + 1]
0074b4e1 push edx
0074b4e2 push 0
0074b4e4 lea eax, [esp + 0x54]
0074b4e8 push eax
0074b4e9 lea ecx, [esp + 0xa8]
0074b4f0 call dword ptr [0x803a3c] ; mfc90!#4507
0074b4f6 push eax
0074b4f7 lea ecx, [esp + 0x1c]
0074b4fb mov byte ptr [esp + 0x78], 7
0074b500 call dword ptr [0x803144] ; mfc90!#817
0074b506 lea ecx, [esp + 0x4c]
0074b50a mov byte ptr [esp + 0x74], 6
0074b50f call dword ptr [0x803f14] ; mfc90!#601
0074b515 lea ecx, [esp + 0x18]
0074b519 call dword ptr [0x802fd8] ; mfc90!#4311
0074b51f test al, al
0074b521 jne 0x74b551
0074b523 push 0x8800
0074b528 lea ecx, [esp + 0x60]
0074b52c push ecx
0074b52d mov ecx, dword ptr [esp + 0x24]
0074b531 lea edx, [esp + 0x20]
0074b535 push edx
0074b536 call 0x6a7320 ; ?DrawTextA@CDC@@QAEHABV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@ATL@@PAUta
0074b53b mov ecx, dword ptr [esp + 0x1c]
0074b53f lea eax, [esp + 0x18]
0074b543 push eax
0074b544 push ecx
0074b545 call 0x7469f0 ; ?GetTextExtentX@@YAHPAVCDC@@ABV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@AT
0074b54a add esp, 8
0074b54d add dword ptr [esp + 0x5c], eax
0074b551 mov ecx, dword ptr [esp + 0x5c]
0074b555 mov edx, dword ptr [esp + 0x60]
0074b559 push 1
0074b55b push 0x8000
0074b560 sub esp, 0x10
0074b563 mov eax, esp
0074b565 mov dword ptr [eax], ecx
0074b567 mov dword ptr [esp + 0x44], ecx
0074b56b mov ecx, dword ptr [esp + 0x7c]
0074b56f mov dword ptr [eax + 4], edx
0074b572 mov edx, dword ptr [esp + 0x80]
0074b579 push ecx
0074b57a mov dword ptr [eax + 8], ecx
0074b57d mov ecx, esp
0074b57f mov dword ptr [esp + 0x74], esp
0074b583 push ebp
0074b584 mov dword ptr [eax + 0xc], edx
0074b587 call dword ptr [0x803ed4] ; mfc90!#300
0074b58d mov edx, dword ptr [esp + 0x98]
0074b594 mov ecx, dword ptr [esp + 0x6c]
0074b598 mov eax, dword ptr [ecx]
0074b59a mov eax, dword ptr [eax + 0xf4]
0074b5a0 push edi
0074b5a1 push edx
0074b5a2 lea edx, [esp + 0x50]
0074b5a6 push edx
0074b5a7 call eax
0074b5a9 mov ecx, dword ptr [esp + 0x2c]
0074b5ad mov dword ptr [esp + 0x5c], ecx
0074b5b1 lea ecx, [esp + 0x9c]
0074b5b8 call dword ptr [0x802fe0] ; mfc90!#3178
0074b5be mov edx, dword ptr [edi + 0x34]
0074b5c1 sub esi, ebx
0074b5c3 add eax, esi
0074b5c5 lea esi, [eax + edx + 1]
0074b5c9 test esi, esi
0074b5cb jl 0x74b660
0074b5d1 lea ecx, [esp + 0x9c]
0074b5d8 call dword ptr [0x802fe0] ; mfc90!#3178
0074b5de sub eax, esi
0074b5e0 test eax, eax
0074b5e2 jle 0x74b660
0074b5e4 lea ecx, [esp + 0x9c]
0074b5eb call dword ptr [0x802fe0] ; mfc90!#3178
0074b5f1 sub eax, esi
0074b5f3 push eax
0074b5f4 push esi
0074b5f5 lea eax, [esp + 0x5c]
0074b5f9 push eax
0074b5fa lea ecx, [esp + 0xa8]
0074b601 call dword ptr [0x803a3c] ; mfc90!#4507
0074b607 push eax
0074b608 lea ecx, [esp + 0x18]
0074b60c mov byte ptr [esp + 0x78], 8
0074b611 call dword ptr [0x803144] ; mfc90!#817
0074b617 lea ecx, [esp + 0x54]
0074b61b mov byte ptr [esp + 0x74], 6
0074b620 call dword ptr [0x803f14] ; mfc90!#601
0074b626 lea ecx, [esp + 0x14]
0074b62a call dword ptr [0x802fd8] ; mfc90!#4311
0074b630 test al, al
0074b632 jne 0x74b660
0074b634 mov esi, dword ptr [esp + 0x1c]
0074b638 push 0x8800
0074b63d lea ecx, [esp + 0x60]
0074b641 push ecx
0074b642 lea edx, [esp + 0x1c]
0074b646 push edx
0074b647 mov ecx, esi
0074b649 call 0x6a7320 ; ?DrawTextA@CDC@@QAEHABV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@ATL@@PAUta
0074b64e lea eax, [esp + 0x14]
0074b652 push eax
0074b653 push esi
0074b654 call 0x7469f0 ; ?GetTextExtentX@@YAHPAVCDC@@ABV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@AT
0074b659 add esp, 8
0074b65c add dword ptr [esp + 0x5c], eax
0074b660 lea ecx, [esp + 0x9c]
0074b667 call dword ptr [0x803e84] ; mfc90!#2327
0074b66d lea ecx, [esp + 0x80]
0074b674 mov byte ptr [esp + 0x74], 3
0074b679 call dword ptr [0x803f14] ; mfc90!#601
0074b67f mov eax, dword ptr [esp + 0x34]
0074b683 inc eax
0074b684 cmp eax, dword ptr [esp + 0x38]
0074b688 mov dword ptr [esp + 0x34], eax
0074b68c jl 0x74b3ab
0074b692 mov ebx, dword ptr [esp + 0x1c]
0074b696 mov esi, dword ptr [ebx]
0074b698 push 0x8800
0074b69d lea ecx, [esp + 0x60]
0074b6a1 push ecx
0074b6a2 lea ecx, [esp + 0xa4]
0074b6a9 add esi, 0x70
0074b6ac call dword ptr [0x802fe0] ; mfc90!#3178
0074b6b2 push eax
0074b6b3 lea ecx, [esp + 0xa8]
0074b6ba call dword ptr [0x803ee0] ; mfc90!#910
0074b6c0 mov edx, dword ptr [esi]
0074b6c2 push eax
0074b6c3 mov ecx, ebx
0074b6c5 call edx
0074b6c7 lea eax, [esp + 0x9c]
0074b6ce push eax
0074b6cf push ebx
0074b6d0 call 0x7469f0 ; ?GetTextExtentX@@YAHPAVCDC@@ABV?$CStringT@DV?$StrTraitMFC_DLL@DV?$ChTraitsCRT@D@ATL@@@@@AT
0074b6d5 add dword ptr [esp + 0x64], eax
0074b6d9 add esp, 8
0074b6dc lea ecx, [esp + 0x9c]
0074b6e3 call dword ptr [0x803e84] ; mfc90!#2327
0074b6e9 mov esi, 1
0074b6ee mov ecx, dword ptr [esp + 0x20]
0074b6f2 cmp ecx, dword ptr [esp + 0x98]
0074b6f9 jle 0x74b2f0
0074b6ff lea ecx, [esp + 0x30]
0074b703 call dword ptr [0x803f14] ; mfc90!#601
0074b709 lea ecx, [esp + 0x14]
0074b70d call dword ptr [0x803f14] ; mfc90!#601
0074b713 lea ecx, [esp + 0x18]
0074b717 call dword ptr [0x803f14] ; mfc90!#601
0074b71d lea ecx, [esp + 0x9c]
0074b724 call dword ptr [0x803f14] ; mfc90!#601
0074b72a mov ecx, dword ptr [esp + 0x6c]
0074b72e mov dword ptr fs:[0], ecx
0074b735 pop ecx
0074b736 pop edi
0074b737 pop esi
0074b738 pop ebp
0074b739 pop ebx
0074b73a add esp, 0x64
0074b73d ret 0x24
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from xtp-11.2.2-shared-mfc-string-calls roc_report_paint_native_mbcs_build_prelude_238cbffbc32a0a3a.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /MD /GS /EHsc /Ob1
// roc-lib: xtp-11.2.2-shared-mfc-string-calls roc_report_paint_native_mbcs_build_prelude_238cbffbc32a0a3a.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 0.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0074b1a0 1440 bytes unit=CXTPReportPaintManager
candidate @fn_0074b1a0@44 1447 bytes: first divergence at insn 4 (0074b1ae)
--- target
+++ candidate
@@ -3,382 +3,366 @@
 mov eax, dword ptr fs:[0]
 push eax
-sub esp, 0x58
+mov dword ptr fs:[0], esp
+sub esp, 0x98
+mov eax, dword ptr [esp + 0xa8]
+mov ecx, dword ptr [eax + 0x28]
 push ebx
-push ebp
+mov ebx, dword ptr [eax + 0x10]
+push ebp
+mov ebp, dword ptr [eax + 0x24]
+mov eax, dword ptr [esp + 0xc0]
 push esi
+mov esi, dword ptr [esp + 0xbc]
+and ecx, 3
 push edi
-mov eax, dword ptr [0]
-xor eax, esp
-push eax
-lea eax, [esp + 0x6c]
-mov dword ptr fs:[0], eax
-mov dword ptr [esp + 0x50], ecx
-mov ecx, dword ptr [esp + 0x7c]
-mov ebx, dword ptr [ecx + 0x24]
-mov ebp, dword ptr [ecx + 0x10]
-mov eax, dword ptr [esp + 0x88]
-mov ecx, dword ptr [ecx + 0x28]
-mov esi, dword ptr [esp + 0x84]
-mov edx, dword ptr [esp + 0x90]
-mov dword ptr [esp + 0x60], eax
-mov eax, dword ptr [esp + 0x8c]
-and ecx, 3
-mov dword ptr [esp + 0x1c], ebx
-mov dword ptr [esp + 0x48], ebp
-mov dword ptr [esp + 0x5c], esi
-mov dword ptr [esp + 0x64], eax
-mov dword ptr [esp + 0x68], edx
+mov dword ptr [esp + 0x40], ebx
+mov dword ptr [esp + 0x18], esi
 test cl, 2
-je 0x74b21d
-sub eax, dword ptr [esp + 0x9c]
-jmp 0x74b232
+je 0x74b1f6
+sub eax, dword ptr [esp + 0xd8]
+jmp 0x74b20b
 test cl, 1
-je 0x74b23a
+je 0x74b20b
 sub eax, esi
-sub eax, dword ptr [esp + 0x9c]
+sub eax, dword ptr [esp + 0xd8]
 cdq 
 sub eax, edx
 sar eax, 1
 add eax, esi
+test cl, 3
+je 0x74b21c
 cmp eax, esi
+mov dword ptr [esp + 0x18], eax
+jg 0x74b21c
+mov dword ptr [esp + 0x18], esi
+mov eax, dword ptr [ebx]
+mov esi, dword ptr [esp + 0xd0]
+mov edx, dword ptr [eax + 0xb8]
+mov edi, dword ptr [esp + 0x18]
+mov ecx, ebx
+mov dword ptr [esp + 0x1c], esi
+call edx
+lea ecx, [esp + 0x14]
+mov dword ptr [esp + 0x38], eax
+call dword ptr [0]
+lea ecx, [esp + 0x54]
+mov dword ptr [esp + 0xb0], 0
+call dword ptr [0]
+lea ecx, [esp + 0x44]
+call dword ptr [0]
+mov eax, dword ptr [esp + 0xbc]
+push 0
+push eax
+lea ecx, [esp + 0x3c]
+push ecx
+mov byte ptr [esp + 0xbc], 2
+mov byte ptr [esp + 0x1f], 0
+call <out>
+add esp, 0xc
+mov edx, dword ptr [esp + 0x34]
+mov eax, dword ptr [edx - 0xc]
+push eax
+lea ecx, [esp + 0x38]
+mov byte ptr [esp + 0xb4], 3
+call dword ptr [0]
+push 1
+push 0
+push ebp
+mov dword ptr [esp + 0x58], eax
+call <out>
+add esp, 0xc
+cmp esi, dword ptr [esp + 0xd4]
+mov dword ptr [esp + 0x48], eax
+jg 0x74b704
+lea ebx, [ebx]
+mov ecx, dword ptr [esp + 0x1c]
+mov eax, dword ptr [esp + 0x4c]
+mov al, byte ptr [eax + ecx]
+inc ecx
+mov byte ptr [esp + 0x50], al
+mov dword ptr [esp + 0x1c], ecx
+test al, al
+je 0x74b704
+cmp al, 0x20
+je 0x74b30c
+cmp al, 9
+je 0x74b30c
+cmp al, 0xa
+je 0x74b30c
+mov ecx, dword ptr [esp + 0x50]
+push ecx
+lea ecx, [esp + 0x18]
+call dword ptr [0]
+jmp 0x74b6f3
+mov edx, dword ptr [esp + 0x14]
+cmp dword ptr [edx - 0xc], 0
+je 0x74b6f3
+cmp byte ptr [esp + 0x13], 0
+je 0x74b39b
+push 0
+lea ecx, [esp + 0x30]
+call dword ptr [0]
+mov eax, dword ptr [esp + 0xc4]
+mov ecx, dword ptr [esp + 0xc8]
+mov edx, dword ptr [esp + 0xcc]
+mov esi, dword ptr [ebp]
+mov dword ptr [esp + 0x60], ecx
 mov dword ptr [esp + 0x5c], eax
-jg 0x74b240
-mov eax, esi
-mov dword ptr [esp + 0x5c], eax
-mov edi, dword ptr [esp + 0x94]
-mov dword ptr [esp + 0x2c], eax
-mov eax, dword ptr [ebp]
-mov edx, dword ptr [eax + 0xb8]
-mov ecx, ebp
-mov dword ptr [esp + 0x20], edi
+mov eax, dword ptr [esp + 0x2c]
+push 0
+lea ecx, [esp + 0x5c]
+push ecx
+mov dword ptr [esp + 0x60], edi
+mov dword ptr [esp + 0x6c], edx
+mov eax, dword ptr [eax - 0xc]
+push eax
+push 0
+lea ecx, [esp + 0x3c]
+mov byte ptr [esp + 0xc0], 4
+add esi, 0x70
+call dword ptr [0]
+mov edx, dword ptr [esi]
+push eax
+mov ecx, ebp
 call edx
-lea ecx, [esp + 0x9c]
-mov dword ptr [esp + 0x38], eax
-call dword ptr [0]
-xor esi, esi
-lea ecx, [esp + 0x18]
-mov dword ptr [esp + 0x74], esi
-call dword ptr [0]
-lea ecx, [esp + 0x14]
-call dword ptr [0]
-mov ebp, dword ptr [esp + 0x80]
-push 0
-lea eax, [esp + 0x34]
-push ebp
-push eax
-mov byte ptr [esp + 0x80], 2
-call <out>
-add esp, 0xc
-lea ecx, [esp + 0x30]
-mov byte ptr [esp + 0x74], 3
-call dword ptr [0]
-push eax
-lea ecx, [esp + 0x34]
-call dword ptr [0]
-push 1
-push 0
-push ebx
-mov dword ptr [esp + 0x48], eax
-call <out>
-add esp, 0xc
-cmp edi, dword ptr [esp + 0x98]
-mov dword ptr [esp + 0x44], eax
-jg 0x74b6ff
-jmp 0x74b2f0
-lea ebx, [ebx]
-mov ecx, dword ptr [esp + 0x20]
-mov edx, dword ptr [esp + 0x3c]
-mov al, byte ptr [edx + ecx]
-inc ecx
-mov byte ptr [esp + 0x40], al
-mov dword ptr [esp + 0x20], ecx
-test al, al
-je 0x74b6ff
-cmp al, 0x20
-je 0x74b32f
-cmp al, 9
-je 0x74b32f
-cmp al, 0xa
-je 0x74b32f
-mov eax, dword ptr [esp + 0x40]
-push eax
-lea ecx, [esp + 0xa0]
-call dword ptr [0]
-jmp 0x74b6ee
-lea ecx, [esp + 0x9c]
-call dword ptr [0]
-test al, al
-jne 0x74b6ee
-test esi, esi
-je 0x74b39b
-push 0
-lea ecx, [esp + 0x28]
-call dword ptr [0]
-mov esi, dword ptr [eb
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <afxwin.h>
#include <mbstring.h>

// INFERRED: this is a best-effort reconstruction. It is not byte-exact, and several callee argument layouts are guesses.
extern "C" int GetTextExtentX_raw(CDC* dc, const char* s, int n);   // 0x00746ae0
extern "C" int GetTextExtentX_str(CDC* dc, const CString& s);       // 0x007469f0

struct XtpHyperlink {
    char pad[0x30];
    int nStart;   // +0x30
    int nLen;     // +0x34
};

struct XtpDrawCtx {
    char pad0[0x10];
    void* pItems;   // +0x10, object with vtable slots 0xb8 (count) and 0xbc (item at index)
    char pad1[0x10];
    CDC* pDC;       // +0x24
    int  nFlags;    // +0x28
};

typedef int (__thiscall *GetCountFn)(void*);
typedef XtpHyperlink* (__thiscall *GetAtFn)(void*, int);

static inline int ItemsCount(void* p)
{
    return ((GetCountFn)(*(void***)p)[0xb8 / 4])(p);
}
static inline XtpHyperlink* ItemsAt(void* p, int i)
{
    return ((GetAtFn)(*(void***)p)[0xbc / 4])(p, i);
}

extern "C" void __fastcall fn_0074b1a0(void* self, int unusedEdx, XtpDrawCtx* ctx, CString* pText,
                                       int startX, int y, int right, int bottom,
                                       int pos, int endPos, int textWidth)
{
    CDC* pDC = ctx->pDC;
    void* items = ctx->pItems;
    int flags = ctx->nFlags & 3;
    int x = startX;
    int xr = right;
    int yy = y;
    int bb = bottom;

    if (flags & 2)
        xr = right - textWidth;
    else if (flags & 1)
        xr = (right - startX - textWidth) / 2 + startX;
    if (flags & 3) {
        x = xr;
        if (!(x > startX)) x = startX;
    }
    int curX = x;

    int i = pos;
    int count = ItemsCount(items);
    CString word;
    CString s1, s2;
    bool flag = false;

    CString tmp = *pText + " ";
    char* buf = tmp.GetBuffer(tmp.GetLength());
    int spaceW = GetTextExtentX_raw(pDC, " ", 1);

    if (!(pos > endPos)) {
        do {
            char c = buf[i++];
            if (!c) break;
            if (c != ' ' && c != '\t' && c != '\n') {
                word += c;
                continue;
            }
            if (word.IsEmpty())
                continue;
            if (flag) {
                CString sp(" ");
                RECT r = { curX, yy, right, bb };
                pDC->DrawText(sp.GetBuffer(0), sp.GetLength(), &r, 0);
                curX += spaceW;
            }
            for (int k = 0; k < count; k++) {
                XtpHyperlink* h = ItemsAt(items, k);
                int st = h->nStart;
                if (st < 0 || st > pText->GetLength() - 1 || h->nLen <= 1 ||
                    h->nLen + st > pText->GetLength())
                    continue;
                bool inside = false;
                if (pos > st) {
                    CString pre = pText->Mid(st, pos - st);
                    if (_mbsspnp((const unsigned char*)(const char*)pre,
                                 (const unsigned char*)" ") == 0)
                        inside = true;
                }
                if (!(st < pos) && !(h->nLen + st > endPos) ) {
                    // falls through to processing
                } else if (!inside) {
                    continue;
                }
                CString link = pText->Mid(st, h->nLen);
                link.MakeLower();
                int found = word.Find(link, 0);
                if (found != -1 && st < i) {
                    CString before = word.Mid(0, word.GetLength() + (st - i) + 1);
                    if (!before.IsEmpty()) {
                        RECT r = { curX, yy, right, bb };
                        pDC->DrawText(before, &r, 0x8800);
                        curX += GetTextExtentX_str(pDC, before);
                    }
                    RECT r2 = { curX, yy, right, bb };
                    pDC->DrawText(link, &r2, 0x8000);
                    curX = x;
                    int rest = word.GetLength() + (st - i) + h->nLen + 1;
                    if (rest >= 0 && word.GetLength() - rest > 0) {
                        CString after = word.Mid(rest, word.GetLength() - rest);
                        if (!after.IsEmpty()) {
                            RECT r3 = { curX, yy, right, bb };
                            pDC->DrawText(after, &r3, 0x8800);
                            curX += GetTextExtentX_str(pDC, after);
                        }
                    }
                    word.Empty();
                }
            }
            RECT rw = { curX, yy, right, bb };
            pDC->DrawText(word, &rw, 0x8800);
            curX += GetTextExtentX_str(pDC, word);
            word.Empty();
            flag = true;
        } while (i <= endPos);
    }
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.