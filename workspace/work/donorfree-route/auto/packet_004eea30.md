You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004eea30 at 0x004eea30   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004eea30 push -1
004eea32 push 0x7cabdb
004eea37 mov eax, dword ptr fs:[0]
004eea3d push eax
004eea3e mov dword ptr fs:[0], esp
004eea45 sub esp, 0x1c
004eea48 push ebx
004eea49 push ebp
004eea4a push esi
004eea4b push edi
004eea4c push 0x972740
004eea51 push 0x4d97b0
004eea56 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004eea5b mov esi, dword ptr [0x972728]
004eea61 lea ecx, [esi + 0x10]
004eea64 add esp, 8
004eea67 mov dword ptr [esp + 0x14], ecx
004eea6b call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004eea70 mov byte ptr [esp + 0x18], 1
004eea75 mov ecx, dword ptr [esp + 0x40]
004eea79 xor edx, edx
004eea7b mov eax, ecx
004eea7d div dword ptr [esi + 0xc]
004eea80 mov eax, dword ptr [esi + 8]
004eea83 xor ebx, ebx
004eea85 mov dword ptr [esp + 0x34], ebx
004eea89 mov eax, dword ptr [eax + edx*4]
004eea8c cmp eax, ebx
004eea8e je 0x4eeaa0
004eea90 cmp dword ptr [eax], ecx
004eea92 jne 0x4eea99
004eea94 cmp dword ptr [eax + 4], ecx
004eea97 je 0x4eeafa
004eea99 mov eax, dword ptr [eax + 0x18]
004eea9c cmp eax, ebx
004eea9e jne 0x4eea90
004eeaa0 push 0x10
004eeaa2 mov edi, 0x826bfc
004eeaa7 push 0x28
004eeaa9 mov dword ptr [esp + 0x24], edi
004eeaad mov dword ptr [esp + 0x30], 0xa
004eeab5 mov dword ptr [esp + 0x28], ebx
004eeab9 call 0x508580 ; ?alignedMalloc@System@G3D@@SAPAXII@Z
004eeabe push 0x28
004eeac0 push ebx
004eeac1 push eax
004eeac2 mov dword ptr [esp + 0x38], eax
004eeac6 call 0x508a30 ; ?memset@System@G3D@@SAXPAXEI@Z
004eeacb add esp, 0x14
004eeace lea ecx, [esp + 0x1c]
004eead2 push ecx
004eead3 lea edx, [esp + 0x44]
004eead7 push edx
004eead8 mov ecx, esi
004eeada mov byte ptr [esp + 0x3c], 1
004eeadf call 0x4e9550 ; func_004e9550
004eeae4 lea ecx, [esp + 0x1c]
004eeae8 mov byte ptr [esp + 0x34], 0
004eeaed mov dword ptr [esp + 0x1c], edi
004eeaf1 call 0x4d7e30 ; func_004d7e30
004eeaf6 mov ecx, dword ptr [esp + 0x40]
004eeafa xor edx, edx
004eeafc mov eax, ecx
004eeafe div dword ptr [esi + 0xc]
004eeb01 mov eax, dword ptr [esi + 8]
004eeb04 mov eax, dword ptr [eax + edx*4]
004eeb07 cmp eax, ebx
004eeb09 je 0x4eeb20
004eeb0b jmp 0x4eeb10
004eeb0d lea ecx, [ecx]
004eeb10 cmp dword ptr [eax], ecx
004eeb12 jne 0x4eeb19
004eeb14 cmp dword ptr [eax + 4], ecx
004eeb17 je 0x4eeb20
004eeb19 mov eax, dword ptr [eax + 0x18]
004eeb1c cmp eax, ebx
004eeb1e jne 0x4eeb10
004eeb20 mov ebp, dword ptr [esp + 0x3c]
004eeb24 lea edi, [eax + 8]
004eeb27 push ebp
004eeb28 mov ecx, edi
004eeb2a call 0x4e5cd0 ; func_004e5cd0
004eeb2f test al, al
004eeb31 jne 0x4eeb75
004eeb33 push 0x502a70
004eeb38 push 0x4f0810
004eeb3d push 1
004eeb3f push 4
004eeb41 lea ecx, [esp + 0x20]
004eeb45 push ecx
004eeb46 call 0x6a1598 ; ??_L@YGXPAXIHP6EX0@Z1@Z
004eeb4b lea edx, [esp + 0x10]
004eeb4f push edx
004eeb50 push ebp
004eeb51 mov ecx, edi
004eeb53 mov byte ptr [esp + 0x3c], 2
004eeb58 call 0x4e7630 ; func_004e7630
004eeb5d push 0x502a70
004eeb62 push 1
004eeb64 push 4
004eeb66 lea eax, [esp + 0x1c]
004eeb6a push eax
004eeb6b mov byte ptr [esp + 0x44], 0
004eeb70 call 0x6a165b ; ??_M@YGXPAXIHP6EX0@Z@Z
004eeb75 push ebp
004eeb76 mov ecx, edi
004eeb78 call 0x4e5d30 ; func_004e5d30
004eeb7d mov edi, eax
004eeb7f mov ebx, dword ptr [edi]
004eeb81 test ebx, ebx
004eeb83 jne 0x4eec23
004eeb89 push 0x8c
004eeb8e call 0x6a0920 ; func_006a0920
004eeb93 add esp, 4
004eeb96 mov dword ptr [esp + 0x10], eax
004eeb9a mov byte ptr [esp + 0x34], 3
004eeb9f test eax, eax
004eeba1 je 0x4eebb2
004eeba3 mov ecx, dword ptr [esp + 0x40]
004eeba7 push ecx
004eeba8 push ebp
004eeba9 mov ecx, eax
004eebab call 0x4fcfb0 ; func_004fcfb0
004eebb0 jmp 0x4eebb4
004eebb2 xor eax, eax
004eebb4 push eax
004eebb5 mov ecx, edi
004eebb7 mov byte ptr [esp + 0x38], 0
004eebbc mov ebx, eax
004eebbe call 0x598fa0 ; ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z
004eebc3 inc dword ptr [esi + 0x5c]
004eebc6 mov eax, dword ptr [esi + 0x5c]
004eebc9 cdq
004eebca mov ecx, 0x64
004eebcf idiv ecx
004eebd1 test edx, edx
004eebd3 jne 0x4eec23
004eebd5 mov edi, dword ptr [edi]
004eebd7 xor esi, esi
004eebd9 mov dword ptr [esp + 0x10], esi
004eebdd test edi, edi
004eebdf je 0x4eebf1
004eebe1 mov esi, edi
004eebe3 add edi, 4
004eebe6 push edi
004eebe7 mov dword ptr [esp + 0x14], esi
004eebeb call dword ptr [0x8021b0] ; KERNEL32!InterlockedIncrement
004eebf1 mov byte ptr [esp + 0x34], 4
004eebf6 call 0x4ece90 ; func_004ece90
004eebfb mov byte ptr [esp + 0x34], 0
004eec00 test esi, esi
004eec02 je 0x4eec23
004eec04 lea eax, [esi + 4]
004eec07 push eax
004eec08 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004eec0e test eax, eax
004eec10 jne 0x4eec23
004eec12 mov ecx, esi
004eec14 call 0x45ad90 ; ?ReferenceCountedObject_zeroWeakPointers@ReferenceCountedObject@G3D@@QAEXXZ
004eec19 mov edx, dword ptr [esi]
004eec1b mov eax, dword ptr [edx]
004eec1d push 1
004eec1f mov ecx, esi
004eec21 call eax
004eec23 mov ecx, dword ptr [esp + 0x14]
004eec27 mov dword ptr [esp + 0x34], 0xffffffff
004eec2f call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004eec34 mov ecx, dword ptr [esp + 0x2c]
004eec38 pop edi
004eec39 pop esi
004eec3a pop ebp
004eec3b mov eax, ebx
004eec3d pop ebx
004eec3e mov dword ptr fs:[0], ecx
004eec45 add esp, 0x28
004eec48 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e9550: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e9550(void* self, int unusedEdx, int a1, int a2);
fn_004d7e30: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
fn_004e5cd0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
fn_004e7630: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
fn_004e5d30: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
fn_004fcfb0: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004fcfb0(void* self, int unusedEdx, int a1, int a2);
fn_004ece90: cdecl (caller pops), 0 arg(s): extern "C" int fn_004ece90(void);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs-dll roc_espclaude_55da838f8acf90fb.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by EspClaude
// roc 2008-06 004eea30
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs-dll roc_espclaude_55da838f8acf90fb.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 51.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 004eea30 537 bytes unit=RBX::ViewNew::Texture
candidate ??0Local_004eea30_Lock@@QAE@PAX@Z 22 bytes: first divergence at insn 0 (004eea30)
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
-je 0x4eeaa0
-cmp dword ptr [eax], ecx
-jne 0x4eea99
-cmp dword ptr [eax + 4], ecx
-je 0x4eeafa
-mov eax, dword ptr [eax + 0x18]
-cmp eax, ebx
-jne 0x4eea90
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
-je 0x4eeb20
-jmp 0x4eeb10
-lea ecx, [ecx]
-cmp dword ptr [eax], ecx
-jne 0x4eeb19
-cmp dword ptr [eax + 4], ecx
-je 0x4eeb20
-mov eax, dword ptr [eax + 0x18]
-cmp eax, ebx
-jne 0x4eeb10
-mov ebp, dword ptr [esp + 0x3c]
-lea edi, [eax + 8]
-push ebp
-mov ecx, edi
-call <out>
-test al, al
-jne 0x4eeb75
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
-jne 0x4eec23
-push 0x8c
-call <out>
-add esp, 4
-mov dword ptr [esp + 0x10], eax
-mov byte ptr [esp + 0x34], 3
-test eax, eax
-je 0x4eebb2
-mov ecx, dword ptr [esp + 0x40]
-push ecx
-push ebp
-mov ecx, eax
-call <out>
-jmp 0x4eebb4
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
-jne 0x4eec23
-mov edi, dword ptr [edi]
-xor esi, esi
-mov dword ptr [esp + 0x10], esi
-test edi, edi
-je 0x4eebf1
-mov esi, edi
-add edi, 4
-push edi
-mov dword ptr [esp + 0x14], esi
-call dword ptr [0]
-mov byte ptr [esp + 0x34], 4
-call <out>
-mov byte ptr [esp + 0x34], 0
-test esi, esi
-je 0x4eec23
-lea eax, [esi + 4]
-push eax
-call dword ptr [0]
-test eax, eax
-jne 0x4eec23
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
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: best-effort reconstruction, not compiled or diffed. Locals, lock guard and temp type are guesses from the disassembly.
#include <windows.h>

namespace boost { void call_once(void (*f)(), long& flag); }

extern "C" {
int __fastcall fn_004e9550(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004d7e30(void* self, int unusedEdx);
int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
int fn_006a0920(int a1);
int __fastcall fn_004fcfb0(void* self, int unusedEdx, int a1, int a2);
int fn_004ece90(void);
void __fastcall fn_00563090(void* self, int unusedEdx);
void __fastcall fn_005630e0(void* self, int unusedEdx);
void fn_004d97b0(void);
void* fn_00508580(unsigned size, unsigned align);
void fn_00508a30(void* p, unsigned char v, unsigned n);
extern long g_00972740;
}

struct Local_004eea30_Node {
    unsigned key;
    unsigned key2;
    int value[4];
    Local_004eea30_Node* next;
};

struct Local_004eea30_Registry {
    int pad0[2];
    Local_004eea30_Node** buckets;
    unsigned bucketCount;
    char mutex[0x4c];
    int insertCount;
};

extern Local_004eea30_Registry* g_00972728;

struct Local_004eea30_Lock {
    void* m;
    explicit Local_004eea30_Lock(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~Local_004eea30_Lock() { fn_005630e0(m, 0); }
};

static Local_004eea30_Node* Local_004eea30_find(Local_004eea30_Registry* r, unsigned k)
{
    Local_004eea30_Node* n = r->buckets[k % r->bucketCount];
    while (n) {
        if (n->key == k && n->key2 == k)
            break;
        n = n->next;
    }
    return n;
}

extern "C" int fn_004eea30(unsigned guid)
{
    boost::call_once(fn_004d97b0, g_00972740);
    Local_004eea30_Registry* r = g_00972728;
    Local_004eea30_Lock lock(r->mutex);

    int result = 0;
    if (!Local_004eea30_find(r, guid)) {
        struct Tmp { int vt; int size; int data; } tmp;
        tmp.size = 10;
        tmp.data = (int)fn_00508580(0x28, 0x10);
        fn_00508a30((void*)tmp.data, 0, 0x28);
        fn_004e9550(r, 0, (int)&guid, (int)&tmp);
        fn_004d7e30(&tmp, 0);
    }
    Local_004eea30_Node* n = Local_004eea30_find(r, guid);
    if (!fn_004e5cd0(&n->value, 0, guid)) {
        fn_004e7630(&n->value, 0, guid, 0);
    }
    int* slot = (int*)fn_004e5d30(&n->value, 0, guid);
    result = *slot;
    if (!result) {
        int obj = fn_006a0920(0x8c);
        if (obj)
            obj = fn_004fcfb0((void*)obj, 0, guid, guid);
        result = obj;
        *slot = obj;
        if (++r->insertCount % 100 == 0)
            fn_004ece90();
    }
    return result;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.