You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004db310 at 0x004db310   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004db310 push -1
004db312 push 0x7ca108
004db317 mov eax, dword ptr fs:[0]
004db31d push eax
004db31e mov dword ptr fs:[0], esp
004db325 sub esp, 8
004db328 push ebx
004db329 push ebp
004db32a push esi
004db32b push edi
004db32c push 0x97274c
004db331 push 0x4d98d0
004db336 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004db33b mov esi, dword ptr [0x972734]
004db341 lea ebx, [esi + 0x10]
004db344 add esp, 8
004db347 mov ecx, ebx
004db349 mov dword ptr [esp + 0x10], ebx
004db34d call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004db352 mov byte ptr [esp + 0x14], 1
004db357 xor ebp, ebp
004db359 mov ecx, esi
004db35b mov dword ptr [esp + 0x20], ebp
004db35f call 0x4d8f80 ; func_004d8f80
004db364 push 0x10
004db366 push 0x50
004db368 mov dword ptr [esi + 0xc], 0x14
004db36f mov dword ptr [esi + 4], ebp
004db372 call 0x508580 ; ?alignedMalloc@System@G3D@@SAPAXII@Z
004db377 mov ecx, dword ptr [esi + 0xc]
004db37a add ecx, ecx
004db37c add ecx, ecx
004db37e push ecx
004db37f push ebp
004db380 push eax
004db381 mov dword ptr [esi + 8], eax
004db384 call 0x508a30 ; ?memset@System@G3D@@SAXPAXEI@Z
004db389 mov edx, dword ptr [esi + 0x34]
004db38c mov eax, dword ptr [edx + 4]
004db38f lea edi, [esi + 0x1c]
004db392 add esp, 0x14
004db395 push eax
004db396 mov ecx, edi
004db398 call 0x4d83e0 ; ?_Erase@?$_Tree@V?$_Tmap_traits@VDecalKey@?$MeshFactory@VPBBMesh@View@RBX@@$03@View@RBX@@V
004db39d mov eax, dword ptr [edi + 0x18]
004db3a0 mov dword ptr [eax + 4], eax
004db3a3 mov eax, dword ptr [edi + 0x18]
004db3a6 mov dword ptr [edi + 0x1c], ebp
004db3a9 mov dword ptr [eax], eax
004db3ab mov edi, dword ptr [edi + 0x18]
004db3ae mov dword ptr [edi + 8], edi
004db3b1 mov ecx, dword ptr [esi + 0x54]
004db3b4 mov edx, dword ptr [ecx + 4]
004db3b7 add esi, 0x3c
004db3ba push edx
004db3bb mov ecx, esi
004db3bd call 0x4d8470 ; ?_Erase@?$_Tree@V?$_Tmap_traits@VTextureKey@?$MeshFactory@VPBBMesh@View@RBX@@$03@View@RBX@
004db3c2 mov eax, dword ptr [esi + 0x18]
004db3c5 mov dword ptr [eax + 4], eax
004db3c8 mov eax, dword ptr [esi + 0x18]
004db3cb mov dword ptr [esi + 0x1c], ebp
004db3ce mov dword ptr [eax], eax
004db3d0 mov esi, dword ptr [esi + 0x18]
004db3d3 mov ecx, ebx
004db3d5 mov dword ptr [esi + 8], esi
004db3d8 mov dword ptr [esp + 0x20], 0xffffffff
004db3e0 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004db3e5 mov ecx, dword ptr [esp + 0x18]
004db3e9 pop edi
004db3ea pop esi
004db3eb pop ebp
004db3ec pop ebx
004db3ed mov dword ptr fs:[0], ecx
004db3f4 add esp, 0x14
004db3f7 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004d8f80: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004d8f80(void* self, int unusedEdx);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
struct Mutex {
    unsigned char storage[12];
    void lock();
    void unlock();
};

struct Node {
    Node* left;
    Node* parent;
    Node* right;
};

struct TreeA {
    unsigned char storage[24];
    Node* head;
    unsigned int size;
    void erase(Node*);
};

struct TreeB {
    unsigned char storage[24];
    Node* head;
    unsigned int size;
    void erase(Node*);
};

struct State {
    unsigned int field0;
    unsigned int count;
    void* data;
    unsigned int capacity;
    Mutex mutex;
    TreeA first;
    TreeB second;
    void release();
};

extern State* state;
extern int initialization;
extern void __cdecl initialize();
extern void __cdecl initializeOnce(void (__cdecl*)(), int*);
extern void* __cdecl allocateAligned(unsigned int, unsigned int);
extern void* __cdecl fillMemory(void*, int, unsigned int);

struct Guard {
    Mutex* mutex;
    bool locked;

    Guard(Mutex* p) : mutex(p) {
        mutex->lock();
        locked = true;
    }

    ~Guard() {
        if (locked)
            mutex->unlock();
    }
};

void reset()
{
    initializeOnce(initialize, &initialization);
    State* p = state;
    Guard guard(&p->mutex);

    p->release();
    p->capacity = 20;
    p->count = 0;
    p->data = allocateAligned(80, 16);
    fillMemory(p->data, 0, p->capacity * 4);

    TreeA* a = &p->first;
    a->erase(a->head->parent);
    a->head->parent = a->head;
    a->size = 0;
    a->head->left = a->head;
    a->head->right = a->head;

    TreeB* b = &p->second;
    b->erase(b->head->parent);
    b->head->parent = b->head;
    b->size = 0;
    b->head->left = b->head;
    b->head->right = b->head;
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 83.1% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 004db310 232 bytes unit=RBX::ViewNew::ViewRbxGfx
candidate ??0Local_004db310_Guard@@QAE@PAULocal_004db310_Mutex@@@Z 26 bytes: first divergence at insn 0 (004db310)
--- target
+++ candidate
@@ -1,75 +1,10 @@
-push -1
-push 0
-mov eax, dword ptr fs:[0]
-push eax
-mov dword ptr fs:[0], esp
-sub esp, 8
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
-lea ebx, [esi + 0x10]
-add esp, 8
-mov ecx, ebx
-mov dword ptr [esp + 0x10], ebx
-call <out>
-mov byte ptr [esp + 0x14], 1
-xor ebp, ebp
-mov ecx, esi
-mov dword ptr [esp + 0x20], ebp
-call <out>
-push 0x10
-push 0x50
-mov dword ptr [esi + 0xc], 0x14
-mov dword ptr [esi + 4], ebp
-call <out>
-mov ecx, dword ptr [esi + 0xc]
-add ecx, ecx
-add ecx, ecx
-push ecx
-push ebp
-push eax
-mov dword ptr [esi + 8], eax
-call <out>
-mov edx, dword ptr [esi + 0x34]
-mov eax, dword ptr [edx + 4]
-lea edi, [esi + 0x1c]
-add esp, 0x14
-push eax
-mov ecx, edi
-call <out>
-mov eax, dword ptr [edi + 0x18]
-mov dword ptr [eax + 4], eax
-mov eax, dword ptr [edi + 0x18]
-mov dword ptr [edi + 0x1c], ebp
-mov dword ptr [eax], eax
-mov edi, dword ptr [edi + 0x18]
-mov dword ptr [edi + 8], edi
-mov ecx, dword ptr [esi + 0x54]
-mov edx, dword ptr [ecx + 4]
-add esi, 0x3c
-push edx
-mov ecx, esi
-call <out>
-mov eax, dword ptr [esi + 0x18]
-mov dword ptr [eax + 4], eax
-mov eax, dword ptr [esi + 0x18]
-mov dword ptr [esi + 0x1c], ebp
-mov dword ptr [eax], eax
-mov esi, dword ptr [esi + 0x18]
-mov ecx, ebx
-mov dword ptr [esi + 8], esi
-mov dword ptr [esp + 0x20], 0xffffffff
-call <out>
-mov ecx, dword ptr [esp + 0x18]
-pop edi
+mov byte ptr [esi + 4], 1
+mov eax, esi
 pop esi
-pop ebp
-pop ebx
-mov dword ptr fs:[0], ecx
-add esp, 0x14
-ret 
+ret 4

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: layout from server-verified analog; names are local (Local_004db310_*).

struct Local_004db310_Mutex {
    unsigned char storage[12];
};

struct Local_004db310_Node {
    Local_004db310_Node* left;
    Local_004db310_Node* parent;
    Local_004db310_Node* right;
};

struct Local_004db310_TreeA {
    unsigned char storage[24];
    Local_004db310_Node* head;
    unsigned int size;
};

struct Local_004db310_TreeB {
    unsigned char storage[24];
    Local_004db310_Node* head;
    unsigned int size;
};

struct Local_004db310_State {
    unsigned int field0;
    unsigned int count;
    void* data;
    unsigned int capacity;
    Local_004db310_Mutex mutex;
    Local_004db310_TreeA first;
    Local_004db310_TreeB second;
};

extern "C" {
void __cdecl fn_004d98d0();
void __cdecl fn_00557330(void (__cdecl*)(), int*);
int __fastcall fn_00563090(Local_004db310_Mutex* self, int unusedEdx);
int __fastcall fn_005630e0(Local_004db310_Mutex* self, int unusedEdx);
int __fastcall fn_004d8f80(void* self, int unusedEdx);
void* __cdecl fn_00508580(unsigned int, unsigned int);
void* __cdecl fn_00508a30(void*, int, unsigned int);
int __fastcall fn_004d83e0(Local_004db310_TreeA* self, int unusedEdx, Local_004db310_Node* n);
int __fastcall fn_004d8470(Local_004db310_TreeB* self, int unusedEdx, Local_004db310_Node* n);
extern Local_004db310_State* g_00972734;
extern int g_0097274c;
}

struct Local_004db310_Guard {
    Local_004db310_Mutex* mutex;
    bool locked;

    __forceinline Local_004db310_Guard(Local_004db310_Mutex* p) : mutex(p) {
        fn_00563090(mutex, 0);
        locked = true;
    }

    __forceinline ~Local_004db310_Guard() {
        if (locked)
            fn_005630e0(mutex, 0);
    }
};

extern "C" void fn_004db310()
{
    fn_00557330(fn_004d98d0, &g_0097274c);
    Local_004db310_State* p = g_00972734;
    Local_004db310_Guard guard(&p->mutex);

    fn_004d8f80(p, 0);
    p->capacity = 20;
    p->count = 0;
    p->data = fn_00508580(80, 16);
    fn_00508a30(p->data, 0, p->capacity * 4);

    Local_004db310_TreeA* a = &p->first;
    fn_004d83e0(a, 0, a->head->parent);
    a->head->parent = a->head;
    a->size = 0;
    a->head->left = a->head;
    a->head->right = a->head;

    Local_004db310_TreeB* b = &p->second;
    fn_004d8470(b, 0, b->head->parent);
    b->head->parent = b->head;
    b->size = 0;
    b->head->left = b->head;
    b->head->right = b->head;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.