You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ef150 at 0x004ef150   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ef150 push -1
004ef152 push 0x7cac03
004ef157 mov eax, dword ptr fs:[0]
004ef15d push eax
004ef15e mov dword ptr fs:[0], esp
004ef165 sub esp, 0x28
004ef168 push ebx
004ef169 push ebp
004ef16a push esi
004ef16b push edi
004ef16c push 0x972744
004ef171 push 0x4d9810
004ef176 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004ef17b mov esi, dword ptr [0x97272c]
004ef181 lea ebp, [esi + 0x10]
004ef184 add esp, 8
004ef187 mov ecx, ebp
004ef189 mov dword ptr [esp + 0x18], ebp
004ef18d call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004ef192 mov byte ptr [esp + 0x1c], 1
004ef197 mov edi, dword ptr [esp + 0x48]
004ef19b fld dword ptr [edi]
004ef19d mov eax, dword ptr [esp + 0x4c]
004ef1a1 fstp dword ptr [esp + 0x28]
004ef1a5 lea ecx, [esp + 0x28]
004ef1a9 fld dword ptr [edi + 4]
004ef1ac push ecx
004ef1ad fstp dword ptr [esp + 0x30]
004ef1b1 lea edx, [esp + 0x14]
004ef1b5 fld dword ptr [edi + 8]
004ef1b8 add esi, 0x1c
004ef1bb push edx
004ef1bc fstp dword ptr [esp + 0x38]
004ef1c0 mov ecx, esi
004ef1c2 mov dword ptr [esp + 0x48], 0
004ef1ca mov dword ptr [esp + 0x3c], eax
004ef1ce call 0x4e8690 ; func_004e8690
004ef1d3 mov eax, dword ptr [esi + 0x18]
004ef1d6 mov ebx, dword ptr [esp + 0x10]
004ef1da mov dword ptr [esp + 0x24], eax
004ef1de mov eax, dword ptr [esi]
004ef1e0 test ebx, ebx
004ef1e2 je 0x4ef1e8
004ef1e4 cmp ebx, eax
004ef1e6 je 0x4ef1ee
004ef1e8 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ef1ee mov ecx, dword ptr [esp + 0x14]
004ef1f2 cmp ecx, dword ptr [esp + 0x24]
004ef1f6 jne 0x4ef262
004ef1f8 push 0x8c
004ef1fd call 0x6a0920 ; func_006a0920
004ef202 add esp, 4
004ef205 mov dword ptr [esp + 0x10], eax
004ef209 mov byte ptr [esp + 0x40], 1
004ef20e test eax, eax
004ef210 je 0x4ef223
004ef212 mov edx, dword ptr [esp + 0x4c]
004ef216 push edx
004ef217 push edi
004ef218 mov ecx, eax
004ef21a call 0x4fd800 ; ??0CylinderAlongXMesh@ViewNew@RBX@@QAE@ABVVector3@G3D@@W4NormalId@2@@Z
004ef21f mov edi, eax
004ef221 jmp 0x4ef225
004ef223 xor edi, edi
004ef225 lea eax, [esp + 0x28]
004ef229 push eax
004ef22a mov ecx, esi
004ef22c mov byte ptr [esp + 0x44], 0
004ef231 call 0x4ea140 ; func_004ea140
004ef236 push edi
004ef237 mov ecx, eax
004ef239 call 0x598fa0 ; ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z
004ef23e mov ecx, ebp
004ef240 mov dword ptr [esp + 0x40], 0xffffffff
004ef248 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ef24d mov eax, edi
004ef24f pop edi
004ef250 pop esi
004ef251 pop ebp
004ef252 pop ebx
004ef253 mov ecx, dword ptr [esp + 0x28]
004ef257 mov dword ptr fs:[0], ecx
004ef25e add esp, 0x34
004ef261 ret
004ef262 test ebx, ebx
004ef264 jne 0x4ef2a6
004ef266 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ef26c mov ecx, dword ptr [esp + 0x14]
004ef270 cmp ecx, dword ptr [ebx + 0x18]
004ef273 jne 0x4ef27b
004ef275 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ef27b mov edx, dword ptr [esp + 0x14]
004ef27f mov esi, dword ptr [edx + 0x1c]
004ef282 mov ecx, ebp
004ef284 mov dword ptr [esp + 0x40], 0xffffffff
004ef28c call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ef291 mov ecx, dword ptr [esp + 0x38]
004ef295 pop edi
004ef296 mov eax, esi
004ef298 pop esi
004ef299 pop ebp
004ef29a pop ebx
004ef29b mov dword ptr fs:[0], ecx
004ef2a2 add esp, 0x34
004ef2a5 ret
004ef2a6 mov ebx, dword ptr [ebx]
004ef2a8 jmp 0x4ef26c
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e8690: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
fn_006a0920: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
fn_004ea140: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from openrbx-client-dll roc_meshfac_c11e8ada3ae173a3.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by user
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
// roc-lib: openrbx-client-dll roc_meshfac_c11e8ada3ae173a3.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_004ef150.cpp(75) : error C3861: '_invalid_parameter_noinfo': identifier not found
AutoRecover_004ef150.cpp(86) : error C3861: '_invalid_parameter_noinfo': identifier not found
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: types are reconstructed from the disassembly alone, with no real headers.
// Original is a cached mesh factory (std::map keyed on size + NormalId, guarded by a mutex).
#include <stdlib.h>

extern "C" void fn_004d9810();
extern "C" void __cdecl fn_00557330(void (*fn)(), long* flag);
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
extern "C" void* __cdecl fn_006a0920(unsigned int size);
extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
extern "C" void* __fastcall fn_004fd800(void* self, int unusedEdx, const void* size, int normalId);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);

extern "C" long g_00972744;
extern "C" char* g_0097272c;

struct Local_004ef150Key {
    float x, y, z;
    int normalId;
};

struct Local_004ef150Node;

struct Local_004ef150Iter {
    Local_004ef150Node* owner;
    Local_004ef150Node* node;
};

struct Local_004ef150Node {
    Local_004ef150Node* next;
    int pad[5];
    Local_004ef150Node* unused18;
    void* value;
};

struct Local_004ef150Lock {
    void* m;
    explicit Local_004ef150Lock(void* p) : m(p) { fn_00563090(p, 0); }
    ~Local_004ef150Lock() { fn_005630e0(m, 0); }
};

struct Local_004ef150Mesh {
    char data[0x8c];
    static void* operator new(size_t n) { return fn_006a0920((unsigned int)n); }
    static void operator delete(void*) {}
    Local_004ef150Mesh(const float* size, int normalId) {
        fn_004fd800(this, 0, size, normalId);
    }
};

extern "C" void* __cdecl fn_004ef150(const float* size, int normalId)
{
    fn_00557330(fn_004d9810, &g_00972744);
    char* reg = g_0097272c;
    Local_004ef150Lock lock(reg + 0x10);
    char* map = reg + 0x1c;

    Local_004ef150Key key;
    key.x = size[0];
    key.y = size[1];
    key.z = size[2];
    key.normalId = normalId;

    Local_004ef150Iter it;
    it.owner = 0;
    it.node = 0;
    fn_004e8690(map, 0, (int)&it, (int)&key);
    Local_004ef150Node* endNode = *(Local_004ef150Node**)map;
    Local_004ef150Node* endMark = *(Local_004ef150Node**)(map + 0x18);
    if (it.owner && it.owner != endNode)
        _invalid_parameter_noinfo();

    if (it.node == endMark) {
        Local_004ef150Mesh* mesh = new Local_004ef150Mesh(size, normalId);
        int slot = fn_004ea140(map, 0, (int)&key);
        fn_00598fa0((void*)slot, 0, mesh);
        return mesh;
    }
    if (!it.owner)
        it.owner = *(Local_004ef150Node**)0; // INFERRED: debug-iterator deref of null owner
    if (it.node == (Local_004ef150Node*)it.owner->unused18)
        _invalid_parameter_noinfo();
    return it.node->value;
}

```
Fix and answer with the full corrected file in one cpp fenced block.