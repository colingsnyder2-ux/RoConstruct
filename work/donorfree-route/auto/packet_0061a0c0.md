You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0061a0c0 at 0x0061a0c0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0061a0c0 push 0x97bf54
0061a0c5 push 0x61a080
0061a0ca call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
0061a0cf add esp, 8
0061a0d2 push 0x97bf3c
0061a0d7 call dword ptr [0x8022d4] ; KERNEL32!EnterCriticalSection
0061a0dd mov eax, dword ptr [0x95af6c]
0061a0e2 cmp eax, -1
0061a0e5 je 0x61a0f8
0061a0e7 push eax
0061a0e8 call dword ptr [0x8022a0] ; KERNEL32!TlsFree
0061a0ee mov dword ptr [0x95af6c], 0xffffffff
0061a0f8 push 0x97bf3c
0061a0fd call dword ptr [0x8021f4] ; KERNEL32!LeaveCriticalSection
0061a103 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
extern "C" void __cdecl ensure_initialized(void (__cdecl *)(), void *);

extern "C" {
    extern void (__stdcall *EnterCriticalSection)(void *);
    extern void (__stdcall *LeaveCriticalSection)(void *);
    extern int (__stdcall *TlsFree)(unsigned long);
}

extern unsigned long tls_index;
extern char critical_section;
extern char initialization_flag;

void cleanup()
{
    ensure_initialized((void (__cdecl *)())0x0061a080,
                       &initialization_flag);

    EnterCriticalSection(&critical_section);

    unsigned long index = tls_index;
    if (index != 0xffffffffUL) {
        TlsFree(index);
        tls_index = 0xffffffffUL;
    }

    LeaveCriticalSection(&critical_section);
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

