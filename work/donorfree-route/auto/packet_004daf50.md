You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004daf50 at 0x004daf50   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004daf50 push -1
004daf52 push 0x7ca108
004daf57 mov eax, dword ptr fs:[0]
004daf5d push eax
004daf5e mov dword ptr fs:[0], esp
004daf65 sub esp, 8
004daf68 push ebx
004daf69 push ebp
004daf6a push esi
004daf6b push edi
004daf6c push 0x97273c
004daf71 push 0x4d9750
004daf76 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004daf7b mov esi, dword ptr [0x972724]
004daf81 lea ebx, [esi + 0x10]
004daf84 add esp, 8
004daf87 mov ecx, ebx
004daf89 mov dword ptr [esp + 0x10], ebx
004daf8d call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004daf92 mov byte ptr [esp + 0x14], 1
004daf97 xor ebp, ebp
004daf99 mov ecx, esi
004daf9b mov dword ptr [esp + 0x20], ebp
004daf9f call 0x4d8dc0 ; func_004d8dc0
004dafa4 push 0x10
004dafa6 push 0x50
004dafa8 mov dword ptr [esi + 0xc], 0x14
004dafaf mov dword ptr [esi + 4], ebp
004dafb2 call 0x508580 ; ?alignedMalloc@System@G3D@@SAPAXII@Z
004dafb7 mov ecx, dword ptr [esi + 0xc]
004dafba add ecx, ecx
004dafbc add ecx, ecx
004dafbe push ecx
004dafbf push ebp
004dafc0 push eax
004dafc1 mov dword ptr [esi + 8], eax
004dafc4 call 0x508a30 ; ?memset@System@G3D@@SAXPAXEI@Z
004dafc9 mov edx, dword ptr [esi + 0x34]
004dafcc mov eax, dword ptr [edx + 4]
004dafcf lea edi, [esi + 0x1c]
004dafd2 add esp, 0x14
004dafd5 push eax
004dafd6 mov ecx, edi
004dafd8 call 0x4d83e0 ; ?_Erase@?$_Tree@V?$_Tmap_traits@VDecalKey@?$MeshFactory@VPBBMesh@View@RBX@@$03@View@RBX@@V
004dafdd mov eax, dword ptr [edi + 0x18]
004dafe0 mov dword ptr [eax + 4], eax
004dafe3 mov eax, dword ptr [edi + 0x18]
004dafe6 mov dword ptr [edi + 0x1c], ebp
004dafe9 mov dword ptr [eax], eax
004dafeb mov edi, dword ptr [edi + 0x18]
004dafee mov dword ptr [edi + 8], edi
004daff1 mov ecx, dword ptr [esi + 0x54]
004daff4 mov edx, dword ptr [ecx + 4]
004daff7 add esi, 0x3c
004daffa push edx
004daffb mov ecx, esi
004daffd call 0x4d8470 ; ?_Erase@?$_Tree@V?$_Tmap_traits@VTextureKey@?$MeshFactory@VPBBMesh@View@RBX@@$03@View@RBX@
004db002 mov eax, dword ptr [esi + 0x18]
004db005 mov dword ptr [eax + 4], eax
004db008 mov eax, dword ptr [esi + 0x18]
004db00b mov dword ptr [esi + 0x1c], ebp
004db00e mov dword ptr [eax], eax
004db010 mov esi, dword ptr [esi + 0x18]
004db013 mov ecx, ebx
004db015 mov dword ptr [esi + 8], esi
004db018 mov dword ptr [esp + 0x20], 0xffffffff
004db020 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004db025 mov ecx, dword ptr [esp + 0x18]
004db029 pop edi
004db02a pop esi
004db02b pop ebp
004db02c pop ebx
004db02d mov dword ptr fs:[0], ecx
004db034 add esp, 0x14
004db037 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004d8dc0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004d8dc0(void* self, int unusedEdx);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
struct Mutex {
    unsigned char data[12];
    void lock();
    void unlock();
};

struct Node {
    Node* left;
    Node* parent;
    Node* right;
};

struct TreeA {
    unsigned char data[24];
    Node* head;
    unsigned int size;
    void erase(Node*);
};

struct TreeB {
    unsigned char data[24];
    Node* head;
    unsigned int size;
    void erase(Node*);
};

struct State {
    unsigned int unknown;
    unsigned int count;
    void* buffer;
    unsigned int capacity;
    Mutex mutex;
    TreeA first;
    TreeB second;
    void reset();
};

struct Lock {
    Mutex* mutex;
    bool acquired;
    Lock(Mutex*);
    ~Lock();
};

inline Lock::Lock(Mutex* p) : mutex(p) {
    mutex->lock();
    acquired = true;
}

inline Lock::~Lock() {
    if (acquired)
        mutex->unlock();
}

extern State* instance;
extern unsigned int initialization;
extern void __cdecl initialize();
extern void __cdecl ensureInitialized(void (__cdecl*)(), unsigned int*);
extern void* __cdecl allocate(unsigned int, unsigned int);
extern void* __cdecl fill(void*, int, unsigned int);

void __cdecl clearState() {
    ensureInitialized(initialize, &initialization);
    State* s = instance;
    Lock lock(&s->mutex);

    s->reset();
    s->capacity = 20;
    s->count = 0;
    s->buffer = allocate(80, 16);
    fill(s->buffer, 0, s->capacity * 4);

    TreeA* a = &s->first;
    a->erase(a->head->parent);
    a->head->parent = a->head;
    a->size = 0;
    a->head->left = a->head;
    a->head->right = a->head;

    TreeB* b = &s->second;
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


## Your previous draft compiled but is only 89.4% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 004daf50 232 bytes unit=RBX::ViewNew::ViewRbxGfx
candidate ??0Local_004daf50_Lock@@QAE@PAULocal_004daf50_Mutex@@@Z 24 bytes: first divergence at insn 0 (004daf50)
--- target
+++ candidate
@@ -1,75 +1,9 @@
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

// INFERRED: layout from byte-exact analog; all names file-local, real symbols supplied via extern "C" fn_ names.
struct Local_004daf50_Mutex {
    unsigned char data[12];
    // ?lock@GuidRegistryMutex@RBX@@QAEXXZ
    void lock();
    // ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
    void unlock();
};

struct Local_004daf50_Node {
    Local_004daf50_Node* left;
    Local_004daf50_Node* parent;
    Local_004daf50_Node* right;
};

struct Local_004daf50_TreeA {
    unsigned char data[24];
    Local_004daf50_Node* head;
    unsigned int size;
    void erase(Local_004daf50_Node*);
};

struct Local_004daf50_TreeB {
    unsigned char data[24];
    Local_004daf50_Node* head;
    unsigned int size;
    void erase(Local_004daf50_Node*);
};

struct Local_004daf50_State {
    unsigned int unknown;
    unsigned int count;
    void* buffer;
    unsigned int capacity;
    Local_004daf50_Mutex mutex;
    Local_004daf50_TreeA first;
    Local_004daf50_TreeB second;
    void reset();
};

struct Local_004daf50_Lock {
    Local_004daf50_Mutex* mutex;
    bool acquired;
    Local_004daf50_Lock(Local_004daf50_Mutex* p);
    ~Local_004daf50_Lock();
};

inline Local_004daf50_Lock::Local_004daf50_Lock(Local_004daf50_Mutex* p) : mutex(p) {
    mutex->lock();
    acquired = true;
}

inline Local_004daf50_Lock::~Local_004daf50_Lock() {
    if (acquired)
        mutex->unlock();
}

extern Local_004daf50_State* g_00972724;
extern unsigned int g_0097273c;
extern "C" void __cdecl fn_004d9750();
extern "C" void __cdecl fn_00557330(void (__cdecl*)(), unsigned int*);
extern "C" void* __cdecl fn_00508580(unsigned int, unsigned int);
extern "C" void* __cdecl fn_00508a30(void*, int, unsigned int);

extern "C" int __fastcall fn_004d8dc0(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d83e0(void* self, int unusedEdx, Local_004daf50_Node* n);
extern "C" void __fastcall fn_004d8470(void* self, int unusedEdx, Local_004daf50_Node* n);

extern "C" void __cdecl fn_004daf50() {
    fn_00557330(fn_004d9750, &g_0097273c);
    Local_004daf50_State* s = g_00972724;
    Local_004daf50_Lock lock(&s->mutex);

    fn_004d8dc0(s, 0);
    s->capacity = 20;
    s->count = 0;
    s->buffer = fn_00508580(80, 16);
    fn_00508a30(s->buffer, 0, s->capacity * 4);

    Local_004daf50_TreeA* a = &s->first;
    fn_004d83e0(a, 0, a->head->parent);
    a->head->parent = a->head;
    a->size = 0;
    a->head->left = a->head;
    a->head->right = a->head;

    Local_004daf50_TreeB* b = &s->second;
    fn_004d8470(b, 0, b->head->parent);
    b->head->parent = b->head;
    b->size = 0;
    b->head->left = b->head;
    b->head->right = b->head;
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.