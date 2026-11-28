You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_00564be0 at 0x00564be0   (demangled: ?)
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00564be0 push -1
00564be2 push 0x7d8ec9
00564be7 mov eax, dword ptr fs:[0]
00564bed push eax
00564bee mov dword ptr fs:[0], esp
00564bf5 sub esp, 0x1c
00564bf8 push ebx
00564bf9 push esi
00564bfa push edi
00564bfb push 0x9452a0
00564c00 mov esi, ecx
00564c02 push 0x82e364 ; 'EnviromentalPhysicsThrottle'
00564c07 mov dword ptr [esp + 0x2c], esi
00564c0b call 0x56c590 ; ??0EnumDescriptor@Reflection@RBX@@IAE@PBDABVtype_info@@@Z
00564c10 lea eax, [esp + 0x23]
00564c14 push eax
00564c15 lea edx, [esp + 0x27]
00564c19 xor edi, edi
00564c1b lea ecx, [esi + 0x30]
00564c1e push edx
00564c1f mov dword ptr [esp + 0x38], edi
00564c23 mov dword ptr [esi], 0x82e2fc ; ' JV'
00564c29 call 0x446110 ; ??0?$_Tree@V?$_Tmap_traits@HPAVLDraw2RobloxColorMap@LDraw2Lua@RBX@@U?$less@H@std@@V?$alloc
00564c2e lea eax, [esp + 0x23]
00564c32 push eax
00564c33 lea edx, [esp + 0x27]
00564c37 lea ecx, [esi + 0x50]
00564c3a push edx
00564c3b mov byte ptr [esp + 0x38], 1
00564c40 call 0x446110 ; ??0?$_Tree@V?$_Tmap_traits@HPAVLDraw2RobloxColorMap@LDraw2Lua@RBX@@U?$less@H@std@@V?$alloc
00564c45 push 4
00564c47 mov byte ptr [esp + 0x34], 2
00564c4c lea ebx, [esi + 0x70]
00564c4f call 0x6a0920 ; func_006a0920
00564c54 add esp, 4
00564c57 cmp eax, edi
00564c59 je 0x564c5f
00564c5b mov dword ptr [eax], ebx
00564c5d jmp 0x564c61
00564c5f xor eax, eax
00564c61 mov dword ptr [ebx], eax
00564c63 mov dword ptr [ebx + 0xc], edi
00564c66 mov dword ptr [ebx + 0x10], edi
00564c69 mov dword ptr [ebx + 0x14], edi
00564c6c push 4
00564c6e mov byte ptr [esp + 0x34], 4
00564c73 lea ebx, [esi + 0x88]
00564c79 call 0x6a0920 ; func_006a0920
00564c7e add esp, 4
00564c81 cmp eax, edi
00564c83 je 0x564c89
00564c85 mov dword ptr [eax], ebx
00564c87 jmp 0x564c8b
00564c89 xor eax, eax
00564c8b mov dword ptr [ebx], eax
00564c8d mov dword ptr [ebx + 0xc], edi
00564c90 mov dword ptr [ebx + 0x10], edi
00564c93 mov dword ptr [ebx + 0x14], edi
00564c96 push 4
00564c98 mov byte ptr [esp + 0x34], 6
00564c9d lea ebx, [esi + 0xa0]
00564ca3 call 0x6a0920 ; func_006a0920
00564ca8 add esp, 4
00564cab cmp eax, edi
00564cad je 0x564cb3
00564caf mov dword ptr [eax], ebx
00564cb1 jmp 0x564cb5
00564cb3 xor eax, eax
00564cb5 mov dword ptr [ebx], eax
00564cb7 mov dword ptr [ebx + 0xc], edi
00564cba mov dword ptr [ebx + 0x10], edi
00564cbd mov dword ptr [ebx + 0x14], edi
00564cc0 push 4
00564cc2 mov byte ptr [esp + 0x34], 8
00564cc7 lea ebx, [esi + 0xb8]
00564ccd call 0x6a0920 ; func_006a0920
00564cd2 add esp, 4
00564cd5 cmp eax, edi
00564cd7 je 0x564cdd
00564cd9 mov dword ptr [eax], ebx
00564cdb jmp 0x564cdf
00564cdd xor eax, eax
00564cdf mov dword ptr [ebx], eax
00564ce1 mov dword ptr [ebx + 0xc], edi
00564ce4 mov dword ptr [ebx + 0x10], edi
00564ce7 mov dword ptr [ebx + 0x14], edi
00564cea push 4
00564cec mov byte ptr [esp + 0x34], 0xa
00564cf1 lea ebx, [esi + 0xd0]
00564cf7 call 0x6a0920 ; func_006a0920
00564cfc add esp, 4
00564cff cmp eax, edi
00564d01 je 0x564d07
00564d03 mov dword ptr [eax], ebx
00564d05 jmp 0x564d09
00564d07 xor eax, eax
00564d09 mov dword ptr [ebx], eax
00564d0b mov dword ptr [ebx + 0xc], edi
00564d0e mov dword ptr [ebx + 0x10], edi
00564d11 mov dword ptr [ebx + 0x14], edi
00564d14 push 0x82e358 ; 'DefaultAuto'
00564d19 push edi
00564d1a mov ecx, esi
00564d1c mov byte ptr [esp + 0x38], 0xc
00564d21 call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
00564d26 push 0x82e34c ; 'Disabled'
00564d2b push 1
00564d2d mov ecx, esi
00564d2f call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
00564d34 push 0x82e344 ; 'Random'
00564d39 push 2
00564d3b mov ecx, esi
00564d3d call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
00564d42 push 0x82e33c ; 'Always'
00564d47 push 3
00564d49 mov ecx, esi
00564d4b call 0x64d530 ; ?addPair@?$EnumDesc@W4ErrorReporting@DebugSettings@RBX@@@Reflection@RBX@@AAEXW4ErrorReport
00564d50 mov ecx, dword ptr [esp + 0x28]
00564d54 pop edi
00564d55 mov eax, esi
00564d57 pop esi
00564d58 pop ebx
00564d59 mov dword ptr fs:[0], ecx
00564d60 add esp, 0x28
00564d63 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from openrbx-client-dll roc_espeon_servicemaps_c19cbf574de4de42.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by Espeon
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
// roc-lib: openrbx-client-dll roc_espeon_servicemaps_c19cbf574de4de42.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 17.8% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 00564be0 388 bytes unit=RBX::Debugable::W4AssertAction::?$EnumDesc
candidate @fn_00564be0@8 61 bytes: first divergence at insn 5 (00564bf5)
--- target
+++ candidate
@@ -4,122 +4,14 @@
 push eax
 mov dword ptr fs:[0], esp
-sub esp, 0x1c
-push ebx
-push esi
-push edi
-push 0
-mov esi, ecx
-push 0
-mov dword ptr [esp + 0x2c], esi
+sub esp, 8
+mov dword ptr [esp], ecx
+mov dword ptr [esp + 4], ecx
+xor eax, eax
+mov dword ptr [esp + 0x10], eax
+cmp ecx, eax
+je 0x564c0e
 call <out>
-lea eax, [esp + 0x23]
-push eax
-lea edx, [esp + 0x27]
-xor edi, edi
-lea ecx, [esi + 0x30]
-push edx
-mov dword ptr [esp + 0x38], edi
-mov dword ptr [esi], 0
-call <out>
-lea eax, [esp + 0x23]
-push eax
-lea edx, [esp + 0x27]
-lea ecx, [esi + 0x50]
-push edx
-mov byte ptr [esp + 0x38], 1
-call <out>
-push 4
-mov byte ptr [esp + 0x34], 2
-lea ebx, [esi + 0x70]
-call <out>
-add esp, 4
-cmp eax, edi
-je 0x564c5f
-mov dword ptr [eax], ebx
-jmp 0x564c61
-xor eax, eax
-mov dword ptr [ebx], eax
-mov dword ptr [ebx + 0xc], edi
-mov dword ptr [ebx + 0x10], edi
-mov dword ptr [ebx + 0x14], edi
-push 4
-mov byte ptr [esp + 0x34], 4
-lea ebx, [esi + 0x88]
-call <out>
-add esp, 4
-cmp eax, edi
-je 0x564c89
-mov dword ptr [eax], ebx
-jmp 0x564c8b
-xor eax, eax
-mov dword ptr [ebx], eax
-mov dword ptr [ebx + 0xc], edi
-mov dword ptr [ebx + 0x10], edi
-mov dword ptr [ebx + 0x14], edi
-push 4
-mov byte ptr [esp + 0x34], 6
-lea ebx, [esi + 0xa0]
-call <out>
-add esp, 4
-cmp eax, edi
-je 0x564cb3
-mov dword ptr [eax], ebx
-jmp 0x564cb5
-xor eax, eax
-mov dword ptr [ebx], eax
-mov dword ptr [ebx + 0xc], edi
-mov dword ptr [ebx + 0x10], edi
-mov dword ptr [ebx + 0x14], edi
-push 4
-mov byte ptr [esp + 0x34], 8
-lea ebx, [esi + 0xb8]
-call <out>
-add esp, 4
-cmp eax, edi
-je 0x564cdd
-mov dword ptr [eax], ebx
-jmp 0x564cdf
-xor eax, eax
-mov dword ptr [ebx], eax
-mov dword ptr [ebx + 0xc], edi
-mov dword ptr [ebx + 0x10], edi
-mov dword ptr [ebx + 0x14], edi
-push 4
-mov byte ptr [esp + 0x34], 0xa
-lea ebx, [esi + 0xd0]
-call <out>
-add esp, 4
-cmp eax, edi
-je 0x564d07
-mov dword ptr [eax], ebx
-jmp 0x564d09
-xor eax, eax
-mov dword ptr [ebx], eax
-mov dword ptr [ebx + 0xc], edi
-mov dword ptr [ebx + 0x10], edi
-mov dword ptr [ebx + 0x14], edi
-push 0
-push edi
-mov ecx, esi
-mov byte ptr [esp + 0x38], 0xc
-call <out>
-push 0
-push 1
-mov ecx, esi
-call <out>
-push 0
-push 2
-mov ecx, esi
-call <out>
-push 0
-push 3
-mov ecx, esi
-call <out>
-mov ecx, dword ptr [esp + 0x28]
-pop edi
-mov eax, esi
-pop esi
-pop ebx
+mov ecx, dword ptr [esp + 8]
 mov dword ptr fs:[0], ecx
-add esp, 0x28
+add esp, 0x14
 ret 

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

#include <new>
#include <typeinfo>

// INFERRED: no class headers were available. The classes below are minimal
// stand-ins whose destructors force the same SEH unwind-state sequence as the
// original constructor (state 0 after the base, 1, 2 for the trees, 4..0xc for
// the lists).

extern "C" int fn_006a0920(int a1);

enum EnviromentalPhysicsThrottle {
    DefaultAuto = 0,
    Disabled = 1,
    Random = 2,
    Always = 3
};

namespace RBX {
namespace Reflection {

class EnumDescriptor {
public:
    virtual ~EnumDescriptor() {}
protected:
    // thiscall, defined elsewhere (0x56c590)
    EnumDescriptor(const char* name, const std::type_info& ti);
    char pad[0x2c];
};

struct EmptyFn { };

// INFERRED: std::map-like tree, ctor at 0x446110 takes (pred, alloc)
struct TreeMap {
    TreeMap(const EmptyFn& a, const EmptyFn& b);
    ~TreeMap() {}
    char data[0x20];
};

struct SubGuard {
    SubGuard() {}
    ~SubGuard() {}
};

// INFERRED: 0x18-byte container with an inline-allocated head node
struct ListLike {
    int head;
    SubGuard guard;
    char pad[7];
    int a;
    int b;
    int c;
    ListLike()
    {
        int* p = (int*)fn_006a0920(4);
        if (p) {
            *p = (int)this;
        } else {
            p = 0;
        }
        head = (int)p;
        a = 0;
        b = 0;
        c = 0;
    }
    ~ListLike() {}
};

template <class T>
class EnumDesc : public EnumDescriptor {
public:
    EnumDesc()
        : EnumDescriptor("EnviromentalPhysicsThrottle", typeid(T))
        , t1(EmptyFn(), EmptyFn())
        , t2(EmptyFn(), EmptyFn())
    {
        addPair(0, "DefaultAuto");
        addPair(1, "Disabled");
        addPair(2, "Random");
        addPair(3, "Always");
    }
    virtual ~EnumDesc() {}
    void addPair(int value, const char* name);

private:
    TreeMap t1;
    TreeMap t2;
    ListLike l1;
    ListLike l2;
    ListLike l3;
    ListLike l4;
    ListLike l5;
};

} // namespace Reflection
} // namespace RBX

extern "C" void* __fastcall fn_00564be0(void* self, int unusedEdx)
{
    return new (self) RBX::Reflection::EnumDesc<EnviromentalPhysicsThrottle>();
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.