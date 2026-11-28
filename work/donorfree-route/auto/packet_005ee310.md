You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005ee310 at 0x005ee310   (demangled: ?)
Target ABI from its own code: __stdcall, 1 argument dword(s) (ret 4)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ee310 mov ecx, dword ptr [ecx + 0x1c]
005ee313 mov eax, dword ptr [ecx]
005ee315 mov edx, dword ptr [esp + 4]
005ee319 mov eax, dword ptr [eax + 8]
005ee31c push esi
005ee31d push edi
005ee31e push edx
005ee31f call eax
005ee321 push 0x97b120
005ee326 push 0x5ed690
005ee32b mov edi, eax
005ee32d call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
005ee332 add esp, 8
005ee335 call 0x5ed630 ; ?axes@Shape@G3D@@UAEAAVCoordinateFrame@2@XZ
005ee33a mov esi, eax
005ee33c mov ecx, dword ptr [esi + 0xe0]
005ee342 sub ecx, dword ptr [esi + 0xdc]
005ee348 sar ecx, 2
005ee34b cmp edi, ecx
005ee34d jae 0x5ee376
005ee34f mov edx, dword ptr [esi + 0xe0]
005ee355 sub edx, dword ptr [esi + 0xdc]
005ee35b sar edx, 2
005ee35e cmp edi, edx
005ee360 jb 0x5ee368
005ee362 call dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
005ee368 mov eax, dword ptr [esi + 0xdc]
005ee36e mov eax, dword ptr [eax + edi*4]
005ee371 pop edi
005ee372 pop esi
005ee373 ret 4
005ee376 pop edi
005ee377 or eax, 0xffffffff
005ee37a pop esi
005ee37b ret 4
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
struct ValueSource {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned int get(void*);
};

struct EnumTable {
    char padding[0xdc];
    int* begin;
    int* volatile end;
};

extern void __cdecl initializeOnce(void (__cdecl*)(), int*);
extern EnumTable* __cdecl getTable();
extern "C" void (__cdecl* _invalid_parameter_noinfo)();

struct Descriptor {
    char padding[0x1c];
    ValueSource* source;
    int lookup(void*);
};

int Descriptor::lookup(void* object)
{
    unsigned int index = source->get(object);
    initializeOnce(
        reinterpret_cast<void (__cdecl*)()>(0x5ed690),
        reinterpret_cast<int*>(0x97b120));
    EnumTable* table = getTable();

    if (index < static_cast<unsigned int>(table->end - table->begin)) {
        if (index >= static_cast<unsigned int>(table->end - table->begin))
            _invalid_parameter_noinfo();
        return table->begin[index];
    }

    return -1;
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
ABI mismatch: the definition is __fastcall with 3 parameter(s), but the original is __stdcall, 1 argument dword(s) (ret 4)
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: target is a thiscall member (this in ecx, ret 4); modeled as a __fastcall free function with a dummy edx argument.

struct Local_005ee310_Source {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned int get(void*);
};

struct Local_005ee310_Table {
    char padding[0xdc];
    int* begin;
    int* volatile end;
};

struct Local_005ee310_Self {
    char padding[0x1c];
    Local_005ee310_Source* source;
};

extern "C" void __cdecl fn_00557330(void (__cdecl*)(), int*);
extern "C" Local_005ee310_Table* __cdecl fn_005ed630();
extern "C" void (__cdecl* _invalid_parameter_noinfo)();

extern "C" int __fastcall fn_005ee310(Local_005ee310_Self* self, int unusedEdx, void* object)
{
    unsigned int index = self->source->get(object);
    fn_00557330(
        reinterpret_cast<void (__cdecl*)()>(0x5ed690),
        reinterpret_cast<int*>(0x97b120));
    Local_005ee310_Table* table = fn_005ed630();

    if (index < static_cast<unsigned int>(table->end - table->begin)) {
        if (index >= static_cast<unsigned int>(table->end - table->begin))
            _invalid_parameter_noinfo();
        return table->begin[index];
    }

    return -1;
}

```
Fix and answer with the full corrected file in one cpp fenced block.