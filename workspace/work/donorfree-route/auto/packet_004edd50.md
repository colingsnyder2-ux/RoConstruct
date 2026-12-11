You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004edd50 at 0x004edd50   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004edd50 push -1
004edd52 push 0x7cac03
004edd57 mov eax, dword ptr fs:[0]
004edd5d push eax
004edd5e mov dword ptr fs:[0], esp
004edd65 sub esp, 0x28
004edd68 push ebx
004edd69 push ebp
004edd6a push esi
004edd6b push edi
004edd6c push 0x97273c
004edd71 push 0x4d9750
004edd76 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004edd7b mov esi, dword ptr [0x972724]
004edd81 lea ebp, [esi + 0x10]
004edd84 add esp, 8
004edd87 mov ecx, ebp
004edd89 mov dword ptr [esp + 0x18], ebp
004edd8d call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004edd92 mov byte ptr [esp + 0x1c], 1
004edd97 mov edi, dword ptr [esp + 0x48]
004edd9b fld dword ptr [edi]
004edd9d mov eax, dword ptr [esp + 0x4c]
004edda1 fstp dword ptr [esp + 0x28]
004edda5 lea ecx, [esp + 0x28]
004edda9 fld dword ptr [edi + 4]
004eddac push ecx
004eddad fstp dword ptr [esp + 0x30]
004eddb1 lea edx, [esp + 0x14]
004eddb5 fld dword ptr [edi + 8]
004eddb8 add esi, 0x1c
004eddbb push edx
004eddbc fstp dword ptr [esp + 0x38]
004eddc0 mov ecx, esi
004eddc2 mov dword ptr [esp + 0x48], 0
004eddca mov dword ptr [esp + 0x3c], eax
004eddce call 0x4e8690 ; func_004e8690
004eddd3 mov eax, dword ptr [esi + 0x18]
004eddd6 mov ebx, dword ptr [esp + 0x10]
004eddda mov dword ptr [esp + 0x24], eax
004eddde mov eax, dword ptr [esi]
004edde0 test ebx, ebx
004edde2 je 0x4edde8
004edde4 cmp ebx, eax
004edde6 je 0x4eddee
004edde8 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004eddee mov ecx, dword ptr [esp + 0x14]
004eddf2 cmp ecx, dword ptr [esp + 0x24]
004eddf6 jne 0x4ede62
004eddf8 push 0x8c
004eddfd call 0x6a0920 ; func_006a0920
004ede02 add esp, 4
004ede05 mov dword ptr [esp + 0x10], eax
004ede09 mov byte ptr [esp + 0x40], 1
004ede0e test eax, eax
004ede10 je 0x4ede23
004ede12 mov edx, dword ptr [esp + 0x4c]
004ede16 push edx
004ede17 push edi
004ede18 mov ecx, eax
004ede1a call 0x4f49d0 ; ??0PBBMesh@ViewNew@RBX@@QAE@ABVVector3@G3D@@W4NormalId@2@@Z
004ede1f mov edi, eax
004ede21 jmp 0x4ede25
004ede23 xor edi, edi
004ede25 lea eax, [esp + 0x28]
004ede29 push eax
004ede2a mov ecx, esi
004ede2c mov byte ptr [esp + 0x44], 0
004ede31 call 0x4ea140 ; func_004ea140
004ede36 push edi
004ede37 mov ecx, eax
004ede39 call 0x598fa0 ; ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z
004ede3e mov ecx, ebp
004ede40 mov dword ptr [esp + 0x40], 0xffffffff
004ede48 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ede4d mov eax, edi
004ede4f pop edi
004ede50 pop esi
004ede51 pop ebp
004ede52 pop ebx
004ede53 mov ecx, dword ptr [esp + 0x28]
004ede57 mov dword ptr fs:[0], ecx
004ede5e add esp, 0x34
004ede61 ret
004ede62 test ebx, ebx
004ede64 jne 0x4edea6
004ede66 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ede6c mov ecx, dword ptr [esp + 0x14]
004ede70 cmp ecx, dword ptr [ebx + 0x18]
004ede73 jne 0x4ede7b
004ede75 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ede7b mov edx, dword ptr [esp + 0x14]
004ede7f mov esi, dword ptr [edx + 0x1c]
004ede82 mov ecx, ebp
004ede84 mov dword ptr [esp + 0x40], 0xffffffff
004ede8c call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ede91 mov ecx, dword ptr [esp + 0x38]
004ede95 pop edi
004ede96 mov eax, esi
004ede98 pop esi
004ede99 pop ebp
004ede9a pop ebx
004ede9b mov dword ptr fs:[0], ecx
004edea2 add esp, 0x34
004edea5 ret
004edea6 mov ebx, dword ptr [ebx]
004edea8 jmp 0x4ede6c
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


## Your previous draft compiled but is only 63.1% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 004edd50 346 bytes unit=RBX::ViewNew::Texture
candidate ??0Local_004edd50_Lock@@QAE@PAX@Z 22 bytes: first divergence at insn 0 (004edd50)
--- target
+++ candidate
@@ -1,107 +1,9 @@
-push -1
-push 0
-mov eax, dword ptr fs:[0]
-push eax
-mov dword ptr fs:[0], esp
-sub esp, 0x28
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
-lea ebp, [esi + 0x10]
-add esp, 8
-mov ecx, ebp
-mov dword ptr [esp + 0x18], ebp
-call <out>
-mov byte ptr [esp + 0x1c], 1
-mov edi, dword ptr [esp + 0x48]
-fld dword ptr [edi]
-mov eax, dword ptr [esp + 0x4c]
-fstp dword ptr [esp + 0x28]
-lea ecx, [esp + 0x28]
-fld dword ptr [edi + 4]
-push ecx
-fstp dword ptr [esp + 0x30]
-lea edx, [esp + 0x14]
-fld dword ptr [edi + 8]
-add esi, 0x1c
-push edx
-fstp dword ptr [esp + 0x38]
-mov ecx, esi
-mov dword ptr [esp + 0x48], 0
-mov dword ptr [esp + 0x3c], eax
-call <out>
-mov eax, dword ptr [esi + 0x18]
-mov ebx, dword ptr [esp + 0x10]
-mov dword ptr [esp + 0x24], eax
-mov eax, dword ptr [esi]
-test ebx, ebx
-je 0x4edde8
-cmp ebx, eax
-je 0x4eddee
-call dword ptr [0]
-mov ecx, dword ptr [esp + 0x14]
-cmp ecx, dword ptr [esp + 0x24]
-jne 0x4ede62
-push 0x8c
-call <out>
-add esp, 4
-mov dword ptr [esp + 0x10], eax
-mov byte ptr [esp + 0x40], 1
-test eax, eax
-je 0x4ede23
-mov edx, dword ptr [esp + 0x4c]
-push edx
-push edi
-mov ecx, eax
-call <out>
-mov edi, eax
-jmp 0x4ede25
-xor edi, edi
-lea eax, [esp + 0x28]
-push eax
-mov ecx, esi
-mov byte ptr [esp + 0x44], 0
-call <out>
-push edi
-mov ecx, eax
-call <out>
-mov ecx, ebp
-mov dword ptr [esp + 0x40], 0xffffffff
-call <out>
-mov eax, edi
-pop edi
-pop esi
-pop ebp
-pop ebx
-mov ecx, dword ptr [esp + 0x28]
-mov dword ptr fs:[0], ecx
-add esp, 0x34
-ret 
-test ebx, ebx
-jne 0x4edea6
-call dword ptr [0]
-mov ecx, dword ptr [esp + 0x14]
-cmp ecx, dword ptr [ebx + 0x18]
-jne 0x4ede7b
-call dword ptr [0]
-mov edx, dword ptr [esp + 0x14]
-mov esi, dword ptr [edx + 0x1c]
-mov ecx, ebp
-mov dword ptr [esp + 0x40], 0xffffffff
-call <out>
-mov ecx, dword ptr [esp + 0x38]
-pop edi
 mov eax, esi
 pop esi
-pop ebp
-pop ebx
-mov dword ptr fs:[0], ecx
-add esp, 0x34
-ret 
-mov ebx, dword ptr [ebx]
-jmp 0x4ede6c
+ret 4

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>
#include <crtdefs.h>
#include <stddef.h>

// INFERRED: all callees are declared as extern "C" fn_ helpers; the object layouts
// are guessed from the disassembly offsets (singleton + 0x10 = mutex, singleton + 0x1c = map).
// INFERRED: the EH frame comes from a scoped lock guard and a new-expression with a constructor.

extern "C" void __cdecl fn_00557330(void (*init)(), long* flag);
extern "C" void __cdecl fn_004d9750();
extern "C" void __fastcall fn_00563090(void* mutex, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* mutex, int unusedEdx);
extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
extern "C" void* __cdecl fn_006a0920(unsigned size);
extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
extern "C" void* __fastcall fn_004f49d0(void* self, int unusedEdx, const float* v, int normalId);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
extern "C" void __cdecl _invalid_parameter_noinfo();

extern char* g_00972724;
extern long g_0097273c;

struct Local_004edd50_Lock
{
    void* m;
    explicit Local_004edd50_Lock(void* mutex) : m(mutex) { fn_00563090(m, 0); }
    ~Local_004edd50_Lock() { fn_005630e0(m, 0); }
};

struct Local_004edd50_Mesh
{
    static void* operator new(size_t n) { return fn_006a0920((unsigned)n); }
    static void operator delete(void*) {}
    Local_004edd50_Mesh(const float* v, int normalId)
    {
        fn_004f49d0(this, 0, v, normalId);
    }
};

extern "C" void* __cdecl fn_004edd50(const float* v, int normalId)
{
    fn_00557330(fn_004d9750, &g_0097273c);

    char* base = g_00972724;
    char* map = base + 0x1c;

    Local_004edd50_Lock lock(base + 0x10);

    float key[4];
    key[0] = v[0];
    key[1] = v[1];
    key[2] = v[2];
    *(int*)&key[3] = normalId;

    char* range[2];
    fn_004e8690(map, 0, (int)range, (int)key);

    char* endNode = *(char**)(map + 0x18);
    char* first = range[0];
    if (first == 0 || first != *(char**)map)
        _invalid_parameter_noinfo();

    if (range[1] == endNode)
    {
        Local_004edd50_Mesh* mesh = new Local_004edd50_Mesh(v, normalId);
        int ref = fn_004ea140(map, 0, (int)key);
        fn_00598fa0((void*)ref, 0, mesh);
        return mesh;
    }

    if (first == 0)
        first = *(char**)first;
    if (range[1] == *(char**)(first + 0x18))
        _invalid_parameter_noinfo();

    return *(void**)(range[1] + 0x1c);
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.