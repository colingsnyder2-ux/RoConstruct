You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004eec50 at 0x004eec50   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004eec50 push -1
004eec52 push 0x7cac03
004eec57 mov eax, dword ptr fs:[0]
004eec5d push eax
004eec5e mov dword ptr fs:[0], esp
004eec65 sub esp, 0x28
004eec68 push ebx
004eec69 push ebp
004eec6a push esi
004eec6b push edi
004eec6c push 0x972740
004eec71 push 0x4d97b0
004eec76 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004eec7b mov esi, dword ptr [0x972728]
004eec81 lea ebp, [esi + 0x10]
004eec84 add esp, 8
004eec87 mov ecx, ebp
004eec89 mov dword ptr [esp + 0x18], ebp
004eec8d call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004eec92 mov byte ptr [esp + 0x1c], 1
004eec97 mov edi, dword ptr [esp + 0x48]
004eec9b fld dword ptr [edi]
004eec9d mov eax, dword ptr [esp + 0x4c]
004eeca1 fstp dword ptr [esp + 0x28]
004eeca5 lea ecx, [esp + 0x28]
004eeca9 fld dword ptr [edi + 4]
004eecac push ecx
004eecad fstp dword ptr [esp + 0x30]
004eecb1 lea edx, [esp + 0x14]
004eecb5 fld dword ptr [edi + 8]
004eecb8 add esi, 0x1c
004eecbb push edx
004eecbc fstp dword ptr [esp + 0x38]
004eecc0 mov ecx, esi
004eecc2 mov dword ptr [esp + 0x48], 0
004eecca mov dword ptr [esp + 0x3c], eax
004eecce call 0x4e8690 ; func_004e8690
004eecd3 mov eax, dword ptr [esi + 0x18]
004eecd6 mov ebx, dword ptr [esp + 0x10]
004eecda mov dword ptr [esp + 0x24], eax
004eecde mov eax, dword ptr [esi]
004eece0 test ebx, ebx
004eece2 je 0x4eece8
004eece4 cmp ebx, eax
004eece6 je 0x4eecee
004eece8 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004eecee mov ecx, dword ptr [esp + 0x14]
004eecf2 cmp ecx, dword ptr [esp + 0x24]
004eecf6 jne 0x4eed62
004eecf8 push 0x8c
004eecfd call 0x6a0920 ; func_006a0920
004eed02 add esp, 4
004eed05 mov dword ptr [esp + 0x10], eax
004eed09 mov byte ptr [esp + 0x40], 1
004eed0e test eax, eax
004eed10 je 0x4eed23
004eed12 mov edx, dword ptr [esp + 0x4c]
004eed16 push edx
004eed17 push edi
004eed18 mov ecx, eax
004eed1a call 0x4fd110 ; func_004fd110
004eed1f mov edi, eax
004eed21 jmp 0x4eed25
004eed23 xor edi, edi
004eed25 lea eax, [esp + 0x28]
004eed29 push eax
004eed2a mov ecx, esi
004eed2c mov byte ptr [esp + 0x44], 0
004eed31 call 0x4ea140 ; func_004ea140
004eed36 push edi
004eed37 mov ecx, eax
004eed39 call 0x598fa0 ; ?setPointer@?$ReferenceCountedPointer@VTexture@G3D@@@G3D@@AAEXPAVTexture@2@@Z
004eed3e mov ecx, ebp
004eed40 mov dword ptr [esp + 0x40], 0xffffffff
004eed48 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004eed4d mov eax, edi
004eed4f pop edi
004eed50 pop esi
004eed51 pop ebp
004eed52 pop ebx
004eed53 mov ecx, dword ptr [esp + 0x28]
004eed57 mov dword ptr fs:[0], ecx
004eed5e add esp, 0x34
004eed61 ret
004eed62 test ebx, ebx
004eed64 jne 0x4eeda6
004eed66 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004eed6c mov ecx, dword ptr [esp + 0x14]
004eed70 cmp ecx, dword ptr [ebx + 0x18]
004eed73 jne 0x4eed7b
004eed75 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004eed7b mov edx, dword ptr [esp + 0x14]
004eed7f mov esi, dword ptr [edx + 0x1c]
004eed82 mov ecx, ebp
004eed84 mov dword ptr [esp + 0x40], 0xffffffff
004eed8c call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004eed91 mov ecx, dword ptr [esp + 0x38]
004eed95 pop edi
004eed96 mov eax, esi
004eed98 pop esi
004eed99 pop ebp
004eed9a pop ebx
004eed9b mov dword ptr fs:[0], ecx
004eeda2 add esp, 0x34
004eeda5 ret
004eeda6 mov ebx, dword ptr [ebx]
004eeda8 jmp 0x4eed6c
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e8690: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
fn_006a0920: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
fn_004ea140: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
0x004fd110: SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId decalFace)   (defined in ViewNewSphereMesh.cpp; headers ViewNew/SphereMesh.h, ViewNew/QuadVolumeFace.h)
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
AutoRecover_004eec50.cpp(38) : error C2143: syntax error : missing ';' before '*'
AutoRecover_004eec50.cpp(38) : error C4430: missing type specifier - int assumed. Note: C++ does not support default-int
AutoRecover_004eec50.cpp(39) : error C4430: missing type specifier - int assumed. Note: C++ does not support default-int
AutoRecover_004eec50.cpp(56) : error C2059: syntax error : ')'
AutoRecover_004eec50.cpp(59) : error C2065: 'mesh' : undeclared identifier
AutoRecover_004eec50.cpp(62) : error C2065: 'mesh' : undeclared identifier
AutoRecover_004eec50.cpp(62) : error C2061: syntax error : identifier 'SphereMesh'
AutoRecover_004eec50.cpp(64) : error C2065: 'mesh' : undeclared identifier
AutoRecover_004eec50.cpp(67) : error C2065: 'mesh' : undeclared identifier
AutoRecover_004eec50.cpp(68) : error C2065: 'mesh' : undeclared identifier
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>
#include "ViewNew/SphereMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace boost {
    void call_once(void (*f)(), long& flag);
}

extern "C" {
    void fn_004d97b0();
    extern long g_flag_00972740;   // INFERRED: boost::once_flag
    extern char* g_inst_00972728;  // INFERRED: singleton registry pointer

    void __fastcall fn_00563090(void* self, int unusedEdx);   // GuidRegistryMutex::lock
    void __fastcall fn_005630e0(void* self, int unusedEdx);   // GuidRegistryMutex::unlock
    int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
    int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
    void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p); // ReferenceCountedPointer::setPointer
    // INFERRED: the call site pushes one arg, uses no ecx and pops with add esp,4: cdecl operator-new-like
    void* fn_006a0920(unsigned int size);
}

namespace {
struct MutexLock {
    void* m;
    explicit MutexLock(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~MutexLock() { fn_005630e0(m, 0); }
};

// INFERRED: cache key = size + face
struct MeshKey {
    float x, y, z;
    int face;
};
}

extern "C" SphereMesh* fn_004eec50(const G3D::Vector3* size, int decalFace)
{
    boost::call_once(fn_004d97b0, g_flag_00972740);
    char* inst = g_inst_00972728;
    MutexLock lock(inst + 0x10);

    MeshKey key;
    key.x = size->x;
    key.y = size->y;
    key.z = size->z;
    key.face = decalFace;

    void* map = inst + 0x1c;
    char* it = 0;
    fn_004e8690(map, 0, (int)&it, (int)&key);
    char* end = *(char**)((char*)map + 0x18);

    if (it != end) {
        return *(SphereMesh**)(it + 0x1c);
    }

    SphereMesh* mesh;
    void* mem = fn_006a0920(0x8c);
    if (mem) {
        mesh = new (mem) SphereMesh(*size, (NormalId)decalFace);
    } else {
        mesh = 0;
    }
    void* slot = (void*)fn_004ea140(map, 0, (int)&key);
    fn_00598fa0(slot, 0, mesh);
    return mesh;
}

```
Fix and answer with the full corrected file in one cpp fenced block.