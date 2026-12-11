You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005ce480 at 0x005ce480   (demangled: ?)
Target ABI from its own code: __thiscall, 2 stack argument dword(s) (ret 8). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx, <arg1>, <arg2>)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ce480 sub esp, 0x7c
005ce483 fld dword ptr [0x828b60]
005ce489 push ebx
005ce48a push esi
005ce48b fstp dword ptr [esp + 8]
005ce48f mov esi, dword ptr [esp + 0x88]
005ce496 push 2
005ce498 lea eax, [esp + 0x1c]
005ce49c mov ebx, ecx
005ce49e push eax
005ce49f mov ecx, esi
005ce4a1 call 0x513240 ; ?getColumn@Matrix3@G3D@@QBE?AVVector3@2@H@Z
005ce4a6 fld dword ptr [eax + 4]
005ce4a9 fld dword ptr [esp + 8]
005ce4ad fmul st(1), st(0)
005ce4af fld dword ptr [eax + 8]
005ce4b2 fmul st(1)
005ce4b4 fld dword ptr [eax]
005ce4b6 fmulp st(2)
005ce4b8 fxch st(2)
005ce4ba fabs
005ce4bc fcomp qword ptr [0x8283a0]
005ce4c2 fnstsw ax
005ce4c4 test ah, 0x41
005ce4c7 jne 0x5ce516
005ce4c9 fstp st(1)
005ce4cb mov eax, 1
005ce4d0 fstp st(0)
005ce4d2 fldz
005ce4d4 test byte ptr [0x96efa8], al
005ce4da jne 0x5ce4f8
005ce4dc or dword ptr [0x96efa8], eax
005ce4e2 fst dword ptr [0x96ef9c]
005ce4e8 fstp dword ptr [0x96efa0]
005ce4ee fld1
005ce4f0 fstp dword ptr [0x96efa4]
005ce4f6 jmp 0x5ce4fa
005ce4f8 fstp st(0)
005ce4fa fld dword ptr [0x96ef9c]
005ce500 fchs
005ce502 fld dword ptr [0x96efa0]
005ce508 fchs
005ce50a fld dword ptr [0x96efa4]
005ce510 fchs
005ce512 fxch st(2)
005ce514 jmp 0x5ce538
005ce516 fld st(0)
005ce518 fmul st(1)
005ce51a fld st(2)
005ce51c fmul st(3)
005ce51e faddp st(1)
005ce520 fsqrt
005ce522 fld1
005ce524 fdivrp st(1)
005ce526 fld st(0)
005ce528 fmulp st(2)
005ce52a fld dword ptr [0x8135c4]
005ce530 fmul st(1)
005ce532 fxch st(1)
005ce534 fmulp st(3)
005ce536 fxch st(1)
005ce538 fstp dword ptr [esp + 0xc]
005ce53c lea ecx, [esp + 0x54]
005ce540 fstp dword ptr [esp + 0x10]
005ce544 fstp dword ptr [esp + 0x14]
005ce548 call 0x4782d0 ; ??0CoordinateFrame@G3D@@QAE@XZ
005ce54d lea ecx, [esp + 0xc]
005ce551 push ecx
005ce552 lea ecx, [esp + 0x58]
005ce556 call 0x518e20 ; ?lookAt@CoordinateFrame@G3D@@QAEXABVVector3@2@@Z
005ce55b fldz
005ce55d sub esp, 0xc
005ce560 fstp dword ptr [esp + 8]
005ce564 fld dword ptr [0x83a6e8]
005ce56a lea edx, [esp + 0x30]
005ce56e fstp dword ptr [esp + 4]
005ce572 fld dword ptr [0x8271b0]
005ce578 fstp dword ptr [esp]
005ce57b push edx
005ce57c call 0x513cc0 ; ?fromEulerAnglesZXY@Matrix3@G3D@@SA?AV12@MMM@Z
005ce581 add esp, 0x10
005ce584 push eax
005ce585 lea ecx, [esp + 0x58]
005ce589 call 0x5133c0 ; ??XMatrix3@G3D@@QAEAAV01@ABV01@@Z
005ce58e fld dword ptr [0x828b60]
005ce594 push 2
005ce596 fstp dword ptr [esp + 0xc]
005ce59a lea eax, [esp + 0x1c]
005ce59e push eax
005ce59f lea ecx, [esp + 0x5c]
005ce5a3 call 0x513240 ; ?getColumn@Matrix3@G3D@@QBE?AVVector3@2@H@Z
005ce5a8 fld dword ptr [eax]
005ce5aa fld dword ptr [esp + 8]
005ce5ae add esi, 0x24
005ce5b1 fmul st(1), st(0)
005ce5b3 push esi
005ce5b4 fld dword ptr [eax + 4]
005ce5b7 lea ecx, [esp + 0x58]
005ce5bb fmul st(1)
005ce5bd fld dword ptr [eax + 8]
005ce5c0 fmulp st(2)
005ce5c2 fxch st(2)
005ce5c4 fst dword ptr [esp + 0x10]
005ce5c8 fxch st(2)
005ce5ca fst dword ptr [esp + 0x14]
005ce5ce fxch st(1)
005ce5d0 fst dword ptr [esp + 0x18]
005ce5d4 fld dword ptr [0x827490]
005ce5da fmul st(3), st(0)
005ce5dc fmul st(2), st(0)
005ce5de fmulp st(1)
005ce5e0 fxch st(2)
005ce5e2 fadd dword ptr [esi]
005ce5e4 fld dword ptr [esi + 4]
005ce5e7 faddp st(2)
005ce5e9 fld dword ptr [esi + 8]
005ce5ec faddp st(3)
005ce5ee fstp dword ptr [esp + 0x7c]
005ce5f2 fstp dword ptr [esp + 0x80]
005ce5f9 fstp dword ptr [esp + 0x84]
005ce600 call 0x518e20 ; ?lookAt@CoordinateFrame@G3D@@QAEXABVVector3@2@@Z
005ce605 cmp dword ptr [ebx + 0x1d4], 0
005ce60c je 0x5ce638
005ce60e push 0x979ab0
005ce613 mov ecx, ebx
005ce615 mov dword ptr [ebx + 0x1d4], 0
005ce61f call 0x40db00 ; ?raisePropertyChanged@Instance@RBX@@QAEXABVPropertyDescriptor@Reflection@2@@Z
005ce624 mov ecx, ebx
005ce626 call 0x5cbf50 ; func_005cbf50
005ce62b test eax, eax
005ce62d je 0x5ce638
005ce62f mov edx, dword ptr [eax]
005ce631 mov ecx, eax
005ce633 mov eax, dword ptr [edx + 0xc]
005ce636 call eax
005ce638 push edi
005ce639 call 0x513e20 ; ?identity@Matrix3@G3D@@SAABV12@XZ
005ce63e push eax
005ce63f lea ecx, [esp + 0x2c]
005ce643 call 0x513220 ; ??4Matrix3@G3D@@QAEAAV01@ABV01@@Z
005ce648 fld dword ptr [esi]
005ce64a fstp dword ptr [esp + 0x4c]
005ce64e lea ecx, [esp + 0x28]
005ce652 fld dword ptr [esi + 4]
005ce655 push ecx
005ce656 fstp dword ptr [esp + 0x54]
005ce65a mov ecx, ebx
005ce65c fld dword ptr [esi + 8]
005ce65f fstp dword ptr [esp + 0x58]
005ce663 call 0x5cdf00 ; ?setCameraFocus@Camera@RBX@@QAEXABVCoordinateFrame@G3D@@@Z
005ce668 fld dword ptr [esp + 0x7c]
005ce66c lea eax, [ebx + 0x174]
005ce672 mov edi, eax
005ce674 mov ecx, 9
005ce679 lea esi, [esp + 0x58]
005ce67d rep movsd dword ptr es:[edi], dword ptr [esi]
005ce67f fstp dword ptr [eax + 0x24]
005ce682 fld dword ptr [esp + 0x80]
005ce689 fstp dword ptr [eax + 0x28]
005ce68c fld dword ptr [esp + 0x84]
005ce693 fstp dword ptr [eax + 0x2c]
005ce696 mov ecx, ebx
005ce698 call 0x5cdf70 ; func_005cdf70
005ce69d mov ecx, ebx
005ce69f call 0x5cbf50 ; func_005cbf50
005ce6a4 pop edi
005ce6a5 test eax, eax
005ce6a7 je 0x5ce6c7
005ce6a9 mov edx, dword ptr [esp + 0x8c]
005ce6b0 push 0
005ce6b2 push edx
005ce6b3 mov edx, dword ptr [eax]
005ce6b5 sub esp, 0x18
005ce6b8 mov ecx, eax
005ce6ba mov eax, dword ptr [edx + 0x10]
005ce6bd push esp
005ce6be call eax
005ce6c0 mov ecx, ebx
005ce6c2 call 0x5ce0d0 ; ?zoomExtents@Camera@RBX@@QAEXVExtents@2@ABVRect2D@G3D@@W4ZoomType@12@@Z
005ce6c7 mov ecx, ebx
005ce6c9 call 0x5cdf70 ; func_005cdf70
005ce6ce pop esi
005ce6cf pop ebx
005ce6d0 add esp, 0x7c
005ce6d3 ret 8
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_005cbf50: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_005cbf50(void* self, int unusedEdx);
fn_005cdf70: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_005cdf70(void* self, int unusedEdx);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from rbxgs roc_unit_0615eda839f81e91.cpp. Reproduce that vendor implementation (same statements, same inlining) as this function.
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by colin
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// roc-lib: rbxgs roc_unit_0615eda839f81e91.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous draft compiled but is only 46.4% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 005ce480 598 bytes unit=RBX::Camera
candidate @fn_005ce480@16 731 bytes: first divergence at insn 0 (005ce480)
--- target
+++ candidate
@@ -1,10 +1,11 @@
-sub esp, 0x7c
+sub esp, 0x8c
 fld dword ptr [0]
 push ebx
 push esi
-fstp dword ptr [esp + 8]
-mov esi, dword ptr [esp + 0x88]
+fstp dword ptr [esp + 0x24]
+mov esi, dword ptr [esp + 0x98]
+push edi
 push 2
-lea eax, [esp + 0x1c]
+lea eax, [esp + 0x30]
 mov ebx, ecx
 push eax
@@ -12,22 +13,28 @@
 call <out>
 fld dword ptr [eax + 4]
-fld dword ptr [esp + 8]
-fmul st(1), st(0)
+fld dword ptr [esp + 0x28]
+fld st(0)
+fmulp st(2)
+fxch st(1)
+fstp dword ptr [esp + 0xc]
 fld dword ptr [eax + 8]
 fmul st(1)
-fld dword ptr [eax]
-fmulp st(2)
-fxch st(2)
+fstp dword ptr [esp + 0x28]
+fmul dword ptr [eax]
+fstp dword ptr [esp + 0x1c]
+fld dword ptr [esp + 0x28]
+fstp dword ptr [esp + 0x24]
+fld dword ptr [esp + 0xc]
 fabs 
+fstp dword ptr [esp + 0xc]
+fld dword ptr [esp + 0xc]
 fcomp qword ptr [0]
 fnstsw ax
+fldz 
 test ah, 0x41
-jne 0x5ce516
-fstp st(1)
+jne 0x5ce554
 mov eax, 1
-fstp st(0)
-fldz 
 test byte ptr [0], al
-jne 0x5ce4f8
+jne 0x5ce518
 or dword ptr [0], eax
 fst dword ptr [0]
@@ -35,37 +42,37 @@
 fld1 
 fstp dword ptr [0]
-jmp 0x5ce4fa
+jmp 0x5ce51a
 fstp st(0)
 fld dword ptr [0]
 fchs 
+fstp dword ptr [esp + 0x10]
 fld dword ptr [0]
 fchs 
+fstp dword ptr [esp + 0x14]
 fld dword ptr [0]
 fchs 
-fxch st(2)
-jmp 0x5ce538
-fld st(0)
-fmul st(1)
-fld st(2)
-fmul st(3)
-faddp st(1)
-fsqrt 
-fld1 
-fdivrp st(1)
-fld st(0)
-fmulp st(2)
-fld dword ptr [0]
-fmul st(1)
-fxch st(1)
-fmulp st(3)
-fxch st(1)
-fstp dword ptr [esp + 0xc]
-lea ecx, [esp + 0x54]
-fstp dword ptr [esp + 0x10]
-fstp dword ptr [esp + 0x14]
-call <out>
-lea ecx, [esp + 0xc]
-push ecx
-lea ecx, [esp + 0x58]
+fstp dword ptr [esp + 0x18]
+fld dword ptr [esp + 0x10]
+fstp dword ptr [esp + 0x1c]
+fld dword ptr [esp + 0x14]
+fstp dword ptr [esp + 0x20]
+fld dword ptr [esp + 0x18]
+jmp 0x5ce576
+lea ecx, [esp + 0x2c]
+fstp dword ptr [esp + 0x20]
+push ecx
+lea ecx, [esp + 0x20]
+call <out>
+fld dword ptr [eax]
+fstp dword ptr [esp + 0x1c]
+fld dword ptr [eax + 4]
+fstp dword ptr [esp + 0x20]
+fld dword ptr [eax + 8]
+lea ecx, [esp + 0x38]
+fstp dword ptr [esp + 0x24]
+call <out>
+lea edx, [esp + 0x1c]
+push edx
+lea ecx, [esp + 0x3c]
 call <out>
 fldz 
@@ -73,113 +80,133 @@
 fstp dword ptr [esp + 8]
 fld dword ptr [0]
-lea edx, [esp + 0x30]
+lea eax, [esp + 0x74]
 fstp dword ptr [esp + 4]
 fld dword ptr [0]
 fstp dword ptr [esp]
-push edx
+push eax
 call <out>
 add esp, 0x10
 push eax
-lea ecx, [esp + 0x58]
+lea ecx, [esp + 0x3c]
 call <out>
 fld dword ptr [0]
 push 2
-fstp dword ptr [esp + 0xc]
-lea eax, [esp + 0x1c]
-push eax
-lea ecx, [esp + 0x5c]
+fstp dword ptr [esp + 0x10]
+lea ecx, [esp + 0x30]
+push ecx
+lea ecx, [esp + 0x40]
 call <out>
 fld dword ptr [eax]
-fld dword ptr [esp + 8]
+fld dword ptr [esp + 0xc]
 add esi, 0x24
-fmul st(1), st(0)
+fld st(0)
 push esi
+fmulp st(2)
+lea ecx, [esp + 0x3c]
+fxch st(1)
+fstp dword ptr [esp + 0x14]
 fld dword ptr [eax + 4]
-lea ecx, [esp + 0x58]
 fmul st(1)
-fld dword ptr [eax + 8]
-fmulp st(2)
-fxch st(2)
-fst dword ptr [esp + 0x10]
-fxch st(2)
-fst dword ptr [esp + 0x14]
+fstp dword ptr [esp + 0x18]
+fmul dword ptr [eax + 8]
+fstp dword ptr [esp + 0x1c]
+fld dword ptr [esp + 0x14]
+fst dword ptr [esp + 0x20]
+fld dword ptr [esp + 0x18]
+fst dword ptr [esp + 0x24]
+fld dword ptr [esp + 0x1c]
+fst dword ptr [esp + 0x28]
+fld qword ptr [0]
+fmul st(3), st(0)
+fxch st(3)
+fstp dword ptr [esp + 0x14]
 fxch st(1)
-fst dword ptr [esp + 0x18]
-fld dword ptr [0]
-fmul st(3), st(0)
-fmul st(2), st(0)
+fmul st(2)
+fstp dword ptr [esp + 0x18]
 fmulp st(1)
-fxch st(2)
-fadd dword ptr [esi]
+fstp dword ptr [esp + 0x1c]
+fld dword ptr [esi]
+fadd dword ptr [esp + 0x14]
+fstp dword ptr [esp + 0x30]
 fld dword ptr [esi + 4]
-faddp st(2)
+fadd dword ptr [esp + 0x18]
+fstp dword ptr [esp + 0x34]
 fld dword ptr [esi + 8]
-faddp st(3)
-fstp dword ptr [esp + 0x7c]
-fstp dword ptr [esp + 0x80]
-fstp dword ptr [esp + 0x84]
+fadd dword ptr [esp + 0x1c]
+fstp dword ptr [esp + 0x38]
+fld dword ptr [esp + 0x30]
+fstp dword ptr [esp + 0x60]
+fld dword ptr [esp + 0x34]
+fstp dword ptr [esp + 0x64]
+fld dword ptr [esp + 0x38]
+fstp dword ptr [esp + 0x68]
 call <out>
 cmp dword ptr [ebx + 0x1d4], 0
-je 0x5ce638
+je 0x5ce6ac
 push 0
 mov ecx, ebx
 mov dword ptr [ebx + 0x1d4], 0
 call <out>
+xor edx, edx
 mov ecx, ebx
 call <out>
 test eax, eax
-je 0x5ce638
+je 0x5ce6ac
 mov edx, dword ptr [eax]
 mov ecx, eax
 mov eax, dword ptr [edx + 0xc]
 call eax
-push edi
-call <out>
-push eax
-lea ecx, [esp + 0x2c]
+call <out>
+push eax
+lea ecx, [esp + 0x6c]
 call <out>
 fld dword ptr [esi]
-fstp dword ptr [esp + 0x4c]
-lea ecx, [esp + 0x28]
+fstp dword ptr [esp + 0x8c]
+lea ecx, [esp + 0x68]
 fld dword ptr [esi + 4]
 push ecx
-fstp dword ptr [esp + 0x54]
+fstp dword ptr [esp + 0x94]
 mov ecx, ebx
 fld dword ptr [esi + 8]
-fstp dword ptr [esp + 0x58]
-call <out>
-fld dword ptr [esp +
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8datamodel/Camera.h"
#include "v8datamodel/ICameraOwner.h"

// INFERRED: Address denotes a Camera property descriptor.
extern char g_00979ab0;

extern "C" RBX::ICameraOwner* __fastcall fn_005cbf50(void* self, int unusedEdx);
extern "C" int __fastcall fn_005cdf70(void* self, int unusedEdx);

// INFERRED: Reconstructed from disassembly; byte match unverified.
extern "C" void __fastcall fn_005ce480(
    RBX::Camera* self, int unusedEdx,
    const G3D::CoordinateFrame& modelCoord, const G3D::Rect2D& viewPort)
{
    G3D::Vector3 look = modelCoord.lookVector();

    if (fabs(look.y) > 0.95)
        look = -G3D::Vector3::unitZ();
    else
    {
        look.y = 0;
        look = look.direction();
    }

    G3D::CoordinateFrame lookCoord;
    lookCoord.lookAt(look);
    lookCoord.rotation *= G3D::Matrix3::fromEulerAnglesZXY(
        G3D::toRadians(45), G3D::toRadians(35), 0.0f);

    look = lookCoord.lookVector();
    lookCoord.translation = look * 10.0f + modelCoord.translation;
    lookCoord.lookAt(modelCoord.translation);

    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(self) + 0x1d4) != 0)
    {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(self) + 0x1d4) = 0;
        self->raisePropertyChanged(
            *reinterpret_cast<RBX::Reflection::PropertyDescriptor*>(&g_00979ab0));
        if (RBX::ICameraOwner* owner = fn_005cbf50(self, 0))
            owner->cameraMoved();
    }

    self->setCameraFocus(modelCoord.translation);
    *reinterpret_cast<G3D::CoordinateFrame*>(
        reinterpret_cast<char*>(self) + 0x174) = lookCoord;
    fn_005cdf70(self, 0);

    if (RBX::ICameraOwner* owner = fn_005cbf50(self, 0))
        self->zoomExtents(owner->computeCameraOwnerExtents(), viewPort,
                          RBX::Camera::ZOOM_IN_OR_OUT);

    fn_005cdf70(self, 0);
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.