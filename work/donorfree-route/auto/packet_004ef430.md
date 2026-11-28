You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ef430 at 0x004ef430   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ef430 push -1
004ef432 push 0x7cac7b
004ef437 mov eax, dword ptr fs:[0]
004ef43d push eax
004ef43e mov dword ptr fs:[0], esp
004ef445 sub esp, 0x1c
004ef448 push ebx
004ef449 push ebp
004ef44a push esi
004ef44b push edi
004ef44c push 0x97274c
004ef451 push 0x4d98d0
004ef456 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004ef45b mov esi, dword ptr [0x972734]
004ef461 lea ecx, [esi + 0x10]
004ef464 add esp, 8
004ef467 mov dword ptr [esp + 0x14], ecx
004ef46b call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004ef470 mov byte ptr [esp + 0x18], 1
004ef475 mov ecx, dword ptr [esp + 0x40]
004ef479 xor edx, edx
004ef47b mov eax, ecx
004ef47d div dword ptr [esi + 0xc]
004ef480 mov eax, dword ptr [esi + 8]
004ef483 xor ebx, ebx
004ef485 mov dword ptr [esp + 0x34], ebx
004ef489 mov eax, dword ptr [eax + edx*4]
004ef48c cmp eax, ebx
004ef48e je 0x4ef4a0
004ef490 cmp dword ptr [eax], ecx
004ef492 jne 0x4ef499
004ef494 cmp dword ptr [eax + 4], ecx
004ef497 je 0x4ef4fa
004ef499 mov eax, dword ptr [eax + 0x18]
004ef49c cmp eax, ebx
004ef49e jne 0x4ef490
004ef4a0 push 0x10
004ef4a2 mov edi, 0x826c14
004ef4a7 push 0x28
004ef4a9 mov dword ptr [esp + 0x24], edi
004ef4ad mov dword ptr [esp + 0x30], 0xa
004ef4b5 mov dword ptr [esp + 0x28], ebx
004ef4b9 call 0x508580 ; ?alignedMalloc@System@G3D@@SAPAXII@Z
004ef4be push 0x28
004ef4c0 push ebx
004ef4c1 push eax
004ef4c2 mov dword ptr [esp + 0x38], eax
004ef4c6 call 0x508a30 ; ?memset@System@G3D@@SAXPAXEI@Z
004ef4cb add esp, 0x14
004ef4ce lea ecx, [esp + 0x1c]
004ef4d2 push ecx
004ef4d3 lea edx, [esp + 0x44]
004ef4d7 push edx
004ef4d8 mov ecx, esi
004ef4da mov byte ptr [esp + 0x3c], 1
004ef4df call 0x4e9890 ; func_004e9890
004ef4e4 lea ecx, [esp + 0x1c]
004ef4e8 mov byte ptr [esp + 0x34], 0
004ef4ed mov dword ptr [esp + 0x1c], edi
004ef4f1 call 0x4d7e30 ; func_004d7e30
004ef4f6 mov ecx, dword ptr [esp + 0x40]
004ef4fa xor edx, edx
004ef4fc mov eax, ecx
004ef4fe div dword ptr [esi + 0xc]
004ef501 mov eax, dword ptr [esi + 8]
004ef504 mov eax, dword ptr [eax + edx*4]
004ef507 cmp eax, ebx
004ef509 je 0x4ef520
004ef50b jmp 0x4ef510
004ef50d lea ecx, [ecx]
004ef510 cmp dword ptr [eax], ecx
004ef512 jne 0x4ef519
004ef514 cmp dword ptr [eax + 4], ecx
004ef517 je 0x4ef520
004ef519 mov eax, dword ptr [eax + 0x18]
004ef51c cmp eax, ebx
004ef51e jne 0x4ef510
004ef520 mov ebp, dword ptr [esp + 0x3c]
004ef524 lea edi, [eax + 8]
004ef527 push ebp
004ef528 mov ecx, edi
004ef52a call 0x4e5cd0 ; func_004e5cd0
004ef52f test al, al
004ef531 jne 0x4ef575
004ef533 push 0x502a70
004ef538 push 0x4f0810
004ef53d push 1
004ef53f push 4
004ef541 lea ecx, [esp + 0x20]
004ef545 push ecx
004ef546 call 0x6a1598 ; ??_L@YGXPAXIHP6EX0@Z1@Z
004ef54b lea edx, [esp + 0x10]
004ef54f push edx
004ef550 push ebp
004ef551 mov ecx, edi
004ef553 mov byte ptr [esp + 0x3c], 2
004ef558 call 0x4e7630 ; func_004e7630
004ef55d push 0x502a70
004ef562 push 1
004ef564 push 4
004ef566 lea eax, [esp + 0x1c]
004ef56a push eax
004ef56b mov byte ptr [esp + 0x44], 0
004ef570 call 0x6a165b ; ??_M@YGXPAXIHP6EX0@Z@Z
004ef575 push ebp
004ef576 mov ecx, edi
004ef578 call 0x4e5d30 ; func_004e5d30
004ef57d mov edi, eax
004ef57f mov ebx, dword ptr [edi]
004ef581 test ebx, ebx
004ef583 jne 0x4ef623
004ef589 push 0x8c
004ef58e call 0x6a0920 ; func_006a0920
004ef593 add esp, 4
004ef596 mov dword ptr [esp + 0x10], eax
004ef59a mov byte ptr [esp + 0x34], 3
004ef59f test eax, eax
004ef5a1 je 0x4ef5b2
004ef5a3 mov ecx, dword ptr [esp + 0x40]
004ef5a7 push ecx
004ef5a8 push ebp
004ef5a9 mov ecx, eax
004ef5ab call 0x500180 ; func_00500180
004ef5b0 jmp 0x4ef5b4
004ef5b2 xor eax, eax
004ef5b4 push eax
004ef5b5 mov ecx, edi
004ef5b7 mov byte ptr [esp + 0x38], 0
004ef5bc mov ebx, eax
004ef5be call 0x598fa0 ; ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z
004ef5c3 inc dword ptr [esi + 0x5c]
004ef5c6 mov eax, dword ptr [esi + 0x5c]
004ef5c9 cdq
004ef5ca mov ecx, 0x64
004ef5cf idiv ecx
004ef5d1 test edx, edx
004ef5d3 jne 0x4ef623
004ef5d5 mov edi, dword ptr [edi]
004ef5d7 xor esi, esi
004ef5d9 mov dword ptr [esp + 0x10], esi
004ef5dd test edi, edi
004ef5df je 0x4ef5f1
004ef5e1 mov esi, edi
004ef5e3 add edi, 4
004ef5e6 push edi
004ef5e7 mov dword ptr [esp + 0x14], esi
004ef5eb call dword ptr [0x8021b0] ; KERNEL32!InterlockedIncrement
004ef5f1 mov byte ptr [esp + 0x34], 4
004ef5f6 call 0x4ed6f0 ; func_004ed6f0
004ef5fb mov byte ptr [esp + 0x34], 0
004ef600 test esi, esi
004ef602 je 0x4ef623
004ef604 lea eax, [esi + 4]
004ef607 push eax
004ef608 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ef60e test eax, eax
004ef610 jne 0x4ef623
004ef612 mov ecx, esi
004ef614 call 0x45ad90 ; ?ReferenceCountedObject_zeroWeakPointers@ReferenceCountedObject@G3D@@QAEXXZ
004ef619 mov edx, dword ptr [esi]
004ef61b mov eax, dword ptr [edx]
004ef61d push 1
004ef61f mov ecx, esi
004ef621 call eax
004ef623 mov ecx, dword ptr [esp + 0x14]
004ef627 mov dword ptr [esp + 0x34], 0xffffffff
004ef62f call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ef634 mov ecx, dword ptr [esp + 0x2c]
004ef638 pop edi
004ef639 pop esi
004ef63a pop ebp
004ef63b mov eax, ebx
004ef63d pop ebx
004ef63e mov dword ptr fs:[0], ecx
004ef645 add esp, 0x28
004ef648 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e9890: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e9890(void* self, int unusedEdx, int a1, int a2);
fn_004d7e30: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
fn_004e5cd0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
fn_004e7630: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
fn_004e5d30: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
fn_00500180: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_00500180(void* self, int unusedEdx, int a1, int a2);
fn_004ed6f0: cdecl (caller pops), 0 arg(s): extern "C" int fn_004ed6f0(void);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs-dll roc_espclaude_a0eb6c457c238b40.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by EspClaude
// roc 2008-06 004ef430
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs-dll roc_espclaude_a0eb6c457c238b40.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 72.8% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 004ef430 537 bytes unit=RBX::ViewNew::Texture
candidate ??0Local_004ef430Lock@@QAE@PAX@Z 22 bytes: first divergence at insn 0 (004ef430)
--- target
+++ candidate
@@ -1,176 +1,9 @@
-push -1
-push 0
-mov eax, dword ptr fs:[0]
-push eax
-mov dword ptr fs:[0], esp
-sub esp, 0x1c
-push ebx
-push ebp
 push esi
-push edi
-push 0
-push 0
+mov esi, ecx
+mov ecx, dword ptr [esp + 8]
+xor edx, edx
+mov dword ptr [esi], ecx
 call <out>
-mov esi, dword ptr [0]
-lea ecx, [esi + 0x10]
-add esp, 8
-mov dword ptr [esp + 0x14], ecx
-call <out>
-mov byte ptr [esp + 0x18], 1
-mov ecx, dword ptr [esp + 0x40]
-xor edx, edx
-mov eax, ecx
-div dword ptr [esi + 0xc]
-mov eax, dword ptr [esi + 8]
-xor ebx, ebx
-mov dword ptr [esp + 0x34], ebx
-mov eax, dword ptr [eax + edx*4]
-cmp eax, ebx
-je 0x4ef4a0
-cmp dword ptr [eax], ecx
-jne 0x4ef499
-cmp dword ptr [eax + 4], ecx
-je 0x4ef4fa
-mov eax, dword ptr [eax + 0x18]
-cmp eax, ebx
-jne 0x4ef490
-push 0x10
-mov edi, 0
-push 0x28
-mov dword ptr [esp + 0x24], edi
-mov dword ptr [esp + 0x30], 0xa
-mov dword ptr [esp + 0x28], ebx
-call <out>
-push 0x28
-push ebx
-push eax
-mov dword ptr [esp + 0x38], eax
-call <out>
-add esp, 0x14
-lea ecx, [esp + 0x1c]
-push ecx
-lea edx, [esp + 0x44]
-push edx
-mov ecx, esi
-mov byte ptr [esp + 0x3c], 1
-call <out>
-lea ecx, [esp + 0x1c]
-mov byte ptr [esp + 0x34], 0
-mov dword ptr [esp + 0x1c], edi
-call <out>
-mov ecx, dword ptr [esp + 0x40]
-xor edx, edx
-mov eax, ecx
-div dword ptr [esi + 0xc]
-mov eax, dword ptr [esi + 8]
-mov eax, dword ptr [eax + edx*4]
-cmp eax, ebx
-je 0x4ef520
-jmp 0x4ef510
-lea ecx, [ecx]
-cmp dword ptr [eax], ecx
-jne 0x4ef519
-cmp dword ptr [eax + 4], ecx
-je 0x4ef520
-mov eax, dword ptr [eax + 0x18]
-cmp eax, ebx
-jne 0x4ef510
-mov ebp, dword ptr [esp + 0x3c]
-lea edi, [eax + 8]
-push ebp
-mov ecx, edi
-call <out>
-test al, al
-jne 0x4ef575
-push 0
-push 0
-push 1
-push 4
-lea ecx, [esp + 0x20]
-push ecx
-call <out>
-lea edx, [esp + 0x10]
-push edx
-push ebp
-mov ecx, edi
-mov byte ptr [esp + 0x3c], 2
-call <out>
-push 0
-push 1
-push 4
-lea eax, [esp + 0x1c]
-push eax
-mov byte ptr [esp + 0x44], 0
-call <out>
-push ebp
-mov ecx, edi
-call <out>
-mov edi, eax
-mov ebx, dword ptr [edi]
-test ebx, ebx
-jne 0x4ef623
-push 0x8c
-call <out>
-add esp, 4
-mov dword ptr [esp + 0x10], eax
-mov byte ptr [esp + 0x34], 3
-test eax, eax
-je 0x4ef5b2
-mov ecx, dword ptr [esp + 0x40]
-push ecx
-push ebp
-mov ecx, eax
-call <out>
-jmp 0x4ef5b4
-xor eax, eax
-push eax
-mov ecx, edi
-mov byte ptr [esp + 0x38], 0
-mov ebx, eax
-call <out>
-inc dword ptr [esi + 0x5c]
-mov eax, dword ptr [esi + 0x5c]
-cdq 
-mov ecx, 0x64
-idiv ecx
-test edx, edx
-jne 0x4ef623
-mov edi, dword ptr [edi]
-xor esi, esi
-mov dword ptr [esp + 0x10], esi
-test edi, edi
-je 0x4ef5f1
-mov esi, edi
-add edi, 4
-push edi
-mov dword ptr [esp + 0x14], esi
-call dword ptr [0]
-mov byte ptr [esp + 0x34], 4
-call <out>
-mov byte ptr [esp + 0x34], 0
-test esi, esi
-je 0x4ef623
-lea eax, [esi + 4]
-push eax
-call dword ptr [0]
-test eax, eax
-jne 0x4ef623
-mov ecx, esi
-call <out>
-mov edx, dword ptr [esi]
-mov eax, dword ptr [edx]
-push 1
-mov ecx, esi
-call eax
-mov ecx, dword ptr [esp + 0x14]
-mov dword ptr [esp + 0x34], 0xffffffff
-call <out>
-mov ecx, dword ptr [esp + 0x2c]
-pop edi
+mov eax, esi
 pop esi
-pop ebp
-mov eax, ebx
-pop ebx
-mov dword ptr fs:[0], ecx
-add esp, 0x28
-ret 
+ret 4

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: reconstructed from the disassembly and the previous draft. This version adds the
// EH-visible locals (scoped lock, table temp, array temp, refcounted pointer temp).
#include <windows.h>

extern "C" int __fastcall fn_004e9890(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00500180(void* self, int unusedEdx, int a1, int a2);
extern "C" int fn_004ed6f0(void);

extern "C" void fn_00557330(void (*f)(), long* flag);
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
extern "C" void* fn_00508580(unsigned size, unsigned align);
extern "C" void fn_00508a30(void* p, unsigned char v, unsigned n);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx);
extern "C" void fn_004d98d0();
extern "C" long g_0097274c;
extern "C" char* g_00972734;

struct Local_004ef430Node {
    unsigned a;
    unsigned b;
    int pad[4];
    Local_004ef430Node* next;
};

struct Local_004ef430Lock {
    void* m;
    Local_004ef430Lock(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~Local_004ef430Lock() { fn_005630e0(m, 0); }
};

struct Local_004ef430Tbl {
    int z;
    int u;
    int n;
    void* p;
    virtual ~Local_004ef430Tbl() { fn_004d7e30(this, 0); }
};

struct Local_004ef430Elem {
    int v;
    Local_004ef430Elem() : v(0) {}
    ~Local_004ef430Elem() {}
};

struct Local_004ef430Rc {
    int* p;
    Local_004ef430Rc(int* q) : p(q) { if (p) InterlockedIncrement((volatile LONG*)(p + 1)); }
    ~Local_004ef430Rc() {
        if (p && InterlockedDecrement((volatile LONG*)(p + 1)) == 0) {
            fn_0045ad90(p, 0);
            (**(void (__fastcall***)(void*, int, int))p)(p, 0, 1);
        }
    }
};

extern "C" void* fn_004ef430(int arg, unsigned key)
{
    void* result;
    fn_00557330(fn_004d98d0, &g_0097274c);
    char* reg = g_00972734;
    Local_004ef430Lock lock(reg + 0x10);

    Local_004ef430Node* n =
        ((Local_004ef430Node**)*(void**)(reg + 8))[key % *(unsigned*)(reg + 0xc)];
    while (n) {
        if (n->a == key && n->b == key) break;
        n = n->next;
    }
    if (!n) {
        Local_004ef430Tbl tmp;
        tmp.z = 0;
        tmp.n = 10;
        tmp.p = fn_00508580(0x28, 0x10);
        fn_00508a30(tmp.p, 0, 0x28);
        fn_004e9890(reg, 0, (int)&key, (int)&tmp);
    }

    n = ((Local_004ef430Node**)*(void**)(reg + 8))[key % *(unsigned*)(reg + 0xc)];
    while (n) {
        if (n->a == key && n->b == key) break;
        n = n->next;
    }
    void* inner = (char*)n + 8;
    if (!(char)fn_004e5cd0(inner, 0, arg)) {
        Local_004ef430Elem def[1];
        fn_004e7630(inner, 0, arg, (int)def);
    }
    int* slot = (int*)fn_004e5d30(inner, 0, arg);
    result = (void*)*slot;
    if (!result) {
        void* mem = (void*)fn_006a0920(0x8c);
        void* t = 0;
        if (mem)
            t = (void*)fn_00500180(mem, 0, arg, (int)key);
        result = t;
        fn_00598fa0(slot, 0, t);
        int* cnt = (int*)(reg + 0x5c);
        ++*cnt;
        if (*cnt % 100 == 0) {
            Local_004ef430Rc keep((int*)*slot);
            fn_004ed6f0();
        }
    }
    return result;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.