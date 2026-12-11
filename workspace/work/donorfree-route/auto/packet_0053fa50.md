You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0053fa50 at 0x0053fa50   (demangled: ?)
Target ABI from its own code: __thiscall, 2 stack argument dword(s) (ret 8). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. NEVER define a class or struct that already exists in the native headers (RBX::Instance, ModelInstance, PVInstance, RootInstance, Name, Descriptor, BoundProp, ...): a copy exports constructors, destructors and vtables under the real names and breaks the link. Include the real header; for a file-local helper type use a unique name such as Local_<8 hex address>. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0053fa50 push ebp
0053fa51 mov ebp, esp
0053fa53 push -1
0053fa55 push 0x7cca1e
0053fa5a mov eax, dword ptr fs:[0]
0053fa60 push eax
0053fa61 sub esp, 0x50
0053fa64 mov eax, dword ptr [0x965cc0]
0053fa69 xor eax, ebp
0053fa6b push eax
0053fa6c lea eax, [ebp - 0xc]
0053fa6f mov dword ptr fs:[0], eax
0053fa75 mov dword ptr [ebp - 0x58], ecx
0053fa78 movzx eax, byte ptr [ebp + 0xc]
0053fa7c test eax, eax
0053fa7e je 0x53fb10
0053fa84 mov ecx, dword ptr [ebp + 8]
0053fa87 push ecx
0053fa88 lea ecx, [ebp - 0x1c]
0053fa8b call 0x540fb0 ; func_00540fb0
0053fa90 mov dword ptr [ebp - 4], 0
0053fa97 lea edx, [ebp - 0x1c]
0053fa9a push edx
0053fa9b mov ecx, dword ptr [ebp - 0x58]
0053fa9e add ecx, 0x48
0053faa1 call 0x540ce0 ; func_00540ce0
0053faa6 sub eax, 1
0053faa9 neg eax
0053faab sbb eax, eax
0053faad add eax, 1
0053fab0 mov byte ptr [ebp - 0x11], al
0053fab3 mov dword ptr [ebp - 4], 0xffffffff
0053faba lea ecx, [ebp - 0x1c]
0053fabd call 0x541030 ; ??1?$ctype@D@std@@MAE@XZ
0053fac2 movzx eax, byte ptr [ebp - 0x11]
0053fac6 test eax, eax
0053fac8 je 0x53faff
0053faca mov ecx, dword ptr [ebp + 8]
0053facd push ecx
0053face lea ecx, [ebp - 0x24]
0053fad1 call 0x540fb0 ; func_00540fb0
0053fad6 mov dword ptr [ebp - 4], 1
0053fadd lea edx, [ebp - 0x24]
0053fae0 push edx
0053fae1 lea eax, [ebp - 0x30]
0053fae4 push eax
0053fae5 mov ecx, dword ptr [ebp - 0x58]
0053fae8 add ecx, 0x28
0053faeb call 0x540b10 ; func_00540b10
0053faf0 mov dword ptr [ebp - 4], 0xffffffff
0053faf7 lea ecx, [ebp - 0x24]
0053fafa call 0x541030 ; ??1?$ctype@D@std@@MAE@XZ
0053faff mov ecx, dword ptr [ebp + 8]
0053fb02 push ecx
0053fb03 mov ecx, dword ptr [ebp - 0x58]
0053fb06 call 0x53f340 ; func_0053f340
0053fb0b jmp 0x53fbec
0053fb10 mov edx, dword ptr [ebp + 8]
0053fb13 push edx
0053fb14 lea ecx, [ebp - 0x3c]
0053fb17 call 0x540fb0 ; func_00540fb0
0053fb1c mov dword ptr [ebp - 4], 2
0053fb23 lea eax, [ebp - 0x3c]
0053fb26 push eax
0053fb27 mov ecx, dword ptr [ebp - 0x58]
0053fb2a add ecx, 0x28
0053fb2d call 0x540ce0 ; func_00540ce0
0053fb32 sub eax, 1
0053fb35 neg eax
0053fb37 sbb eax, eax
0053fb39 add eax, 1
0053fb3c mov byte ptr [ebp - 0x31], al
0053fb3f mov dword ptr [ebp - 4], 0xffffffff
0053fb46 lea ecx, [ebp - 0x3c]
0053fb49 call 0x541030 ; ??1?$ctype@D@std@@MAE@XZ
0053fb4e movzx ecx, byte ptr [ebp - 0x31]
0053fb52 test ecx, ecx
0053fb54 je 0x53fb8b
0053fb56 mov edx, dword ptr [ebp + 8]
0053fb59 push edx
0053fb5a lea ecx, [ebp - 0x44]
0053fb5d call 0x540fb0 ; func_00540fb0
0053fb62 mov dword ptr [ebp - 4], 3
0053fb69 lea eax, [ebp - 0x44]
0053fb6c push eax
0053fb6d lea ecx, [ebp - 0x50]
0053fb70 push ecx
0053fb71 mov ecx, dword ptr [ebp - 0x58]
0053fb74 add ecx, 0x48
0053fb77 call 0x540b10 ; func_00540b10
0053fb7c mov dword ptr [ebp - 4], 0xffffffff
0053fb83 lea ecx, [ebp - 0x44]
0053fb86 call 0x541030 ; ??1?$ctype@D@std@@MAE@XZ
0053fb8b lea edx, [ebp - 0x10]
0053fb8e push edx
0053fb8f mov ecx, dword ptr [ebp + 8]
0053fb92 call 0x71f210 ; ?GetWriteOffset@BitStream@RakNet@@QBEHXZ
0053fb97 add eax, 0x20
0053fb9a mov ecx, eax
0053fb9c call 0x4e6c00 ; ?createStrongPtr@?$WeakReferenceCountedPointer@VMaterialBase@PlayerNativeMaterial@@@G3D@@Q
0053fba1 mov dword ptr [ebp - 4], 4
0053fba8 lea ecx, [ebp - 0x10]
0053fbab call 0x402410 ; func_00402410
0053fbb0 movzx eax, al
0053fbb3 test eax, eax
0053fbb5 je 0x53fbd1
0053fbb7 push ecx
0053fbb8 mov ecx, esp
0053fbba mov dword ptr [ebp - 0x54], esp
0053fbbd lea edx, [ebp - 0x10]
0053fbc0 push edx
0053fbc1 call 0x5410d0 ; func_005410d0
0053fbc6 mov dword ptr [ebp - 0x5c], eax
0053fbc9 mov ecx, dword ptr [ebp - 0x58]
0053fbcc call 0x5400f0 ; func_005400f0
0053fbd1 mov eax, dword ptr [ebp + 8]
0053fbd4 push eax
0053fbd5 mov ecx, dword ptr [ebp - 0x58]
0053fbd8 call 0x53f470 ; func_0053f470
0053fbdd mov dword ptr [ebp - 4], 0xffffffff
0053fbe4 lea ecx, [ebp - 0x10]
0053fbe7 call 0x502a70 ; ?zeroPointer@?$ReferenceCountedPointer@VVertexAndPixelShader@G3D@@@G3D@@AAEXXZ
0053fbec mov ecx, dword ptr [ebp - 0xc]
0053fbef mov dword ptr fs:[0], ecx
0053fbf6 pop ecx
0053fbf7 mov esp, ebp
0053fbf9 pop ebp
0053fbfa ret 8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_00540fb0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, int a1);
fn_00540ce0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int a1);
fn_00540b10: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_00540b10(void* self, int unusedEdx, int a1, int a2);
fn_0053f340: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0053f340(void* self, int unusedEdx, int a1);
fn_00402410: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
fn_005410d0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_005410d0(void* self, int unusedEdx, int a1);
fn_005400f0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_005400f0(void* self, int unusedEdx, int a1);
fn_0053f470: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_0053f470(void* self, int unusedEdx, int a1);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-cl: 50727
// roc-flags: /Od /Ob0 /GS /EHsc /MD
#pragma optimize("", off)
#pragma strict_gs_check(on)

struct Node;
struct Owner;

struct Handle {
    void* value;
    Handle(const Handle&);
    ~Handle();
    bool valid() const;
};

struct HandleSource {
    Handle get();
};

struct Owner {
    char padding[32];
    HandleSource source;
};

struct Node {
    Owner* getOwner();
};

struct Key {
    void* value;
    void* control;
    Key(Node*);
    ~Key();
};

struct InsertResult {
    void* first;
    void* second;
    bool inserted;
};

struct Container {
    char storage[32];
    unsigned int erase(const Key&);
    InsertResult insert(const Key&);
};

struct S {
    char padding[40];
    Container active;
    Container inactive;

    void activate(Node*);
    void deactivate(Node*);
    void process(Handle);
    void f(Node*, bool);
};

void S::f(Node* node, bool enabled)
{
    if (enabled) {
        bool erased;
        {
            Key key(node);
            erased = inactive.erase(key) == 1;
        }
        if (erased) {
            Key key(node);
            InsertResult result = active.insert(key);
        }
        activate(node);
        return;
    }

    {
        bool erased;
        {
            Key key(node);
            erased = active.erase(key) == 1;
        }
        if (erased) {
            Key key(node);
            InsertResult result = inactive.insert(key);
        }
    }

    Handle handle = node->getOwner()->source.get();
    if (handle.valid())
        process(handle);
    deactivate(node);
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 0.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0053fa50 429 bytes unit=RBX::RenderBase::AggregatingSceneManager

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: No native declarations found for the named callees at
// 0x00541030, 0x0071f210, 0x004e6c00, or 0x00502a70.
// Their required types and layouts remain unresolved, so a linkable,
// byte-exact implementation cannot be established from this evidence.

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.