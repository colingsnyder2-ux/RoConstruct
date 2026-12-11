You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005ab090 at 0x005ab090   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ab090 mov eax, dword ptr fs:[0]
005ab096 push -1
005ab098 push 0x7c6188
005ab09d push eax
005ab09e mov dword ptr fs:[0], esp
005ab0a5 sub esp, 0xc
005ab0a8 push esi
005ab0a9 mov esi, dword ptr [esp + 0x20]
005ab0ad test esi, esi
005ab0af je 0x5ab0dd
005ab0b1 mov ecx, dword ptr [esi]
005ab0b3 test ecx, ecx
005ab0b5 je 0x5ab0c0
005ab0b7 mov eax, dword ptr [ecx]
005ab0b9 mov edx, dword ptr [eax + 4]
005ab0bc call edx
005ab0be jmp 0x5ab0c5
005ab0c0 mov eax, 0x929614
005ab0c5 push 0x92c2d0
005ab0ca mov ecx, eax
005ab0cc call dword ptr [0x802878] ; MSVCR90!??8type_info@@QBE_NABV0@@Z
005ab0d2 test al, al
005ab0d4 je 0x5ab0dd
005ab0d6 mov eax, dword ptr [esi]
005ab0d8 add eax, 4
005ab0db jne 0x5ab106
005ab0dd push 0x80ba34 ; 'bad cast'
005ab0e2 lea ecx, [esp + 8]
005ab0e6 call dword ptr [0x802864] ; MSVCR90!??0bad_cast@std@@QAE@PBD@Z
005ab0ec mov dword ptr [esp + 4], 0x80ba2c
005ab0f4 lea eax, [esp + 4]
005ab0f8 push eax
005ab0f9 mov dword ptr [esp + 0x1c], 0
005ab101 call 0x40a3f0 ; ??$throw_exception@Vbad_any_cast@boost@@@boost@@YAXABVbad_any_cast@0@@Z
005ab106 mov ecx, dword ptr [esp + 0x10]
005ab10a pop esi
005ab10b mov dword ptr fs:[0], ecx
005ab112 add esp, 0x18
005ab115 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
struct TypeInfo;

struct Placeholder
{
    virtual ~Placeholder();
    virtual const TypeInfo& type() const;
};

struct Any
{
    Placeholder* content;
};

struct BadCast
{
    unsigned long words[3];
    BadCast();
    ~BadCast();
};

extern bool (__thiscall *type_equal)(const TypeInfo*, const TypeInfo&);
extern void (__thiscall *construct_bad_cast)(void*, const char*);
__declspec(noreturn) void __cdecl raise_bad_cast(const void*);

__forceinline BadCast::BadCast()
{
    construct_bad_cast(this, reinterpret_cast<const char*>(0x0080BA34UL));
    words[0] = 0x0080BA2CUL;
}

void* __cdecl any_cast(Any* value)
{
    void* result = 0;

    if (value)
    {
        const TypeInfo* type = value->content
            ? &value->content->type()
            : reinterpret_cast<const TypeInfo*>(0x00929614UL);

        if (type_equal(type, *reinterpret_cast<const TypeInfo*>(0x00929644UL)))
            result = reinterpret_cast<char*>(value->content) + 4;
    }

    if (!result)
    {
        BadCast error;
        raise_bad_cast(&error);
    }

    return result;
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

