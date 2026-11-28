You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0050eef0 at 0x0050eef0   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0050eef0 sub esp, 0x34
0050eef3 push ebx
0050eef4 mov ebx, dword ptr [esp + 0x4c]
0050eef8 push ebp
0050eef9 mov ebp, dword ptr [esp + 0x4c]
0050eefd cmp ebx, ebp
0050eeff push esi
0050ef00 push edi
0050ef01 mov esi, ebp
0050ef03 jle 0x50ef07
0050ef05 mov esi, ebx
0050ef07 push 0
0050ef09 inc esi
0050ef0a mov dword ptr [esp + 0x34], 0x81975c
0050ef12 call 0x507d00 ; ?free@System@G3D@@SAXPAX@Z
0050ef17 mov eax, esi
0050ef19 imul eax, esi
0050ef1c add eax, eax
0050ef1e add eax, eax
0050ef20 push 1
0050ef22 push eax
0050ef23 mov dword ptr [esp + 0x44], esi
0050ef27 mov dword ptr [esp + 0x48], esi
0050ef2b mov dword ptr [esp + 0x4c], 4
0050ef33 call 0x508b20 ; ?calloc@System@G3D@@SAPAXII@Z
0050ef38 mov dword ptr [esp + 0x40], eax
0050ef3c mov eax, dword ptr [esp + 0x68]
0050ef40 add esp, 0xc
0050ef43 test eax, eax
0050ef45 jne 0x50ef71
0050ef47 mov ecx, dword ptr [esp + 0x50]
0050ef4b mov edx, dword ptr [esp + 0x4c]
0050ef4f push ebx
0050ef50 push ebp
0050ef51 push ecx
0050ef52 mov ecx, dword ptr [esp + 0x54]
0050ef56 push edx
0050ef57 mov eax, esi
0050ef59 sub eax, ebx
0050ef5b push eax
0050ef5c push 0
0050ef5e push ecx
0050ef5f lea edx, [esp + 0x4c]
0050ef63 push edx
0050ef64 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
0050ef69 add esp, 0x20
0050ef6c jmp 0x50f044
0050ef71 cmp eax, 0x5a
0050ef74 je 0x50f010
0050ef7a cmp eax, -0x5a
0050ef7d je 0x50f010
0050ef83 cmp eax, 0xb4
0050ef88 jne 0x50f044
0050ef8e mov eax, dword ptr [esp + 0x48]
0050ef92 mov edi, esi
0050ef94 sub edi, ebx
0050ef96 cmp dword ptr [eax + 0x10], 4
0050ef9a mov dword ptr [esp + 0x28], edi
0050ef9e jne 0x50f044
0050efa4 xor edx, edx
0050efa6 mov dword ptr [esp + 0x10], edx
0050efaa test ebp, ebp
0050efac jle 0x50f044
0050efb2 xor eax, eax
0050efb4 test ebx, ebx
0050efb6 jle 0x50f005
0050efb8 lea edi, [edi + ebx - 1]
0050efbc imul edi, esi
0050efbf mov ecx, esi
0050efc1 neg ecx
0050efc3 add ecx, ecx
0050efc5 sub edi, edx
0050efc7 mov edx, dword ptr [esp + 0x34]
0050efcb add ecx, ecx
0050efcd add edi, ebp
0050efcf lea edx, [edx + edi*4 - 4]
0050efd3 mov edi, dword ptr [esp + 0x50]
0050efd7 mov ebp, dword ptr [esp + 0x48]
0050efdb add edi, eax
0050efdd imul edi, dword ptr [ebp + 8]
0050efe1 add edi, dword ptr [esp + 0x10]
0050efe5 mov ebp, dword ptr [ebp + 4]
0050efe8 add edi, dword ptr [esp + 0x4c]
0050efec inc eax
0050efed mov edi, dword ptr [ebp + edi*4]
0050eff1 mov dword ptr [edx], edi
0050eff3 add edx, ecx
0050eff5 cmp eax, ebx
0050eff7 jl 0x50efd3
0050eff9 mov ebp, dword ptr [esp + 0x54]
0050effd mov edx, dword ptr [esp + 0x10]
0050f001 mov edi, dword ptr [esp + 0x28]
0050f005 inc edx
0050f006 cmp edx, ebp
0050f008 mov dword ptr [esp + 0x10], edx
0050f00c jl 0x50efb2
0050f00e jmp 0x50f044
0050f010 mov ecx, dword ptr [esp + 0x4c]
0050f014 push eax
0050f015 mov eax, dword ptr [esp + 0x54]
0050f019 push ebx
0050f01a push ebp
0050f01b push eax
0050f01c mov eax, dword ptr [esp + 0x58]
0050f020 push ecx
0050f021 mov edx, esi
0050f023 sub edx, ebp
0050f025 push edx
0050f026 push 0
0050f028 push eax
0050f029 lea ecx, [esp + 0x50]
0050f02d push ecx
0050f02e call 0x50e280 ; func_0050e280
0050f033 mov dword ptr [esp + 0x78], ebx
0050f037 mov dword ptr [esp + 0x7c], ebp
0050f03b mov ebx, ebp
0050f03d mov ebp, dword ptr [esp + 0x78]
0050f041 add esp, 0x24
0050f044 mov edx, dword ptr [esp + 0x34]
0050f048 mov eax, esi
0050f04a sub eax, ebx
0050f04c mov dword ptr [esp + 0x10], eax
0050f050 imul eax, esi
0050f053 mov eax, dword ptr [edx + eax*4]
0050f056 mov ecx, dword ptr [esp + 0x34]
0050f05a mov dword ptr [esp + 0x14], eax
0050f05e lea edi, [esi - 1]
0050f061 mov eax, edi
0050f063 imul eax, esi
0050f066 lea edx, [eax + ebp]
0050f069 mov edx, dword ptr [ecx + edx*4 - 4]
0050f06d mov dword ptr [esp + 0x18], edx
0050f071 mov edx, dword ptr [esp + 0x10]
0050f075 test edx, edx
0050f077 jle 0x50f09a
0050f079 mov dword ptr [esp + 0x1c], edx
0050f07d lea ecx, [ecx]
0050f080 mov edx, dword ptr [esp + 0x14]
0050f084 mov dword ptr [ecx], edx
0050f086 lea edx, [esi*4]
0050f08d add ecx, edx
0050f08f sub dword ptr [esp + 0x1c], 1
0050f094 jne 0x50f080
0050f096 mov ecx, dword ptr [esp + 0x34]
0050f09a cmp edi, ebp
0050f09c mov edx, dword ptr [esp + 0x18]
0050f0a0 jl 0x50f0ba
0050f0a2 add eax, edi
0050f0a4 lea ecx, [ecx + eax*4]
0050f0a7 mov eax, edi
0050f0a9 sub eax, ebp
0050f0ab inc eax
0050f0ac lea esp, [esp]
0050f0b0 mov dword ptr [ecx], edx
0050f0b2 sub ecx, 4
0050f0b5 sub eax, 1
0050f0b8 jne 0x50f0b0
0050f0ba fld dword ptr [0x819bac]
0050f0c0 mov eax, dword ptr [esp + 0x14]
0050f0c4 push ecx
0050f0c5 fstp dword ptr [esp]
0050f0c8 push edx
0050f0c9 push eax
0050f0ca lea ecx, [esp + 0x34]
0050f0ce push ecx
0050f0cf call 0x50d3c0 ; func_0050d3c0
0050f0d4 add esp, 0x10
0050f0d7 cmp esi, 1
0050f0da jle 0x50f126
0050f0dc mov eax, dword ptr [esp + 0x34]
0050f0e0 add eax, 4
0050f0e3 lea edx, [esi - 1]
0050f0e6 mov dword ptr [esp + 0x1c], eax
0050f0ea mov dword ptr [esp + 0x18], edx
0050f0ee mov edi, edi
0050f0f0 test edi, edi
0050f0f2 jle 0x50f114
0050f0f4 mov ecx, edi
0050f0f6 jmp 0x50f100
0050f0f8 lea esp, [esp]
0050f0ff nop
0050f100 mov edx, dword ptr [esp + 0x28]
0050f104 mov dword ptr [eax], edx
0050f106 lea edx, [esi*4]
0050f10d add eax, edx
0050f10f sub ecx, 1
0050f112 jne 0x50f100
0050f114 mov eax, dword ptr [esp + 0x1c]
0050f118 add eax, 4
0050f11b sub dword ptr [esp + 0x18], 1
0050f120 mov dword ptr [esp + 0x1c], eax
0050f124 jne 0x50f0f0
0050f126 test esi, esi
0050f128 jle 0x50f1e0
0050f12e mov eax, dword ptr [esp + 0x34]
0050f132 mov ebp, edi
0050f134 inc edi
0050f135 imul edi, esi
0050f138 mov dword ptr [esp + 0x14], eax
0050f13c lea eax, [eax + edi*4 - 4]
0050f140 mov dword ptr [esp + 0x18], esi
0050f144 mov dword ptr [esp + 0x24], ebp
0050f148 mov dword ptr [esp + 0x1c], eax
0050f14c mov dword ptr [esp + 0x28], esi
0050f150 mov edi, 1
0050f155 cmp ebp, edi
0050f157 mov dword ptr [esp + 0x20], edi
0050f15b jle 0x50f1b8
0050f15d fild dword ptr [esp + 0x24]
0050f161 mov ebx, dword ptr [esp + 0x18]
0050f165 fstp dword ptr [esp + 0x24]
0050f169 lea esp, [esp]
0050f170 fild dword ptr [esp + 0x20]
0050f174 mov ecx, dword ptr [esp + 0x1c]
0050f178 mov eax, dword ptr [ecx]
0050f17a mov edx, dword ptr [esp + 0x14]
0050f17e fdiv dword ptr [esp + 0x24]
0050f182 mov ecx, dword ptr [edx]
0050f184 push ecx
0050f185 fld1
0050f187 fsubrp st(1)
0050f189 fstp dword ptr [esp]
0050f18c push eax
0050f18d push ecx
0050f18e lea eax, [esp + 0x38]
0050f192 push eax
0050f193 call 0x50d3c0 ; func_0050d3c0
0050f198 mov edx, dword ptr [esp + 0x3c]
0050f19c mov eax, dword ptr [esp + 0x44]
0050f1a0 lea ecx, [ebx + edi]
0050f1a3 inc edi
0050f1a4 add esp, 0x10
0050f1a7 add ebx, esi
0050f1a9 cmp edi, ebp
0050f1ab mov dword ptr [eax + ecx*4], edx
0050f1ae mov dword ptr [esp + 0x20], edi
0050f1b2 jl 0x50f170
0050f1b4 mov ebx, dword ptr [esp + 0x58]
0050f1b8 add dword ptr [esp + 0x18], esi
0050f1bc sub dword ptr [esp + 0x1c], 4
0050f1c1 lea eax, [esi*4]
0050f1c8 add dword ptr [esp + 0x14], eax
0050f1cc dec ebp
0050f1cd sub dword ptr [esp + 0x28], 1
0050f1d2 mov dword ptr [esp + 0x24], ebp
0050f1d6 jne 0x50f150
0050f1dc mov ebp, dword ptr [esp + 0x54]
0050f1e0 mov eax, dword ptr [esp + 0x5c]
0050f1e4 test eax, eax
0050f1e6 jne 0x50f211
0050f1e8 mov ecx, dword ptr [esp + 0x10]
0050f1ec mov edx, dword ptr [esp + 0x50]
0050f1f0 push ebx
0050f1f1 push ebp
0050f1f2 push ecx
0050f1f3 push eax
0050f1f4 mov eax, dword ptr [esp + 0x5c]
0050f1f8 push edx
0050f1f9 mov edx, dword ptr [esp + 0x5c]
0050f1fd push eax
0050f1fe lea ecx, [esp + 0x48]
0050f202 push ecx
0050f203 push edx
0050f204 call 0x50d530 ; ?pasteSubImage@GImage@G3D@@SA_NAAV12@ABV12@HHHHHH@Z
0050f209 add esp, 0x20
0050f20c jmp 0x50f2c9
0050f211 cmp eax, 0x5a
0050f214 je 0x50f2a1
0050f21a cmp eax, -0x5a
0050f21d je 0x50f2a1
0050f223 cmp eax, 0xb4
0050f228 jne 0x50f2c9
0050f22e mov eax, dword ptr [esp + 0x48]
0050f232 cmp dword ptr [eax + 0x10], 4
0050f236 jne 0x50f2c9
0050f23c xor edx, edx
0050f23e test ebp, ebp
0050f240 jle 0x50f2c9
0050f246 test ebx, ebx
0050f248 jle 0x50f29a
0050f24a mov eax, dword ptr [esp + 0x10]
0050f24e mov ecx, dword ptr [esp + 0x50]
0050f252 imul eax, esi
0050f255 mov edi, dword ptr [esp + 0x34]
0050f259 add eax, edx
0050f25b lea ecx, [ecx + ebx - 1]
0050f25f lea eax, [edi + eax*4]
0050f262 mov dword ptr [esp + 0x5c], ebx
0050f266 mov edi, dword ptr [esp + 0x48]
0050f26a mov ebx, dword ptr [edi + 8]
0050f26d mov edi, dword ptr [edi + 4]
0050f270 imul ebx, ecx
0050f273 sub ebx, edx
0050f275 add ebx, dword ptr [esp + 0x4c]
0050f279 dec ecx
0050f27a add ebx, ebp
0050f27c mov ebp, dword ptr [eax]
0050f27e mov dword ptr [edi + ebx*4 - 4], ebp
0050f282 mov ebp, dword ptr [esp + 0x54]
0050f286 lea edi, [esi*4]
0050f28d add eax, edi
0050f28f sub dword ptr [esp + 0x5c], 1
0050f294 jne 0x50f266
0050f296 mov ebx, dword ptr [esp + 0x58]
0050f29a inc edx
0050f29b cmp edx, ebp
0050f29d jl 0x50f246
0050f29f jmp 0x50f2c9
0050f2a1 mov ecx, dword ptr [esp + 0x10]
0050f2a5 mov edx, dword ptr [esp + 0x50]
0050f2a9 neg eax
0050f2ab push eax
0050f2ac mov eax, dword ptr [esp + 0x50]
0050f2b0 push ebx
0050f2b1 push ebp
0050f2b2 push ecx
0050f2b3 push 0
0050f2b5 push edx
0050f2b6 mov edx, dword ptr [esp + 0x60]
0050f2ba push eax
0050f2bb lea ecx, [esp + 0x4c]
0050f2bf push ecx
0050f2c0 push edx
0050f2c1 call 0x50e280 ; func_0050e280
0050f2c6 add esp, 0x24
0050f2c9 mov eax, dword ptr [esp + 0x34]
0050f2cd push eax
0050f2ce call 0x507d00 ; ?free@System@G3D@@SAXPAX@Z
0050f2d3 add esp, 4
0050f2d6 pop edi
0050f2d7 pop esi
0050f2d8 pop ebp
0050f2d9 pop ebx
0050f2da add esp, 0x34
0050f2dd ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_0050e280: __thiscall member helper (ecx = object) taking 9 stack arg(s): extern "C" int __fastcall fn_0050e280(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
fn_0050d3c0: __thiscall member helper (ecx = object) taking 4 stack arg(s): extern "C" int __fastcall fn_0050d3c0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
hardcoded exe addresses 0x81975c: these addresses mean nothing in the relinked exe. Use the real symbol (e.g. GUID_SysMouse, c_dfDIKeyboard, IID_*, a class vtable, a string literal) or declare `extern "C" <type> g_<8hex>;` for an unknown global.
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: approximate recovery. Layout and arg roles come from the disassembly, not a compile. It was not diffed against the original.
namespace G3D {
struct System {
    static void free(void* p);
    static void* calloc(unsigned m, unsigned n);
};
struct GImage {
    void* vtbl;
    unsigned char* data;
    int width;
    int height;
    int channels;
    static bool pasteSubImage(GImage& dst, const GImage& src, int dx, int dy, int sx, int sy, int w, int h);
};
}
using namespace G3D;

extern "C" int __fastcall fn_0050e280(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern "C" int __fastcall fn_0050d3c0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: scratch square image (vtable 0x81975c, w, h, 4 channels, calloc'd data)
struct ScratchSquare {
    void* vtbl;
    int w, h, ch;
    int* data;
};

extern "C" void fn_0050eef0(GImage* src, int x, int y, int w, int h, int angle, int p6, int p7, int p8)
{
    int n = (h > w ? h : w) + 1;
    ScratchSquare sq;
    sq.vtbl = (void*)0x81975c;
    System::free(0);
    sq.w = n;
    sq.h = n;
    sq.ch = 4;
    sq.data = (int*)System::calloc(n * n * 4, 1);

    if (angle == 0) {
        GImage::pasteSubImage(*(GImage*)&sq, *src, 0, n - h, x, y, w, h);
    } else if (angle == 90 || angle == -90) {
        fn_0050e280(&sq, 0, 0, n - w, x, y, w, h, angle, 0, 0);
        int t = h; h = w; w = t;
    } else if (angle == 180 && src->channels == 4) {
        for (int j = 0; j < w; ++j)
            for (int i = 0; i < h; ++i)
                sq.data[(n - h + i) * n + j] =
                    ((int*)src->data)[(y + i) * src->width + x + j];
    }

    int rows = n - h;
    int tl = sq.data[rows * n];
    int last = n - 1;
    int br = sq.data[last * n + w - 1];
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < n; ++c)
            sq.data[r * n + c] = tl;
    for (int r = last; r >= w; --r)
        sq.data[last * n + r] = br;

    fn_0050d3c0(&sq, 0, tl, br, 0, 0);

    for (int r = 1; r < n; ++r)
        for (int c = 0; c < last; ++c)
            sq.data[r * n + c] = br;

    for (int r = n - 1; r > 0; --r)
        for (int c = 1; c < w; ++c) {
            float f = 1.0f - (float)c / (float)w;
            sq.data[r * n + c] = fn_0050d3c0(&sq, 0, tl, br, *(int*)&f, 0);
        }

    if (angle == 0) {
        GImage::pasteSubImage(*src, *(GImage*)&sq, x, y, 0, rows, w, h);
    } else if (angle == 90 || angle == -90) {
        fn_0050e280(src, 0, x, y, 0, rows, w, h, -angle, 0, 0);
    } else if (angle == 180 && src->channels == 4) {
        for (int j = 0; j < w; ++j)
            for (int i = 0; i < h; ++i)
                ((int*)src->data)[(y + i) * src->width + x + j] =
                    sq.data[(rows + i) * n + j];
    }
    System::free(sq.data);
}

```
Fix and answer with the full corrected file in one cpp fenced block.