You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0044bee0 at 0x0044bee0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0044bee0 push -1
0044bee2 push 0x7c7608
0044bee7 mov eax, dword ptr fs:[0]
0044beed push eax
0044beee mov dword ptr fs:[0], esp
0044bef5 sub esp, 0x18
0044bef8 push esi
0044bef9 mov ecx, 0x974aa0
0044befe mov dword ptr [esp + 0xc], 0x974aa0
0044bf06 call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
0044bf0b mov byte ptr [esp + 0x10], 1
0044bf10 cmp dword ptr [0x96dd10], 0
0044bf17 mov dword ptr [esp + 0x24], 0
0044bf1f jne 0x44bfc0
0044bf25 lea eax, [esp + 4]
0044bf29 push eax
0044bf2a call 0x44bdc0 ; ??$create@VTeam@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VTeam@RBX@@@boost
0044bf2f lea ecx, [esp + 0x18]
0044bf33 push ecx
0044bf34 mov byte ptr [esp + 0x2c], 1
0044bf39 call 0x5690f0 ; ?singleton@GlobalSettings@RBX@@SA?AV?$shared_ptr@VGlobalSettings@RBX@@@boost@@XZ
0044bf3e add esp, 8
0044bf41 mov eax, dword ptr [eax]
0044bf43 mov ecx, dword ptr [esp + 4]
0044bf47 push eax
0044bf48 mov byte ptr [esp + 0x28], 2
0044bf4d call 0x55a8f0 ; ?setParent@Instance@RBX@@QAEXPAV12@@Z
0044bf52 mov esi, dword ptr [esp + 0x18]
0044bf56 mov byte ptr [esp + 0x24], 1
0044bf5b test esi, esi
0044bf5d je 0x44bf89
0044bf5f lea edx, [esi + 4]
0044bf62 or eax, 0xffffffff
0044bf65 lock xadd dword ptr [edx], eax
0044bf69 jne 0x44bf89
0044bf6b mov edx, dword ptr [esi]
0044bf6d mov eax, dword ptr [edx + 4]
0044bf70 mov ecx, esi
0044bf72 call eax
0044bf74 lea ecx, [esi + 8]
0044bf77 or edx, 0xffffffff
0044bf7a lock xadd dword ptr [ecx], edx
0044bf7e jne 0x44bf89
0044bf80 mov eax, dword ptr [esi]
0044bf82 mov edx, dword ptr [eax + 8]
0044bf85 mov ecx, esi
0044bf87 call edx
0044bf89 mov esi, dword ptr [esp + 8]
0044bf8d mov byte ptr [esp + 0x24], 0
0044bf92 test esi, esi
0044bf94 je 0x44bfc0
0044bf96 lea eax, [esi + 4]
0044bf99 or ecx, 0xffffffff
0044bf9c lock xadd dword ptr [eax], ecx
0044bfa0 jne 0x44bfc0
0044bfa2 mov edx, dword ptr [esi]
0044bfa4 mov eax, dword ptr [edx + 4]
0044bfa7 mov ecx, esi
0044bfa9 call eax
0044bfab lea ecx, [esi + 8]
0044bfae or edx, 0xffffffff
0044bfb1 lock xadd dword ptr [ecx], edx
0044bfb5 jne 0x44bfc0
0044bfb7 mov eax, dword ptr [esi]
0044bfb9 mov edx, dword ptr [eax + 8]
0044bfbc mov ecx, esi
0044bfbe call edx
0044bfc0 mov esi, dword ptr [0x96dd10]
0044bfc6 mov ecx, 0x974aa0
0044bfcb mov dword ptr [esp + 0x24], 0xffffffff
0044bfd3 call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
0044bfd8 mov ecx, dword ptr [esp + 0x1c]
0044bfdc mov eax, esi
0044bfde pop esi
0044bfdf mov dword ptr fs:[0], ecx
0044bfe6 add esp, 0x24
0044bfe9 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Control {
    virtual ~Control();
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    volatile long strong;
    volatile long weak;
    void release();
};

struct Object {
    void set(void*);
};

struct Shared {
    Object* pointer;
    Control* control;

    ~Shared()
    {
        if (control)
            control->release();
    }

    Object* get() const { return pointer; }
};

inline void Control::release()
{
    if (_InterlockedDecrement(&strong) == 0) {
        dispose();
        if (_InterlockedDecrement(&weak) == 0)
            destroy();
    }
}

struct Lock {
    void acquire();
    void release();
};

struct Guard {
    Lock* lock;
    bool acquired;

    Guard(Lock* p) : lock(p)
    {
        lock->acquire();
        acquired = true;
    }

    ~Guard()
    {
        if (acquired)
            lock->release();
    }
};

Shared __cdecl create();
Shared __cdecl factory();

void* __cdecl f()
{
    Guard guard(reinterpret_cast<Lock*>(0x00974aa0));
    if (*reinterpret_cast<void**>(0x0096dd10) == 0) {
        Shared object = create();
        object.pointer->set(factory().get());
    }
    return *reinterpret_cast<void**>(0x0096dd10);
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

