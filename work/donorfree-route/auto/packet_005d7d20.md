You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005d7d20 at 0x005d7d20   (demangled: ?)
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005d7d20 push -1
005d7d22 push 0x7d5d96
005d7d27 mov eax, dword ptr fs:[0]
005d7d2d push eax
005d7d2e mov dword ptr fs:[0], esp
005d7d35 push ecx
005d7d36 push ebx
005d7d37 push esi
005d7d38 push edi
005d7d39 mov esi, ecx
005d7d3b mov dword ptr [esp + 0xc], esi
005d7d3f mov eax, dword ptr [esi + 0x150]
005d7d45 mov dword ptr [esi], 0x83d47c
005d7d4b mov dword ptr [esi + 0x10], 0x83d46c
005d7d52 mov dword ptr [esi + 0x14], 0x83d464
005d7d59 mov dword ptr [esi + 0x20], 0x83d45c
005d7d60 mov dword ptr [esi + 0x24], 0x83d44c
005d7d67 mov dword ptr [esi + 0x44], 0x83d43c
005d7d6e mov dword ptr [esi + 0x64], 0x83d42c
005d7d75 mov dword ptr [esi + 0x84], 0x83d41c
005d7d7f mov dword ptr [esi + 0xa4], 0x83d40c
005d7d89 mov dword ptr [esi + 0xc4], 0x83d3fc
005d7d93 mov dword ptr [esi + 0x130], 0x83d3e0
005d7d9d mov dword ptr [esi + 0x138], 0x83d3d4
005d7da7 mov dword ptr [esi + 0x13c], 0x83d3bc ; 'PYV'
005d7db1 mov dword ptr [esi + 0x14c], 0x83d388
005d7dbb mov dword ptr [esi + 0x1a0], 0x83d380
005d7dc5 mov dword ptr [esi + 0x1a4], 0x83d374
005d7dcf mov ecx, dword ptr [eax + 4]
005d7dd2 lea ebx, [esi + 0x13c]
005d7dd8 mov dword ptr [ecx + esi + 0x150], 0x83d36c
005d7de3 mov edx, dword ptr [esi + 0x150]
005d7de9 mov eax, dword ptr [edx + 4]
005d7dec lea ecx, [eax - 0xd8]
005d7df2 mov dword ptr [eax + esi + 0x14c], ecx
005d7df9 mov ecx, dword ptr [esi + 0x220]
005d7dff mov dword ptr [esp + 0x18], 9
005d7e07 test ecx, ecx
005d7e09 je 0x5d7e14
005d7e0b mov edx, dword ptr [ecx]
005d7e0d mov eax, dword ptr [edx + 0x18]
005d7e10 push 1
005d7e12 call eax
005d7e14 mov edi, dword ptr [esi + 0x218]
005d7e1a mov byte ptr [esp + 0x18], 8
005d7e1f test edi, edi
005d7e21 je 0x5d7e4d
005d7e23 lea ecx, [edi + 4]
005d7e26 or edx, 0xffffffff
005d7e29 lock xadd dword ptr [ecx], edx
005d7e2d jne 0x5d7e4d
005d7e2f mov eax, dword ptr [edi]
005d7e31 mov edx, dword ptr [eax + 4]
005d7e34 mov ecx, edi
005d7e36 call edx
005d7e38 lea eax, [edi + 8]
005d7e3b or ecx, 0xffffffff
005d7e3e lock xadd dword ptr [eax], ecx
005d7e42 jne 0x5d7e4d
005d7e44 mov edx, dword ptr [edi]
005d7e46 mov eax, dword ptr [edx + 8]
005d7e49 mov ecx, edi
005d7e4b call eax
005d7e4d mov edi, dword ptr [esi + 0x210]
005d7e53 mov byte ptr [esp + 0x18], 7
005d7e58 test edi, edi
005d7e5a je 0x5d7e86
005d7e5c lea ecx, [edi + 4]
005d7e5f or edx, 0xffffffff
005d7e62 lock xadd dword ptr [ecx], edx
005d7e66 jne 0x5d7e86
005d7e68 mov eax, dword ptr [edi]
005d7e6a mov edx, dword ptr [eax + 4]
005d7e6d mov ecx, edi
005d7e6f call edx
005d7e71 lea eax, [edi + 8]
005d7e74 or ecx, 0xffffffff
005d7e77 lock xadd dword ptr [eax], ecx
005d7e7b jne 0x5d7e86
005d7e7d mov edx, dword ptr [edi]
005d7e7f mov eax, dword ptr [edx + 8]
005d7e82 mov ecx, edi
005d7e84 call eax
005d7e86 mov edi, dword ptr [esi + 0x208]
005d7e8c mov byte ptr [esp + 0x18], 6
005d7e91 test edi, edi
005d7e93 je 0x5d7ebf
005d7e95 lea ecx, [edi + 4]
005d7e98 or edx, 0xffffffff
005d7e9b lock xadd dword ptr [ecx], edx
005d7e9f jne 0x5d7ebf
005d7ea1 mov eax, dword ptr [edi]
005d7ea3 mov edx, dword ptr [eax + 4]
005d7ea6 mov ecx, edi
005d7ea8 call edx
005d7eaa lea eax, [edi + 8]
005d7ead or ecx, 0xffffffff
005d7eb0 lock xadd dword ptr [eax], ecx
005d7eb4 jne 0x5d7ebf
005d7eb6 mov edx, dword ptr [edi]
005d7eb8 mov eax, dword ptr [edx + 8]
005d7ebb mov ecx, edi
005d7ebd call eax
005d7ebf mov edi, dword ptr [esi + 0x200]
005d7ec5 mov byte ptr [esp + 0x18], 5
005d7eca test edi, edi
005d7ecc je 0x5d7ef8
005d7ece lea ecx, [edi + 4]
005d7ed1 or edx, 0xffffffff
005d7ed4 lock xadd dword ptr [ecx], edx
005d7ed8 jne 0x5d7ef8
005d7eda mov eax, dword ptr [edi]
005d7edc mov edx, dword ptr [eax + 4]
005d7edf mov ecx, edi
005d7ee1 call edx
005d7ee3 lea eax, [edi + 8]
005d7ee6 or ecx, 0xffffffff
005d7ee9 lock xadd dword ptr [eax], ecx
005d7eed jne 0x5d7ef8
005d7eef mov edx, dword ptr [edi]
005d7ef1 mov eax, dword ptr [edx + 8]
005d7ef4 mov ecx, edi
005d7ef6 call eax
005d7ef8 mov edi, dword ptr [esi + 0x1f8]
005d7efe mov byte ptr [esp + 0x18], 4
005d7f03 test edi, edi
005d7f05 je 0x5d7f31
005d7f07 lea ecx, [edi + 4]
005d7f0a or edx, 0xffffffff
005d7f0d lock xadd dword ptr [ecx], edx
005d7f11 jne 0x5d7f31
005d7f13 mov eax, dword ptr [edi]
005d7f15 mov edx, dword ptr [eax + 4]
005d7f18 mov ecx, edi
005d7f1a call edx
005d7f1c lea eax, [edi + 8]
005d7f1f or ecx, 0xffffffff
005d7f22 lock xadd dword ptr [eax], ecx
005d7f26 jne 0x5d7f31
005d7f28 mov edx, dword ptr [edi]
005d7f2a mov eax, dword ptr [edx + 8]
005d7f2d mov ecx, edi
005d7f2f call eax
005d7f31 mov edi, dword ptr [esi + 0x1f0]
005d7f37 mov byte ptr [esp + 0x18], 3
005d7f3c test edi, edi
005d7f3e je 0x5d7f6a
005d7f40 lea ecx, [edi + 4]
005d7f43 or edx, 0xffffffff
005d7f46 lock xadd dword ptr [ecx], edx
005d7f4a jne 0x5d7f6a
005d7f4c mov eax, dword ptr [edi]
005d7f4e mov edx, dword ptr [eax + 4]
005d7f51 mov ecx, edi
005d7f53 call edx
005d7f55 lea eax, [edi + 8]
005d7f58 or ecx, 0xffffffff
005d7f5b lock xadd dword ptr [eax], ecx
005d7f5f jne 0x5d7f6a
005d7f61 mov edx, dword ptr [edi]
005d7f63 mov eax, dword ptr [edx + 8]
005d7f66 mov ecx, edi
005d7f68 call eax
005d7f6a mov edi, dword ptr [esi + 0x1c0]
005d7f70 mov byte ptr [esp + 0x18], 2
005d7f75 test edi, edi
005d7f77 je 0x5d7fa3
005d7f79 lea ecx, [edi + 4]
005d7f7c or edx, 0xffffffff
005d7f7f lock xadd dword ptr [ecx], edx
005d7f83 jne 0x5d7fa3
005d7f85 mov eax, dword ptr [edi]
005d7f87 mov edx, dword ptr [eax + 4]
005d7f8a mov ecx, edi
005d7f8c call edx
005d7f8e lea eax, [edi + 8]
005d7f91 or ecx, 0xffffffff
005d7f94 lock xadd dword ptr [eax], ecx
005d7f98 jne 0x5d7fa3
005d7f9a mov edx, dword ptr [edi]
005d7f9c mov eax, dword ptr [edx + 8]
005d7f9f mov ecx, edi
005d7fa1 call eax
005d7fa3 mov ecx, ebx
005d7fa5 mov byte ptr [esp + 0x18], 1
005d7faa call 0x47d410 ; ??1IRenderable@RBX@@QAE@XZ
005d7faf mov ecx, esi
005d7fb1 mov dword ptr [esi + 0x130], 0x83d1f4
005d7fbb mov dword ptr [esp + 0x18], 0xffffffff
005d7fc3 call 0x5d77d0 ; ??1?$FactoryProduct@VScript@RBX@@VInstance@2@$1?sScript@2@3PADA@RBX@@MAE@XZ
005d7fc8 mov ecx, dword ptr [esp + 0x10]
005d7fcc pop edi
005d7fcd pop esi
005d7fce pop ebx
005d7fcf mov dword ptr fs:[0], ecx
005d7fd6 add esp, 0x10
005d7fd9 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs roc_humanoid_dtor_2008.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// roc-lib: rbxgs roc_humanoid_dtor_2008.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 1.1% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 005d7d20 698 bytes unit=RBX::P8Humanoid::?$GetSetImpl
candidate ??1Local_005d7d20_Rel@@QAE@XZ 56 bytes: first divergence at insn 0 (005d7d20)
--- target
+++ candidate
@@ -1,197 +1,25 @@
-push -1
-push 0
-mov eax, dword ptr fs:[0]
-push eax
-mov dword ptr fs:[0], esp
-push ecx
-push ebx
 push esi
-push edi
 mov esi, ecx
-mov dword ptr [esp + 0xc], esi
-mov eax, dword ptr [esi + 0x150]
-mov dword ptr [esi], 0
-mov dword ptr [esi + 0x10], 0
-mov dword ptr [esi + 0x14], 0
-mov dword ptr [esi + 0x20], 0
-mov dword ptr [esi + 0x24], 0
-mov dword ptr [esi + 0x44], 0
-mov dword ptr [esi + 0x64], 0
-mov dword ptr [esi + 0x84], 0
-mov dword ptr [esi + 0xa4], 0
-mov dword ptr [esi + 0xc4], 0
-mov dword ptr [esi + 0x130], 0
-mov dword ptr [esi + 0x138], 0
-mov dword ptr [esi + 0x13c], 0
-mov dword ptr [esi + 0x14c], 0
-mov dword ptr [esi + 0x1a0], 0
-mov dword ptr [esi + 0x1a4], 0
-mov ecx, dword ptr [eax + 4]
-lea ebx, [esi + 0x13c]
-mov dword ptr [ecx + esi + 0x150], 0
-mov edx, dword ptr [esi + 0x150]
+mov eax, dword ptr [esi]
+test eax, eax
+je 0x5d7d56
+add eax, 4
+or ecx, 0xffffffff
+lock xadd dword ptr [eax], ecx
+jne 0x5d7d56
+mov ecx, dword ptr [esi]
+mov edx, dword ptr [ecx]
 mov eax, dword ptr [edx + 4]
-lea ecx, [eax - 0xd8]
-mov dword ptr [eax + esi + 0x14c], ecx
-mov ecx, dword ptr [esi + 0x220]
-mov dword ptr [esp + 0x18], 9
-test ecx, ecx
-je 0x5d7e14
-mov edx, dword ptr [ecx]
-mov eax, dword ptr [edx + 0x18]
-push 1
 call eax
-mov edi, dword ptr [esi + 0x218]
-mov byte ptr [esp + 0x18], 8
-test edi, edi
-je 0x5d7e4d
-lea ecx, [edi + 4]
+mov ecx, dword ptr [esi]
+add ecx, 8
 or edx, 0xffffffff
 lock xadd dword ptr [ecx], edx
-jne 0x5d7e4d
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7e4d
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov edi, dword ptr [esi + 0x210]
-mov byte ptr [esp + 0x18], 7
-test edi, edi
-je 0x5d7e86
-lea ecx, [edi + 4]
-or edx, 0xffffffff
-lock xadd dword ptr [ecx], edx
-jne 0x5d7e86
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7e86
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov edi, dword ptr [esi + 0x208]
-mov byte ptr [esp + 0x18], 6
-test edi, edi
-je 0x5d7ebf
-lea ecx, [edi + 4]
-or edx, 0xffffffff
-lock xadd dword ptr [ecx], edx
-jne 0x5d7ebf
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7ebf
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov edi, dword ptr [esi + 0x200]
-mov byte ptr [esp + 0x18], 5
-test edi, edi
-je 0x5d7ef8
-lea ecx, [edi + 4]
-or edx, 0xffffffff
-lock xadd dword ptr [ecx], edx
-jne 0x5d7ef8
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7ef8
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov edi, dword ptr [esi + 0x1f8]
-mov byte ptr [esp + 0x18], 4
-test edi, edi
-je 0x5d7f31
-lea ecx, [edi + 4]
-or edx, 0xffffffff
-lock xadd dword ptr [ecx], edx
-jne 0x5d7f31
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7f31
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov edi, dword ptr [esi + 0x1f0]
-mov byte ptr [esp + 0x18], 3
-test edi, edi
-je 0x5d7f6a
-lea ecx, [edi + 4]
-or edx, 0xffffffff
-lock xadd dword ptr [ecx], edx
-jne 0x5d7f6a
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7f6a
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov edi, dword ptr [esi + 0x1c0]
-mov byte ptr [esp + 0x18], 2
-test edi, edi
-je 0x5d7fa3
-lea ecx, [edi + 4]
-or edx, 0xffffffff
-lock xadd dword ptr [ecx], edx
-jne 0x5d7fa3
-mov eax, dword ptr [edi]
-mov edx, dword ptr [eax + 4]
-mov ecx, edi
-call edx
-lea eax, [edi + 8]
-or ecx, 0xffffffff
-lock xadd dword ptr [eax], ecx
-jne 0x5d7fa3
-mov edx, dword ptr [edi]
-mov eax, dword ptr [edx + 8]
-mov ecx, edi
-call eax
-mov ecx, ebx
-mov byte ptr [esp + 0x18], 1
-call <out>
-mov ecx, esi
-mov dword ptr [esi + 0x130], 0
-mov dword ptr [esp + 0x18], 0xffffffff
-call <out>
-mov ecx, dword ptr [esp + 0x10]
-pop edi
+jne 0x5d7d56
+mov ecx, dword ptr [esi]
+mov eax, dword ptr [ecx]
+mov edx, dword ptr [eax + 8]
 pop esi
-pop ebx
-mov dword ptr fs:[0], ecx
-add esp, 0x10
+jmp edx
+pop esi
 ret 

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <intrin.h>

extern "C" char g_0083d1f4[];
extern "C" char g_0083d36c[];
extern "C" char g_0083d374[];
extern "C" char g_0083d380[];
extern "C" char g_0083d388[];
extern "C" char g_0083d3bc[];
extern "C" char g_0083d3d4[];
extern "C" char g_0083d3e0[];
extern "C" char g_0083d3fc[];
extern "C" char g_0083d40c[];
extern "C" char g_0083d41c[];
extern "C" char g_0083d42c[];
extern "C" char g_0083d43c[];
extern "C" char g_0083d44c[];
extern "C" char g_0083d45c[];
extern "C" char g_0083d464[];
extern "C" char g_0083d46c[];
extern "C" char g_0083d47c[];

extern "C" void __fastcall fn_0047d410(void* self, int unusedEdx);  // RBX::IRenderable::~IRenderable
extern "C" void __fastcall fn_005d77d0(void* self, int unusedEdx);  // FactoryProduct<Script,...>::~FactoryProduct

// INFERRED: shared_ptr-style control block
struct Local_005d7d20_Ctrl {
    virtual void dispose_slot0();
    virtual void dispose();
    virtual void destroy();
    long use;
    long weak;
};

struct Local_005d7d20_Obj {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void release(int flag);
};

struct Local_005d7d20_Rel {
    Local_005d7d20_Ctrl* p;
    int x;
    ~Local_005d7d20_Rel()
    {
        if (p) {
            if (_InterlockedDecrement(&p->use) == 0) {
                p->dispose();
                if (_InterlockedDecrement(&p->weak) == 0)
                    p->destroy();
            }
        }
    }
};

struct Local_005d7d20_Own {
    Local_005d7d20_Obj* p;
    ~Local_005d7d20_Own()
    {
        if (p)
            p->release(1);
    }
};

struct Local_005d7d20_Rend {
    char b[0x84];
    ~Local_005d7d20_Rend() { fn_0047d410(this, 0); }
};

struct Local_005d7d20_Base {
    char b[0x130];
    ~Local_005d7d20_Base()
    {
        *(int*)((char*)this + 0x130) = (int)&g_0083d1f4;
        fn_005d77d0(this, 0);
    }
};

struct Local_005d7d20 : Local_005d7d20_Base {
    char pad0[0xc];
    Local_005d7d20_Rend rend;       // 0x13c
    Local_005d7d20_Rel r1c0;        // 0x1c0
    char pad1[0x28];
    Local_005d7d20_Rel r1f0;
    Local_005d7d20_Rel r1f8;
    Local_005d7d20_Rel r200;
    Local_005d7d20_Rel r208;
    Local_005d7d20_Rel r210;
    Local_005d7d20_Rel r218;
    Local_005d7d20_Own o220;

    ~Local_005d7d20()
    {
        char* base = (char*)this;
        int* vbt = *(int**)(base + 0x150);

        *(int*)(base + 0x00) = (int)&g_0083d47c;
        *(int*)(base + 0x10) = (int)&g_0083d46c;
        *(int*)(base + 0x14) = (int)&g_0083d464;
        *(int*)(base + 0x20) = (int)&g_0083d45c;
        *(int*)(base + 0x24) = (int)&g_0083d44c;
        *(int*)(base + 0x44) = (int)&g_0083d43c;
        *(int*)(base + 0x64) = (int)&g_0083d42c;
        *(int*)(base + 0x84) = (int)&g_0083d41c;
        *(int*)(base + 0xa4) = (int)&g_0083d40c;
        *(int*)(base + 0xc4) = (int)&g_0083d3fc;
        *(int*)(base + 0x130) = (int)&g_0083d3e0;
        *(int*)(base + 0x138) = (int)&g_0083d3d4;
        *(int*)(base + 0x13c) = (int)&g_0083d3bc;
        *(int*)(base + 0x14c) = (int)&g_0083d388;
        *(int*)(base + 0x1a0) = (int)&g_0083d380;
        *(int*)(base + 0x1a4) = (int)&g_0083d374;
        *(int*)(base + vbt[1] + 0x150) = (int)&g_0083d36c;
        int* vbt2 = *(int**)(base + 0x150);
        *(int*)(base + vbt2[1] + 0x14c) = vbt2[1] - 0xd8;
    }
};

extern "C" void __fastcall fn_005d7d20(Local_005d7d20* self, int unusedEdx)
{
    self->~Local_005d7d20();
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.