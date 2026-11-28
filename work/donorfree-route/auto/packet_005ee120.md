You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005ee120 at 0x005ee120   (demangled: ?)
Target ABI from its own code: __thiscall, 5 stack argument dword(s) (ret 20). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>, <arg3>, <arg4>, <arg5>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ee120 push -1
005ee122 push 0x7ce368
005ee127 mov eax, dword ptr fs:[0]
005ee12d push eax
005ee12e mov dword ptr fs:[0], esp
005ee135 push ecx
005ee136 push esi
005ee137 push edi
005ee138 mov esi, ecx
005ee13a push 0x97b11c
005ee13f push 0x5ed620
005ee144 mov dword ptr [esp + 0x10], esi
005ee148 call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
005ee14d add esp, 8
005ee150 call 0x5ed5c0 ; ?axes@Shape@G3D@@UAEAAVCoordinateFrame@2@XZ
005ee155 mov edi, eax
005ee157 call 0x59c7f0 ; ?classDescriptor@?$Described@VInstance@RBX@@$1?sInstance@2@3QBDBVDescribedBase@Reflection@
005ee15c mov ecx, dword ptr [esp + 0x2c]
005ee160 mov edx, dword ptr [esp + 0x20]
005ee164 push ecx
005ee165 mov ecx, dword ptr [esp + 0x20]
005ee169 push edx
005ee16a push ecx
005ee16b push edi
005ee16c push eax
005ee16d mov ecx, esi
005ee16f call 0x56c650 ; ??0PropertyDescriptor@Reflection@RBX@@IAE@AAVClassDescriptor@12@ABVType@12@PBD2W4Functiona
005ee174 mov dword ptr [esi + 0x18], edi
005ee177 push 0xc
005ee179 mov dword ptr [esp + 0x18], 0
005ee181 mov dword ptr [esi], 0x840034
005ee187 call 0x6a0920 ; func_006a0920
005ee18c add esp, 4
005ee18f test eax, eax
005ee191 je 0x5ee1a9
005ee193 mov edx, dword ptr [esp + 0x24]
005ee197 mov ecx, dword ptr [esp + 0x28]
005ee19b mov dword ptr [eax], 0x83fd8c
005ee1a1 mov dword ptr [eax + 4], edx
005ee1a4 mov dword ptr [eax + 8], ecx
005ee1a7 jmp 0x5ee1ab
005ee1a9 xor eax, eax
005ee1ab mov ecx, dword ptr [esp + 0xc]
005ee1af mov dword ptr [esi + 0x1c], eax
005ee1b2 pop edi
005ee1b3 mov eax, esi
005ee1b5 pop esi
005ee1b6 mov dword ptr fs:[0], ecx
005ee1bd add esp, 0x10
005ee1c0 ret 0x14
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
typedef unsigned int size_t;

void* __cdecl operator new(size_t);

extern void __cdecl registerDescriptor(void (*)(), void*);
extern void __cdecl descriptorCallback();
extern void* __cdecl enumDescriptor();
extern void* __cdecl partDescriptor();

struct Base {
    unsigned int vtable;
    unsigned int data[5];

    Base(void*, void*, unsigned int, unsigned int, unsigned int);
    ~Base();
};

struct EnumBase : Base {
    void* descriptor;

    EnumBase(void*, void*, unsigned int, unsigned int, unsigned int);
};

inline EnumBase::EnumBase(void* owner, void* type,
                          unsigned int a, unsigned int b,
                          unsigned int flags)
    : Base(owner, type, a, b, flags), descriptor(type)
{
}

struct Binding {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;

    Binding(unsigned int, unsigned int);
};

inline Binding::Binding(unsigned int g, unsigned int s)
    : vtable(0x83fd50), getter(g), setter(s)
{
}

struct S : EnumBase {
    Binding* binding;

    S(unsigned int, unsigned int, unsigned int,
      unsigned int, unsigned int);
};

S::S(unsigned int a, unsigned int b, unsigned int getter,
     unsigned int setter, unsigned int flags)
    : EnumBase(partDescriptor(),
               (registerDescriptor(descriptorCallback,
                                   reinterpret_cast<void*>(0x97b11c)),
                enumDescriptor()),
               a, b, flags)
{
    vtable = 0x83ff64;
    binding = new Binding(getter, setter);
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 0.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 005ee120 163 bytes unit=RBX::Controller::$00W4InputType::?$SurfaceEnumPropDescriptor
candidate ??0Local_005ee120@@QAE@IIIII@Z 165 bytes: first divergence at insn 25 (005ee16d)
--- target
+++ candidate
@@ -24,4 +24,5 @@
 push edi
 push eax
+xor edx, edx
 mov ecx, esi
 call <out>
@@ -33,5 +34,5 @@
 add esp, 4
 test eax, eax
-je 0x5ee1a9
+je 0x5ee1ab
 mov edx, dword ptr [esp + 0x24]
 mov ecx, dword ptr [esp + 0x28]
@@ -39,5 +40,5 @@
 mov dword ptr [eax + 4], edx
 mov dword ptr [eax + 8], ecx
-jmp 0x5ee1ab
+jmp 0x5ee1ad
 xor eax, eax
 mov ecx, dword ptr [esp + 0xc]

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: layout and helper roles taken from the byte-exact analog; types are guesses.

typedef unsigned int size_t;

extern "C" void fn_00557330(void (*fn)(), long* flag);
extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();
extern "C" int fn_006a0920(int a1);
extern "C" void fn_005ed620();

struct Base;
extern "C" Base* __fastcall fn_0056c650(Base* self, int unusedEdx,
                                        void* classDesc, void* type,
                                        unsigned int a, unsigned int b,
                                        unsigned int flags);

inline void* __cdecl operator new(size_t n)
{
    return reinterpret_cast<void*>(fn_006a0920((int)n));
}

struct Base {
    unsigned int vtable;
    unsigned int data[5];

    Base(void* owner, void* type, unsigned int a, unsigned int b, unsigned int flags)
    {
        fn_0056c650(this, 0, owner, type, a, b, flags);
    }
    ~Base();
};

struct EnumBase : Base {
    void* descriptor;

    EnumBase(void* owner, void* type, unsigned int a, unsigned int b, unsigned int flags)
        : Base(owner, type, a, b, flags), descriptor(type)
    {
    }
};

struct Binding {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;

    Binding(unsigned int g, unsigned int s)
        : vtable(0x83fd8c), getter(g), setter(s)
    {
    }
};

struct Local_005ee120 : EnumBase {
    Binding* binding;

    Local_005ee120(unsigned int a, unsigned int b, unsigned int getter,
                   unsigned int setter, unsigned int flags);
};

Local_005ee120::Local_005ee120(unsigned int a, unsigned int b, unsigned int getter,
                               unsigned int setter, unsigned int flags)
    : EnumBase(fn_0059c7f0(),
               (fn_00557330(fn_005ed620, reinterpret_cast<long*>(0x97b11c)),
                fn_005ed5c0()),
               a, b, flags)
{
    vtable = 0x840034;
    binding = new Binding(getter, setter);
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.