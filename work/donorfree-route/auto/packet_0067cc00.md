You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0067cc00 at 0x0067cc00   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0067cc00 sub esp, 0x14
0067cc03 push ebx
0067cc04 mov ebx, dword ptr [esp + 0x20]
0067cc08 push ebp
0067cc09 mov ebp, dword ptr [esp + 0x28]
0067cc0d mov eax, ebp
0067cc0f sub eax, ebx
0067cc11 sar eax, 3
0067cc14 cdq
0067cc15 sub eax, edx
0067cc17 push esi
0067cc18 sar eax, 1
0067cc1a lea esi, [ebx + eax*8]
0067cc1d push edi
0067cc1e lea eax, [ebp - 8]
0067cc21 push eax
0067cc22 push esi
0067cc23 push ebx
0067cc24 call 0x67ca50 ; ??$_Median@PAN@std@@YAXPAN00@Z
0067cc29 add esp, 0xc
0067cc2c lea edi, [esi + 8]
0067cc2f cmp ebx, esi
0067cc31 jae 0x67cc54
0067cc33 fld dword ptr [esi + 4]
0067cc36 fcomp dword ptr [esi - 4]
0067cc39 fnstsw ax
0067cc3b test ah, 0x41
0067cc3e je 0x67cc54
0067cc40 fld dword ptr [esi - 4]
0067cc43 fcomp dword ptr [esi + 4]
0067cc46 fnstsw ax
0067cc48 test ah, 0x41
0067cc4b je 0x67cc54
0067cc4d sub esi, 8
0067cc50 cmp ebx, esi
0067cc52 jb 0x67cc33
0067cc54 mov eax, ebp
0067cc56 sub eax, edi
0067cc58 add eax, 7
0067cc5b cdq
0067cc5c and edx, 7
0067cc5f add eax, edx
0067cc61 sar eax, 3
0067cc64 cmp eax, 4
0067cc67 jl 0x67ccea
0067cc6d lea ecx, [ecx]
0067cc70 fld dword ptr [esi + 4]
0067cc73 fcomp dword ptr [edi + 4]
0067cc76 fnstsw ax
0067cc78 test ah, 0x41
0067cc7b je 0x67cd20
0067cc81 fld dword ptr [edi + 4]
0067cc84 fcomp dword ptr [esi + 4]
0067cc87 fnstsw ax
0067cc89 test ah, 0x41
0067cc8c je 0x67cd20
0067cc92 fld dword ptr [esi + 4]
0067cc95 fcomp dword ptr [edi + 0xc]
0067cc98 fnstsw ax
0067cc9a test ah, 0x41
0067cc9d je 0x67cd13
0067cc9f fld dword ptr [edi + 0xc]
0067cca2 fcomp dword ptr [esi + 4]
0067cca5 fnstsw ax
0067cca7 test ah, 0x41
0067ccaa je 0x67cd13
0067ccac fld dword ptr [esi + 4]
0067ccaf fcomp dword ptr [edi + 0x14]
0067ccb2 fnstsw ax
0067ccb4 test ah, 0x41
0067ccb7 je 0x67cd18
0067ccb9 fld dword ptr [edi + 0x14]
0067ccbc fcomp dword ptr [esi + 4]
0067ccbf fnstsw ax
0067ccc1 test ah, 0x41
0067ccc4 je 0x67cd18
0067ccc6 fld dword ptr [esi + 4]
0067ccc9 fcomp dword ptr [edi + 0x1c]
0067cccc fnstsw ax
0067ccce test ah, 0x41
0067ccd1 je 0x67cd1d
0067ccd3 fld dword ptr [edi + 0x1c]
0067ccd6 fcomp dword ptr [esi + 4]
0067ccd9 fnstsw ax
0067ccdb test ah, 0x41
0067ccde je 0x67cd1d
0067cce0 add edi, 0x20
0067cce3 lea ecx, [ebp - 0x18]
0067cce6 cmp edi, ecx
0067cce8 jl 0x67cc70
0067ccea cmp edi, ebp
0067ccec jae 0x67cd20
0067ccee mov edi, edi
0067ccf0 fld dword ptr [esi + 4]
0067ccf3 fcomp dword ptr [edi + 4]
0067ccf6 fnstsw ax
0067ccf8 test ah, 0x41
0067ccfb je 0x67cd20
0067ccfd fld dword ptr [edi + 4]
0067cd00 fcomp dword ptr [esi + 4]
0067cd03 fnstsw ax
0067cd05 test ah, 0x41
0067cd08 je 0x67cd20
0067cd0a add edi, 8
0067cd0d cmp edi, ebp
0067cd0f jb 0x67ccf0
0067cd11 jmp 0x67cd20
0067cd13 add edi, 8
0067cd16 jmp 0x67cd20
0067cd18 add edi, 0x10
0067cd1b jmp 0x67cd20
0067cd1d add edi, 0x18
0067cd20 mov ebx, esi
0067cd22 mov ecx, edi
0067cd24 mov dword ptr [esp + 0x10], ebx
0067cd28 jmp 0x67cd30
0067cd2a lea ebx, [ebx]
0067cd30 mov eax, dword ptr [esp + 0x30]
0067cd34 sub eax, ecx
0067cd36 add eax, 7
0067cd39 cdq
0067cd3a and edx, 7
0067cd3d add eax, edx
0067cd3f sar eax, 3
0067cd42 cmp eax, 4
0067cd45 jl 0x67ce7f
0067cd4b jmp 0x67cd50
0067cd4d lea ecx, [ecx]
0067cd50 fld dword ptr [ecx + 4]
0067cd53 fcomp dword ptr [esi + 4]
0067cd56 fnstsw ax
0067cd58 test ah, 0x41
0067cd5b je 0x67cd8f
0067cd5d fld dword ptr [esi + 4]
0067cd60 fcomp dword ptr [ecx + 4]
0067cd63 fnstsw ax
0067cd65 test ah, 0x41
0067cd68 je 0x67ced8
0067cd6e mov eax, edi
0067cd70 add edi, 8
0067cd73 cmp eax, ecx
0067cd75 je 0x67cd8f
0067cd77 mov ebp, dword ptr [ecx]
0067cd79 mov edx, dword ptr [eax]
0067cd7b mov ebx, dword ptr [eax + 4]
0067cd7e mov dword ptr [eax], ebp
0067cd80 mov ebp, dword ptr [ecx + 4]
0067cd83 mov dword ptr [eax + 4], ebp
0067cd86 mov dword ptr [ecx + 4], ebx
0067cd89 mov ebx, dword ptr [esp + 0x10]
0067cd8d mov dword ptr [ecx], edx
0067cd8f fld dword ptr [ecx + 0xc]
0067cd92 fcomp dword ptr [esi + 4]
0067cd95 fnstsw ax
0067cd97 test ah, 0x41
0067cd9a je 0x67cdd9
0067cd9c fld dword ptr [esi + 4]
0067cd9f fcomp dword ptr [ecx + 0xc]
0067cda2 fnstsw ax
0067cda4 test ah, 0x41
0067cda7 je 0x67cecb
0067cdad mov eax, edi
0067cdaf lea edx, [ecx + 8]
0067cdb2 add edi, 8
0067cdb5 cmp eax, edx
0067cdb7 je 0x67cdd9
0067cdb9 mov ebp, dword ptr [eax + 4]
0067cdbc mov ebx, dword ptr [eax]
0067cdbe mov dword ptr [esp + 0x18], ebp
0067cdc2 mov ebp, dword ptr [edx]
0067cdc4 mov dword ptr [eax], ebp
0067cdc6 mov ebp, dword ptr [edx + 4]
0067cdc9 mov dword ptr [eax + 4], ebp
0067cdcc mov eax, dword ptr [esp + 0x18]
0067cdd0 mov dword ptr [edx], ebx
0067cdd2 mov ebx, dword ptr [esp + 0x10]
0067cdd6 mov dword ptr [edx + 4], eax
0067cdd9 fld dword ptr [ecx + 0x14]
0067cddc fcomp dword ptr [esi + 4]
0067cddf fnstsw ax
0067cde1 test ah, 0x41
0067cde4 je 0x67ce23
0067cde6 fld dword ptr [esi + 4]
0067cde9 fcomp dword ptr [ecx + 0x14]
0067cdec fnstsw ax
0067cdee test ah, 0x41
0067cdf1 je 0x67ced0
0067cdf7 mov eax, edi
0067cdf9 lea edx, [ecx + 0x10]
0067cdfc add edi, 8
0067cdff cmp eax, edx
0067ce01 je 0x67ce23
0067ce03 mov ebp, dword ptr [eax + 4]
0067ce06 mov ebx, dword ptr [eax]
0067ce08 mov dword ptr [esp + 0x18], ebp
0067ce0c mov ebp, dword ptr [edx]
0067ce0e mov dword ptr [eax], ebp
0067ce10 mov ebp, dword ptr [edx + 4]
0067ce13 mov dword ptr [eax + 4], ebp
0067ce16 mov eax, dword ptr [esp + 0x18]
0067ce1a mov dword ptr [edx], ebx
0067ce1c mov ebx, dword ptr [esp + 0x10]
0067ce20 mov dword ptr [edx + 4], eax
0067ce23 fld dword ptr [ecx + 0x1c]
0067ce26 fcomp dword ptr [esi + 4]
0067ce29 fnstsw ax
0067ce2b test ah, 0x41
0067ce2e je 0x67ce6d
0067ce30 fld dword ptr [esi + 4]
0067ce33 fcomp dword ptr [ecx + 0x1c]
0067ce36 fnstsw ax
0067ce38 test ah, 0x41
0067ce3b je 0x67ced5
0067ce41 mov eax, edi
0067ce43 lea edx, [ecx + 0x18]
0067ce46 add edi, 8
0067ce49 cmp eax, edx
0067ce4b je 0x67ce6d
0067ce4d mov ebp, dword ptr [eax + 4]
0067ce50 mov ebx, dword ptr [eax]
0067ce52 mov dword ptr [esp + 0x18], ebp
0067ce56 mov ebp, dword ptr [edx]
0067ce58 mov dword ptr [eax], ebp
0067ce5a mov ebp, dword ptr [edx + 4]
0067ce5d mov dword ptr [eax + 4], ebp
0067ce60 mov eax, dword ptr [esp + 0x18]
0067ce64 mov dword ptr [edx], ebx
0067ce66 mov ebx, dword ptr [esp + 0x10]
0067ce6a mov dword ptr [edx + 4], eax
0067ce6d mov edx, dword ptr [esp + 0x30]
0067ce71 add ecx, 0x20
0067ce74 add edx, -0x18
0067ce77 cmp ecx, edx
0067ce79 jl 0x67cd50
0067ce7f cmp ecx, dword ptr [esp + 0x30]
0067ce83 jae 0x67ced8
0067ce85 fld dword ptr [ecx + 4]
0067ce88 fcomp dword ptr [esi + 4]
0067ce8b fnstsw ax
0067ce8d test ah, 0x41
0067ce90 je 0x67cec0
0067ce92 fld dword ptr [esi + 4]
0067ce95 fcomp dword ptr [ecx + 4]
0067ce98 fnstsw ax
0067ce9a test ah, 0x41
0067ce9d je 0x67ced8
0067ce9f mov eax, edi
0067cea1 add edi, 8
0067cea4 cmp eax, ecx
0067cea6 je 0x67cec0
0067cea8 mov ebp, dword ptr [ecx]
0067ceaa mov edx, dword ptr [eax]
0067ceac mov ebx, dword ptr [eax + 4]
0067ceaf mov dword ptr [eax], ebp
0067ceb1 mov ebp, dword ptr [ecx + 4]
0067ceb4 mov dword ptr [eax + 4], ebp
0067ceb7 mov dword ptr [ecx + 4], ebx
0067ceba mov ebx, dword ptr [esp + 0x10]
0067cebe mov dword ptr [ecx], edx
0067cec0 add ecx, 8
0067cec3 cmp ecx, dword ptr [esp + 0x30]
0067cec7 jb 0x67ce85
0067cec9 jmp 0x67ced8
0067cecb add ecx, 8
0067cece jmp 0x67ced8
0067ced0 add ecx, 0x10
0067ced3 jmp 0x67ced8
0067ced5 add ecx, 0x18
0067ced8 mov ebp, dword ptr [esp + 0x2c]
0067cedc cmp ebx, ebp
0067cede jbe 0x67cf30
0067cee0 lea edx, [ebx - 8]
0067cee3 fld dword ptr [esi + 4]
0067cee6 fcomp dword ptr [edx + 4]
0067cee9 fnstsw ax
0067ceeb test ah, 0x41
0067ceee je 0x67cf1c
0067cef0 fld dword ptr [edx + 4]
0067cef3 fcomp dword ptr [esi + 4]
0067cef6 fnstsw ax
0067cef8 test ah, 0x41
0067cefb je 0x67cf2e
0067cefd sub esi, 8
0067cf00 cmp esi, edx
0067cf02 je 0x67cf1c
0067cf04 mov ebp, dword ptr [edx]
0067cf06 mov eax, dword ptr [esi]
0067cf08 mov ebx, dword ptr [esi + 4]
0067cf0b mov dword ptr [esi], ebp
0067cf0d mov ebp, dword ptr [edx + 4]
0067cf10 mov dword ptr [esi + 4], ebp
0067cf13 mov dword ptr [edx + 4], ebx
0067cf16 mov ebx, dword ptr [esp + 0x10]
0067cf1a mov dword ptr [edx], eax
0067cf1c mov ebp, dword ptr [esp + 0x2c]
0067cf20 sub ebx, 8
0067cf23 sub edx, 8
0067cf26 mov dword ptr [esp + 0x10], ebx
0067cf2a cmp ebp, ebx
0067cf2c jb 0x67cee3
0067cf2e cmp ebx, ebp
0067cf30 jne 0x67cf92
0067cf32 cmp ecx, dword ptr [esp + 0x30]
0067cf36 je 0x67cffe
0067cf3c cmp edi, ecx
0067cf3e je 0x67cf58
0067cf40 cmp esi, edi
0067cf42 je 0x67cf58
0067cf44 mov ebp, dword ptr [edi]
0067cf46 mov eax, dword ptr [esi]
0067cf48 mov edx, dword ptr [esi + 4]
0067cf4b mov dword ptr [esi], ebp
0067cf4d mov ebp, dword ptr [edi + 4]
0067cf50 mov dword ptr [esi + 4], ebp
0067cf53 mov dword ptr [edi], eax
0067cf55 mov dword ptr [edi + 4], edx
0067cf58 mov eax, ecx
0067cf5a mov edx, esi
0067cf5c add edi, 8
0067cf5f add esi, 8
0067cf62 add ecx, 8
0067cf65 cmp edx, eax
0067cf67 je 0x67cd30
0067cf6d mov ebp, dword ptr [edx + 4]
0067cf70 mov ebx, dword ptr [edx]
0067cf72 mov dword ptr [esp + 0x20], ebp
0067cf76 mov ebp, dword ptr [eax]
0067cf78 mov dword ptr [edx], ebp
0067cf7a mov ebp, dword ptr [eax + 4]
0067cf7d mov dword ptr [edx + 4], ebp
0067cf80 mov edx, dword ptr [esp + 0x20]
0067cf84 mov dword ptr [eax], ebx
0067cf86 mov ebx, dword ptr [esp + 0x10]
0067cf8a mov dword ptr [eax + 4], edx
0067cf8d jmp 0x67cd30
0067cf92 sub ebx, 8
0067cf95 mov dword ptr [esp + 0x10], ebx
0067cf99 cmp ecx, dword ptr [esp + 0x30]
0067cf9d jne 0x67cfde
0067cf9f sub esi, 8
0067cfa2 cmp ebx, esi
0067cfa4 je 0x67cfba
0067cfa6 mov ebp, dword ptr [esi]
0067cfa8 mov eax, dword ptr [ebx]
0067cfaa mov edx, dword ptr [ebx + 4]
0067cfad mov dword ptr [ebx], ebp
0067cfaf mov ebp, dword ptr [esi + 4]
0067cfb2 mov dword ptr [ebx + 4], ebp
0067cfb5 mov dword ptr [esi], eax
0067cfb7 mov dword ptr [esi + 4], edx
0067cfba sub edi, 8
0067cfbd cmp esi, edi
0067cfbf je 0x67cd30
0067cfc5 mov ebp, dword ptr [edi]
0067cfc7 mov eax, dword ptr [esi]
0067cfc9 mov edx, dword ptr [esi + 4]
0067cfcc mov dword ptr [esi], ebp
0067cfce mov ebp, dword ptr [edi + 4]
0067cfd1 mov dword ptr [esi + 4], ebp
0067cfd4 mov dword ptr [edi], eax
0067cfd6 mov dword ptr [edi + 4], edx
0067cfd9 jmp 0x67cd30
0067cfde cmp ecx, ebx
0067cfe0 je 0x67cff6
0067cfe2 mov ebp, dword ptr [ebx]
0067cfe4 mov eax, dword ptr [ecx]
0067cfe6 mov edx, dword ptr [ecx + 4]
0067cfe9 mov dword ptr [ecx], ebp
0067cfeb mov ebp, dword ptr [ebx + 4]
0067cfee mov dword ptr [ecx + 4], ebp
0067cff1 mov dword ptr [ebx], eax
0067cff3 mov dword ptr [ebx + 4], edx
0067cff6 add ecx, 8
0067cff9 jmp 0x67cd30
0067cffe mov eax, dword ptr [esp + 0x28]
0067d002 mov dword ptr [eax + 4], edi
0067d005 pop edi
0067d006 mov dword ptr [eax], esi
0067d008 pop esi
0067d009 pop ebp
0067d00a pop ebx
0067d00b add esp, 0x14
0067d00e ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
[{'source': 'C:\\Users\\colin\\RoConstruct\\rebuild\\2008-06\\native-classes\\AutoRecover_0067cc00.cpp', 'error': 'inputs changed during compile; rerun'}]
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <algorithm>

// INFERRED: 8-byte element ordered by the float at +4 (fld dword [e+4]); the
// callee name says double*, but the compares are 32-bit float loads.
struct Elem {
    int a;
    float key;
};

struct ElemPair {
    Elem* first;
    Elem* second;
};

static inline bool lessE(const Elem& x, const Elem& y) { return x.key < y.key; }

extern "C" void fn_0067ca50(Elem* a, Elem* b, Elem* c); // ?$_Median@PAN@std@@YAXPAN00@Z

// std::_Unguarded_partition(first, last) with hidden pair return (cdecl).
extern "C" ElemPair fn_0067cc00(Elem* first, Elem* last)
{
    Elem* mid = first + (last - first) / 2;
    fn_0067ca50(first, mid, last - 1);

    Elem* pfirst = mid;
    Elem* plast = pfirst + 1;

    while (first < pfirst && !lessE(*(pfirst - 1), *mid) && !lessE(*mid, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !lessE(*plast, *mid) && !lessE(*mid, *plast))
        ++plast;

    Elem* gfirst = plast;
    Elem* glast = pfirst;

    for (;;) {
        for (; gfirst < last; ++gfirst) {
            if (lessE(*mid, *gfirst))
                continue;
            if (lessE(*gfirst, *mid))
                break;
            std::iter_swap(plast, gfirst);
            ++plast;
        }
        for (; first < glast; --glast) {
            if (lessE(*(glast - 1), *mid))
                continue;
            if (lessE(*mid, *(glast - 1)))
                break;
            --pfirst;
            std::iter_swap(pfirst, glast - 1);
        }
        if (glast == first && gfirst == last) {
            ElemPair r = { pfirst, plast };
            return r;
        }
        if (glast == first) {
            if (plast != gfirst)
                std::iter_swap(pfirst, plast);
            ++plast;
            std::iter_swap(pfirst, gfirst);
            ++pfirst;
            ++gfirst;
        } else if (gfirst == last) {
            --glast;
            --pfirst;
            std::iter_swap(glast, pfirst);
            std::iter_swap(pfirst, --plast);
        } else {
            std::iter_swap(gfirst, --glast);
            ++gfirst;
        }
    }
}

```
Fix and answer with the full corrected file in one cpp fenced block.