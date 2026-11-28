You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0059c4a0 at 0x0059c4a0   (demangled: ?)
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0059c4a0 push -1
0059c4a2 push 0x7db249
0059c4a7 mov eax, dword ptr fs:[0]
0059c4ad push eax
0059c4ae mov dword ptr fs:[0], esp
0059c4b5 sub esp, 0x20
0059c4b8 push ebx
0059c4b9 push ebp
0059c4ba push esi
0059c4bb push edi
0059c4bc push 0x94ab60
0059c4c1 mov esi, ecx
0059c4c3 push 0x832df0 ; 'FormFactor'
0059c4c8 mov dword ptr [esp + 0x34], esi
0059c4cc call 0x56c590 ; ??0EnumDescriptor@Reflection@RBX@@IAE@PBDABVtype_info@@@Z
0059c4d1 lea eax, [esp + 0x27]
0059c4d5 push eax
0059c4d6 lea edx, [esp + 0x2b]
0059c4da xor edi, edi
0059c4dc lea ecx, [esi + 0x30]
0059c4df push edx
0059c4e0 mov dword ptr [esp + 0x40], edi
0059c4e4 mov dword ptr [esi], 0x832db8
0059c4ea call 0x446110 ; ??0?$_Tree@V?$_Tmap_traits@HPAVLDraw2RobloxColorMap@LDraw2Lua@RBX@@U?$less@H@std@@V?$alloc
0059c4ef lea eax, [esp + 0x27]
0059c4f3 push eax
0059c4f4 lea ecx, [esp + 0x2b]
0059c4f8 lea ebp, [esi + 0x50]
0059c4fb push ecx
0059c4fc mov ecx, ebp
0059c4fe mov byte ptr [esp + 0x40], 1
0059c503 call 0x446110 ; ??0?$_Tree@V?$_Tmap_traits@HPAVLDraw2RobloxColorMap@LDraw2Lua@RBX@@U?$less@H@std@@V?$alloc
0059c508 push 4
0059c50a mov byte ptr [esp + 0x3c], 2
0059c50f lea ebx, [esi + 0x70]
0059c512 call 0x6a0920 ; func_006a0920
0059c517 add esp, 4
0059c51a cmp eax, edi
0059c51c je 0x59c522
0059c51e mov dword ptr [eax], ebx
0059c520 jmp 0x59c524
0059c522 xor eax, eax
0059c524 mov dword ptr [ebx], eax
0059c526 mov dword ptr [ebx + 0xc], edi
0059c529 mov dword ptr [ebx + 0x10], edi
0059c52c mov dword ptr [ebx + 0x14], edi
0059c52f push 4
0059c531 mov byte ptr [esp + 0x3c], 4
0059c536 lea ebx, [esi + 0x88]
0059c53c call 0x6a0920 ; func_006a0920
0059c541 add esp, 4
0059c544 cmp eax, edi
0059c546 je 0x59c54c
0059c548 mov dword ptr [eax], ebx
0059c54a jmp 0x59c54e
0059c54c xor eax, eax
0059c54e mov dword ptr [ebx], eax
0059c550 mov dword ptr [ebx + 0xc], edi
0059c553 mov dword ptr [ebx + 0x10], edi
0059c556 mov dword ptr [ebx + 0x14], edi
0059c559 push 4
0059c55b mov byte ptr [esp + 0x3c], 6
0059c560 lea ebx, [esi + 0xa0]
0059c566 call 0x6a0920 ; func_006a0920
0059c56b add esp, 4
0059c56e cmp eax, edi
0059c570 je 0x59c576
0059c572 mov dword ptr [eax], ebx
0059c574 jmp 0x59c578
0059c576 xor eax, eax
0059c578 mov dword ptr [ebx], eax
0059c57a mov dword ptr [ebx + 0xc], edi
0059c57d mov dword ptr [ebx + 0x10], edi
0059c580 mov dword ptr [ebx + 0x14], edi
0059c583 push 4
0059c585 mov byte ptr [esp + 0x3c], 8
0059c58a lea ebx, [esi + 0xb8]
0059c590 call 0x6a0920 ; func_006a0920
0059c595 add esp, 4
0059c598 cmp eax, edi
0059c59a je 0x59c5a0
0059c59c mov dword ptr [eax], ebx
0059c59e jmp 0x59c5a2
0059c5a0 xor eax, eax
0059c5a2 mov dword ptr [ebx], eax
0059c5a4 mov dword ptr [ebx + 0xc], edi
0059c5a7 mov dword ptr [ebx + 0x10], edi
0059c5aa mov dword ptr [ebx + 0x14], edi
0059c5ad push 4
0059c5af mov byte ptr [esp + 0x3c], 0xa
0059c5b4 lea ebx, [esi + 0xd0]
0059c5ba call 0x6a0920 ; func_006a0920
0059c5bf add esp, 4
0059c5c2 cmp eax, edi
0059c5c4 je 0x59c5ca
0059c5c6 mov dword ptr [eax], ebx
0059c5c8 jmp 0x59c5cc
0059c5ca xor eax, eax
0059c5cc mov dword ptr [ebx], eax
0059c5ce mov dword ptr [ebx + 0xc], edi
0059c5d1 mov dword ptr [ebx + 0x10], edi
0059c5d4 mov dword ptr [ebx + 0x14], edi
0059c5d7 push 0x832de4 ; 'Symmetric'
0059c5dc push edi
0059c5dd mov ecx, esi
0059c5df mov byte ptr [esp + 0x40], 0xc
0059c5e4 call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
0059c5e9 push 0x832ddc ; 'Brick'
0059c5ee push 1
0059c5f0 mov ecx, esi
0059c5f2 call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
0059c5f7 push 0x832dd4 ; 'Plate'
0059c5fc push 2
0059c5fe mov ecx, esi
0059c600 call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
0059c605 push -1
0059c607 push 0x832dcc ; 'Block'
0059c60c call 0x553f90 ; ?declare@Name@RBX@@SAABV12@PBDH@Z
0059c611 add esp, 8
0059c614 lea edx, [esp + 0x28]
0059c618 push edx
0059c619 mov ecx, ebp
0059c61b mov dword ptr [esp + 0x2c], eax
0059c61f call 0x5644a0 ; ??A?$map@IPBVName@RBX@@U?$less@I@std@@V?$allocator@U?$pair@$$CBIPBVName@RBX@@@std@@@4@@std
0059c624 mov ecx, dword ptr [esp + 0x30]
0059c628 pop edi
0059c629 mov dword ptr [eax], 1
0059c62f mov eax, esi
0059c631 pop esi
0059c632 pop ebp
0059c633 pop ebx
0059c634 mov dword ptr fs:[0], ecx
0059c63b add esp, 0x2c
0059c63e ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs-dll roc_unit_9aa50a6c064e541c.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs-dll roc_unit_9aa50a6c064e541c.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous answer had no cpp code block; answer with exactly one fenced block.