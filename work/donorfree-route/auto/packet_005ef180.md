You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005ef180 at 0x005ef180   (demangled: ?)
Target ABI from its own code: __thiscall, 1 stack argument dword(s) (ret 4). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ef180 push esi
005ef181 push edi
005ef182 push 0x97b120
005ef187 push 0x5ed690
005ef18c mov edi, ecx
005ef18e call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
005ef193 call 0x5ed630 ; ?axes@Shape@G3D@@UAEAAVCoordinateFrame@2@XZ
005ef198 push 8
005ef19a mov dword ptr [edi], eax
005ef19c lea esi, [edi + 4]
005ef19f call 0x6a0920 ; func_006a0920
005ef1a4 add esp, 0xc
005ef1a7 test eax, eax
005ef1a9 je 0x5ef1bc
005ef1ab mov ecx, dword ptr [esp + 0xc]
005ef1af mov dword ptr [eax], 0x83fcf4
005ef1b5 mov edx, dword ptr [ecx]
005ef1b7 mov dword ptr [eax + 4], edx
005ef1ba jmp 0x5ef1be
005ef1bc xor eax, eax
005ef1be lea edx, [esp + 0xc]
005ef1c2 mov ecx, eax
005ef1c4 cmp edx, esi
005ef1c6 je 0x5ef1cc
005ef1c8 mov ecx, dword ptr [esi]
005ef1ca mov dword ptr [esi], eax
005ef1cc test ecx, ecx
005ef1ce je 0x5ef1d8
005ef1d0 mov eax, dword ptr [ecx]
005ef1d2 mov edx, dword ptr [eax]
005ef1d4 push 1
005ef1d6 call edx
005ef1d8 mov eax, edi
005ef1da pop edi
005ef1db pop esi
005ef1dc ret 4
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
struct Holder
{
    virtual void __thiscall destroy(unsigned int);
};

extern "C" void __cdecl sub_557330(int, int);
extern "C" int* __cdecl sub_5ED630();
extern "C" int* __cdecl sub_6A0920(int);
extern int holderVtable[];

struct PointerSlot
{
    int* value;
    void assign(int*& source);
};

struct SurfaceDescriptor
{
    int* field0;
    PointerSlot field4;
    SurfaceDescriptor(int*);
};

__forceinline void PointerSlot::assign(int*& source)
{
    int* mem = sub_6A0920(8);
    if (mem)
    {
        mem[0] = (int)holderVtable;
        mem[1] = *source;
    }
    else
    {
        mem = 0;
    }

    int* old = mem;
    if (&source != &value)
    {
        old = value;
        value = mem;
    }

    if (old)
        ((Holder*)old)->destroy(1);
}

SurfaceDescriptor::SurfaceDescriptor(int* p)
{
    sub_557330(0x5ed690, 0x97b120);
    field0 = sub_5ED630();
    field4.assign(p);
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
hardcoded exe addresses 0x5ed690 0x97b120: these addresses mean nothing in the relinked exe. Use the real symbol (e.g. GUID_SysMouse, c_dfDIKeyboard, IID_*, a class vtable, a string literal) or declare `extern "C" <type> g_<8hex>;` for an unknown global.
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
struct Fn005ef180Holder
{
    virtual void __thiscall destroy(unsigned int);
};

extern "C" void __cdecl fn_00557330(int, int);
extern "C" int* __cdecl fn_005ed630();
extern "C" int fn_006a0920(int a1);
// INFERRED: vtable at 0x83fcf4
extern int g_0083fcf4[];

struct Fn005ef180Slot
{
    int* value;
    void assign(int*& source);
};

struct Fn005ef180Obj
{
    int* field0;
    Fn005ef180Slot field4;
    Fn005ef180Obj(int*& p);
};

__forceinline void Fn005ef180Slot::assign(int*& source)
{
    int* mem = (int*)fn_006a0920(8);
    if (mem)
    {
        mem[0] = (int)g_0083fcf4;
        mem[1] = *source;
    }
    else
    {
        mem = 0;
    }

    int* old = mem;
    if (&source != &value)
    {
        old = value;
        value = mem;
    }

    if (old)
        ((Fn005ef180Holder*)old)->destroy(1);
}

Fn005ef180Obj::Fn005ef180Obj(int*& p)
{
    fn_00557330(0x5ed690, 0x97b120);
    field0 = fn_005ed630();
    field4.assign(p);
}

extern "C" Fn005ef180Obj* __fastcall fn_005ef180(Fn005ef180Obj* self, int unusedEdx, int*& p)
{
    // INFERRED: constructor body
    new (self) Fn005ef180Obj(p);
    return self;
}

```
Fix and answer with the full corrected file in one cpp fenced block.