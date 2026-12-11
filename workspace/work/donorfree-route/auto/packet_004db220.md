You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004db220 at 0x004db220   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004db220 push -1
004db222 push 0x7ca108
004db227 mov eax, dword ptr fs:[0]
004db22d push eax
004db22e mov dword ptr fs:[0], esp
004db235 sub esp, 8
004db238 push ebx
004db239 push ebp
004db23a push esi
004db23b push edi
004db23c push 0x972748
004db241 push 0x4d9870
004db246 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004db24b mov esi, dword ptr [0x972730]
004db251 lea ebx, [esi + 0x10]
004db254 add esp, 8
004db257 mov ecx, ebx
004db259 mov dword ptr [esp + 0x10], ebx
004db25d call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004db262 mov byte ptr [esp + 0x14], 1
004db267 xor ebp, ebp
004db269 mov ecx, esi
004db26b mov dword ptr [esp + 0x20], ebp
004db26f call 0x4d8f10 ; func_004d8f10
004db274 push 0x10
004db276 push 0x50
004db278 mov dword ptr [esi + 0xc], 0x14
004db27f mov dword ptr [esi + 4], ebp
004db282 call 0x508580 ; ?alignedMalloc@System@G3D@@SAPAXII@Z
004db287 mov ecx, dword ptr [esi + 0xc]
004db28a add ecx, ecx
004db28c add ecx, ecx
004db28e push ecx
004db28f push ebp
004db290 push eax
004db291 mov dword ptr [esi + 8], eax
004db294 call 0x508a30 ; ?memset@System@G3D@@SAXPAXEI@Z
004db299 mov edx, dword ptr [esi + 0x34]
004db29c mov eax, dword ptr [edx + 4]
004db29f lea edi, [esi + 0x1c]
004db2a2 add esp, 0x14
004db2a5 push eax
004db2a6 mov ecx, edi
004db2a8 call 0x4d83e0 ; ?_Erase@?$_Tree@V?$_Tmap_traits@VDecalKey@?$MeshFactory@VPBBMesh@View@RBX@@$03@View@RBX@@V
004db2ad mov eax, dword ptr [edi + 0x18]
004db2b0 mov dword ptr [eax + 4], eax
004db2b3 mov eax, dword ptr [edi + 0x18]
004db2b6 mov dword ptr [edi + 0x1c], ebp
004db2b9 mov dword ptr [eax], eax
004db2bb mov edi, dword ptr [edi + 0x18]
004db2be mov dword ptr [edi + 8], edi
004db2c1 mov ecx, dword ptr [esi + 0x54]
004db2c4 mov edx, dword ptr [ecx + 4]
004db2c7 add esi, 0x3c
004db2ca push edx
004db2cb mov ecx, esi
004db2cd call 0x4d8470 ; ?_Erase@?$_Tree@V?$_Tmap_traits@VTextureKey@?$MeshFactory@VPBBMesh@View@RBX@@$03@View@RBX@
004db2d2 mov eax, dword ptr [esi + 0x18]
004db2d5 mov dword ptr [eax + 4], eax
004db2d8 mov eax, dword ptr [esi + 0x18]
004db2db mov dword ptr [esi + 0x1c], ebp
004db2de mov dword ptr [eax], eax
004db2e0 mov esi, dword ptr [esi + 0x18]
004db2e3 mov ecx, ebx
004db2e5 mov dword ptr [esi + 8], esi
004db2e8 mov dword ptr [esp + 0x20], 0xffffffff
004db2f0 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004db2f5 mov ecx, dword ptr [esp + 0x18]
004db2f9 pop edi
004db2fa pop esi
004db2fb pop ebp
004db2fc pop ebx
004db2fd mov dword ptr fs:[0], ecx
004db304 add esp, 0x14
004db307 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004d8f10: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_004d8f10(void* self, int unusedEdx);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
struct Mutex {
    void lock();
    void unlock();
};

struct Lock {
    Mutex* mutex;
    bool held;

    Lock(Mutex& m) : mutex(&m) {
        mutex->lock();
        held = true;
    }

    ~Lock() {
        if (held)
            mutex->unlock();
    }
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
    unsigned int field0;
    unsigned int size;
    void* buffer;
    unsigned int capacity;
    Mutex mutex;
    unsigned char padding[11];
    TreeA first;
    TreeB second;

    void clear();
};

extern void __cdecl initialize(void (__cdecl*)(), void*);
extern void __cdecl callback();
extern void* __cdecl allocate(unsigned int, unsigned int);
extern void* __cdecl fill(void*, int, unsigned int);

void reset()
{
    initialize(callback, reinterpret_cast<void*>(0x972748));

    State* state = *reinterpret_cast<State**>(0x972730);
    Lock lock(state->mutex);

    state->clear();
    state->capacity = 20;
    state->size = 0;
    state->buffer = allocate(80, 16);
    fill(state->buffer, 0, state->capacity * 4);

    TreeA* first = &state->first;
    first->erase(first->head->parent);
    first->head->parent = first->head;
    first->size = 0;
    first->head->left = first->head;
    first->head->right = first->head;

    TreeB* second = &state->second;
    second->erase(second->head->parent);
    second->head->parent = second->head;
    second->size = 0;
    second->head->left = second->head;
    second->head->right = second->head;
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
redefined classes that already exist in the native headers: GuidRegistryMutex, System. Never define these yourself: #include the real header instead ("util/GuidRegistry.h", "SoundChannel/SoundChannel.h") and use its members; for an unknown member use the real class plus an `// INFERRED:` offset access through a char* cast.
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: layout reconstructed from the disassembly offsets; types are local.

extern "C" int __fastcall fn_004d8f10(void* self, int unusedEdx);
extern "C" void fn_004d9870();

namespace RBX {
class GuidRegistryMutex {
public:
    void lock();
    void unlock();
};
}

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int n);
};
}

namespace boost {
void __cdecl call_once(void (__cdecl* f)(), long& flag);
}

struct Local_004db220_Node {
    Local_004db220_Node* left;
    Local_004db220_Node* parent;
    Local_004db220_Node* right;
};

struct Local_004db220_TreeA {
    unsigned char data[24];
    Local_004db220_Node* head;
    unsigned int size;
    void _Erase(Local_004db220_Node*);
};

struct Local_004db220_TreeB {
    unsigned char data[24];
    Local_004db220_Node* head;
    unsigned int size;
    void _Erase(Local_004db220_Node*);
};

struct Local_004db220_State {
    unsigned int field0;
    unsigned int size;
    void* buffer;
    unsigned int capacity;
    RBX::GuidRegistryMutex mutex;
    unsigned char padding[11];
    Local_004db220_TreeA first;
    Local_004db220_TreeB second;
};

struct Local_004db220_Lock {
    RBX::GuidRegistryMutex* m;
    bool held;
    Local_004db220_Lock(RBX::GuidRegistryMutex& mm) : m(&mm) {
        m->lock();
        held = true;
    }
    ~Local_004db220_Lock() {
        if (held)
            m->unlock();
    }
};

extern long g_00972748;
extern Local_004db220_State* g_00972730;

extern "C" void fn_004db220()
{
    boost::call_once(fn_004d9870, g_00972748);

    Local_004db220_State* state = g_00972730;
    Local_004db220_Lock lock(state->mutex);

    fn_004d8f10(state, 0);
    state->capacity = 20;
    state->size = 0;
    state->buffer = G3D::System::alignedMalloc(80, 16);
    G3D::System::memset(state->buffer, 0, state->capacity * 4);

    Local_004db220_TreeA* first = &state->first;
    first->_Erase(first->head->parent);
    first->head->parent = first->head;
    first->size = 0;
    first->head->left = first->head;
    first->head->right = first->head;

    Local_004db220_TreeB* second = &state->second;
    second->_Erase(second->head->parent);
    second->head->parent = second->head;
    second->size = 0;
    second->head->left = second->head;
    second->head->right = second->head;
}

```
Fix and answer with the full corrected file in one cpp fenced block.