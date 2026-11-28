You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ea380 at 0x004ea380   (demangled: ?)
Target ABI from its own code: __thiscall, 3 stack argument dword(s) (ret 12). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ea380 sub esp, 8
004ea383 mov eax, dword ptr [esp + 0xc]
004ea387 push esi
004ea388 mov esi, ecx
004ea38a mov ecx, dword ptr [esp + 0x14]
004ea38e lea edx, [esp + 4]
004ea392 push edx
004ea393 mov dword ptr [esp + 8], eax
004ea397 mov dword ptr [esp + 0xc], ecx
004ea39b mov dword ptr [esi], 0
004ea3a1 call 0x60a2f0 ; ?convertToValue@?$StringConverter@VCoordinateFrame@G3D@@@RBX@@SA_NABV?$basic_string@DU?$ch
004ea3a6 add esp, 4
004ea3a9 test al, al
004ea3ab jne 0x4ea3d0
004ea3ad lea eax, [esi + 8]
004ea3b0 test eax, eax
004ea3b2 je 0x4ea3c1
004ea3b4 mov ecx, dword ptr [esp + 4]
004ea3b8 mov edx, dword ptr [esp + 8]
004ea3bc mov dword ptr [eax], ecx
004ea3be mov dword ptr [eax + 4], edx
004ea3c1 mov dword ptr [esi], 0x826f7c ; '@sN'
004ea3c7 mov eax, esi
004ea3c9 pop esi
004ea3ca add esp, 8
004ea3cd ret 0xc
004ea3d0 mov dword ptr [esi], 0
004ea3d6 mov eax, esi
004ea3d8 pop esi
004ea3d9 add esp, 8
004ea3dc ret 0xc
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by tester
struct Texture {
    int f(int, int, int);
};

extern "C" bool __cdecl func_0060a2f0(int*);

int Texture::f(int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)this = 0;
    if (!func_0060a2f0(local)) {
        int* p = (int*)((char*)this + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)this = 0x826f7c;
        return (int)this;
    }
    *(int*)this = 0;
    return (int)this;
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

