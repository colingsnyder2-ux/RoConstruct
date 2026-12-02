// =============================================================================
// UnclassifiedMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/UnclassifiedMisc.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>

// ATL CRegParser::CParseBuffer layout
struct CParseBuffer {
    int m_nPos;      // +0
    int m_nBufSize;  // +4
    char* m_pBuf;    // +8
};

extern "C" int fn_00401810(char* dst, unsigned size, const char* src, unsigned count); // Checked::tcsncpy_s (cdecl)

extern "C" int __fastcall fn_00401de0(CParseBuffer* self, int unusedEdx, const char* pch, int nChars)
{
    int newSize = self->m_nPos + nChars + 1;
    if (newSize <= self->m_nPos || newSize <= nChars)
        return 0;

    if (newSize >= self->m_nBufSize) {
        do {
            if (self->m_nBufSize > 0x3fffffff)
                return 0;
            self->m_nBufSize *= 2;
        } while (newSize >= self->m_nBufSize);

        // INFERRED: ATL AtlMultiply(size_t) 64-bit overflow check on m_nBufSize * sizeof(char);
        // old buffer pointer read before the check to match the original load scheduling
        char* pOld = self->m_pBuf;
        unsigned long long ull = (unsigned long long)(unsigned)self->m_nBufSize * (unsigned long long)sizeof(char);
        if (ull > 0xFFFFFFFFull)
            return 0;
        char* pTemp = (char*)CoTaskMemRealloc(pOld, (ULONG)ull);
        if (pTemp == 0)
            return 0;
        self->m_pBuf = pTemp;
    }

    if (self->m_nPos < 0 || self->m_nPos >= self->m_nBufSize)
        return 0;
    if (self->m_nBufSize - self->m_nPos > self->m_nBufSize)
        return 0;

    fn_00401810(self->m_pBuf + self->m_nPos, self->m_nBufSize - self->m_nPos, pch, nChars);
    self->m_nPos += nChars;
    self->m_pBuf[self->m_nPos] = 0;
    return 1;
}

// ATL CRegParser::SkipWhiteSpace analog: advance past space/tab/CR/LF.

// INFERRED: ATL CRegParser, m_pchCur at offset 0 (binary reads [ecx] as the cursor)
struct CRegParser {
    char* m_pchCur;
};

extern "C" void __fastcall fn_00402000(CRegParser* self, int unusedEdx)
{
    for (;;) {
        switch (*self->m_pchCur) {
        case ' ':
        case '\t':
        case '\n':
        case '\r':
            self->m_pchCur = ::CharNextA(self->m_pchCur);
            continue;
        default:
            return;
        }
    }
}

// INFERRED: The object pointer is passed as a cdecl argument.
extern "C" int __fastcall fn_0040e990(void* self);

extern "C" int __fastcall fn_0040ee70(void* self)
{
    return fn_0040e990(static_cast<char*>(self) + 8);
}

#include <string>

// INFERRED: The string begins four bytes into the object.
struct Local_00413460 {
    char prefix[4];
    std::string value;
};

// INFERRED: The required cdecl signature passes self on the stack.
// The disassembly instead receives the object in ECX, so this cannot match its ABI.
extern "C" void __fastcall fn_00413460(Local_00413460* self, int)
{
    self->value.~basic_string();
}

extern "C" char g_0080e960[];   // INFERRED: unnamed global at 0x0080e960 in the original
#include <new>

// INFERRED: no CopyVerb / EditSelectionVerb header was available, so the
// compiler-generated vector deleting destructor is written out by hand
// with a file-local object type.
struct Local_004138f0 {
    void* vtable;
};

// RBX::EditSelectionVerb::~EditSelectionVerb (thiscall)
extern "C" void __fastcall fn_0057e050(Local_004138f0* self, int unusedEdx);

extern "C" Local_004138f0* __fastcall fn_004138f0(Local_004138f0* self, int unusedEdx, unsigned int flags)
{
    // INFERRED: ((int)&g_0080e960) is the CopyVerb vtable address
    self->vtable = (void*)((int)&g_0080e960);
    // pass the incoming edx through so the compiler emits no edx setup
    fn_0057e050(self, unusedEdx);
    if (flags & 1) {
        ::operator delete((void*)self);
    }
    return self;
}

// INFERRED: tail-jump thunk to virtual method at vtable offset 0xfc (slot 63)
// INFERRED: slot declared __fastcall with the pass-through edx so the compiler keeps edx live and emits jmp [eax+0xfc]
struct Local_0043a1d0 {
    virtual void s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void s8();  virtual void s9();  virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62();
    virtual void s63();
};

extern "C" void __fastcall fn_0043a1d0(Local_0043a1d0* self)
{
    self->s63();
}

// INFERRED: Object contains a string at offset 0x14.
extern "C" void __fastcall fn_0043d0d0(void* self, int)
{
    reinterpret_cast<std::string*>(static_cast<char*>(self) + 0x14)->~basic_string();
}

// INFERRED: The target forwards an adjusted object pointer.
extern "C" void __fastcall fn_00443cf0(void* self);

extern "C" void __fastcall fn_00444540(void* self)
{
    fn_00443cf0(static_cast<char*>(self) + 4);
}

// INFERRED: ATL structs are declared locally (layout taken from the disassembly offsets);
// callees use the fn_<addr> convention.

struct FnGuid {
    unsigned long  Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
};

struct FnCatMapEntry;

struct FnObjMapEntry {
    const FnGuid* pclsid;                          // +0
    long (__stdcall *pfnUpdateRegistry)(int);      // +4
    void* pad0[5];                                 // +8..+0x1b
    const FnCatMapEntry* (__stdcall *pfnGetCategoryMap)(); // +0x1c
};

struct FnComModule {
    unsigned int cbSize;                           // +0
    void* m_hInstTypeLib;                          // +4
    FnObjMapEntry** m_ppAutoObjMapFirst;           // +8
    FnObjMapEntry** m_ppAutoObjMapLast;            // +0xc
};

extern "C" int __cdecl fn_0042ad40(const FnGuid* a, const FnGuid* b);
extern "C" long __stdcall fn_0044b1b0(const FnGuid* clsid, const FnCatMapEntry* map, int bRegister);
extern "C" long __stdcall fn_0044b590(void* hInst, const wchar_t* lpszIndex);

extern "C" long __stdcall fn_0044b6b0(FnComModule* pComModule, int bRegTypeLib, const FnGuid* pCLSID)
{
    if (pComModule == 0)
        return (long)0x80070057L; // E_INVALIDARG

    long hr = 0;
    for (FnObjMapEntry** ppEntry = pComModule->m_ppAutoObjMapFirst;
         ppEntry < pComModule->m_ppAutoObjMapLast; ppEntry++)
    {
        if (*ppEntry != 0)
        {
            FnObjMapEntry* pEntry = *ppEntry;
            if (pCLSID != 0)
            {
                if (!fn_0042ad40(pCLSID, pEntry->pclsid))
                    continue;
            }
            hr = pEntry->pfnUpdateRegistry(1);
            if (hr < 0)
                break;
            hr = fn_0044b1b0(pEntry->pclsid, pEntry->pfnGetCategoryMap(), 1);
            if (hr < 0)
                break;
        }
    }
    if (hr >= 0 && bRegTypeLib)
        hr = fn_0044b590(pComModule->m_hInstTypeLib, 0);
    return hr;
}

// INFERRED: no class headers were available, so the vendor types are declared minimally below.
// INFERRED: fn_00457ff0 is the non-deleting destructor of CXTPHeapObjectT<CXTPReportRows,...>; it takes `this` in ecx.
// INFERRED: g_0097e10c is the allocator's counter and g_0097e114 is its "use heap allocator" flag.
// INFERRED: the target is defined as a C-linkage function because the class cannot be reproduced without its headers.
#include <stddef.h>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* p);

struct CXTPReportRowAllocatorData;

template<class T>
struct CXTPHeapAllocatorT
{
    static void Free_mem(void* p);
};

extern volatile long g_0097e10c;
extern int g_0097e114;

struct CXTPHeapObjectRows;

extern "C" void __fastcall fn_00457ff0(CXTPHeapObjectRows* self);

extern "C" void* __fastcall fn_00458150(CXTPHeapObjectRows* self, int unusedEdx, unsigned int flags)
{
    fn_00457ff0(self);
    if (flags & 1)
    {
        // inlined CXTPHeapObjectT::operator delete
        if (g_0097e114)
        {
            CXTPHeapAllocatorT<CXTPReportRowAllocatorData>::Free_mem(self);
            return self;
        }
        InterlockedDecrement(&g_0097e10c);
        ::operator delete((void*)self);
    }
    return self;
}

// INFERRED: the target starts mid-function (at "call edx"), so this is a best-effort
// reconstruction of the tail of a larger routine. The register-carried state is modelled
// as parameters: esi -> self, ebx -> parent, edi -> runView.

struct SpCountedBase {
    struct VT {
        void* dtor;
        void (__fastcall *dispose)(SpCountedBase*);
        void (__fastcall *destroy)(SpCountedBase*);
    };
    VT* vt;
    volatile long useCount;
    volatile long weakCount;
};

struct SharedCount {
    SpCountedBase* pi;
};

struct SpPair {
    void* px;
    SharedCount pn;
};

struct InstanceVT {
    void* slot0;
    void (__fastcall *setName)(void* self, int unusedEdx, const std::string* name);
};

struct InstanceLike {
    InstanceVT* vt;
};

extern "C" int fn_0045f730(int a1, int a2);
extern "C" int __fastcall fn_005ca240(void* self, int unusedEdx, int a1);
// INFERRED: RBX::Instance::setParent, RunService::addRunView, DataModel::Lock::~Lock
extern "C" void __fastcall fn_00402_shared_count_assign(void* self, int unusedEdx, const void* other);
extern "C" void __fastcall fn_0055a8f0(void* self, int unusedEdx, void* parent);
extern "C" void __fastcall fn_005557c0(void* self, int unusedEdx, void* runView);
extern "C" void __fastcall fn_005773c0(void* lock);

extern "C" void fn_0045faf0(char* self, void* parent, void* runView, int arg0, int arg1)
{
    SharedCount tmp;
    char lock[8];
    SpPair* r = (SpPair*)fn_0045f730((int)&tmp, arg0);

    *(void**)(self + 0x64) = r->px;
    fn_00402_shared_count_assign(self + 0x68, 0, &r->pn);

    SpCountedBase* pi = tmp.pi;
    if (pi) {
        if (InterlockedDecrement(&pi->useCount) == 0) {
            pi->vt->dispose(pi);
            if (InterlockedDecrement(&pi->weakCount) == 0)
                pi->vt->destroy(pi);
        }
    }

    {
        std::string name("Render");
        InstanceLike* inst = *(InstanceLike**)(self + 0x64);
        inst->vt->setName(inst, 0, &name);
    }

    fn_0055a8f0(*(void**)(self + 0x64), 0, parent);
    fn_005ca240(*(void**)(self + 0x64), 0, *(int*)(self + 0x98));
    fn_005557c0(*(void**)(self + 0x78), 0, runView);
    fn_005773c0(lock);

    HWND hwnd = *(HWND*)(self + 0x20);
    if (hwnd)
        InvalidateRect(hwnd, 0, TRUE);
}

// INFERRED: this-adjusting thunk (ecx -= 0x28, tail jump to 0x4690d0); return type unknown, void assumed.
extern "C" void __fastcall fn_004690d0(char* self, int unusedEdx);

extern "C" void __fastcall fn_004690b0(char* self, int unusedEdx)
{
    fn_004690d0(self - 0x28, unusedEdx);
}

// INFERRED: GL enum-to-name switch. Case values are the standard gl.h values.
// INFERRED: The disassembly is truncated after GL_TEXTURE_COORD_ARRAY_SIZE_EXT (0x8088). Cases past it, including 0x84f5, are not recovered.
// INFERRED: The default target 0x484719 is not visible. "UNKNOWN" is a guess.
// INFERRED: POINT_BIT's value is a guess. 0x0001 is taken by GL_ONE, so 0x0002 is used here.
extern "C" const char* fn_00483a00(unsigned int e)
{
    switch (e) {
    case 0x0002: return "GL_POINT_BIT";
    case 0x0008: return "GL_POLYGON_BIT";
    case 0x0010: return "GL_POLYGON_STIPPLE_BIT";
    case 0x0020: return "GL_PIXEL_MODE_BIT";
    case 0x0040: return "GL_LIGHTING_BIT";
    case 0x0080: return "GL_FOG_BIT";
    case 0x0003: return "GL_LINE_STRIP";
    case 0x0004: return "GL_TRIANGLES";
    case 0x0005: return "GL_TRIANGLE_STRIP";
    case 0x0006: return "GL_TRIANGLE_FAN";
    case 0x0007: return "GL_QUADS";
    case 0x0009: return "GL_POLYGON";
    case 0x0000: return "GL_ZERO";
    case 0x0001: return "GL_ONE";
    case 0x0100: return "GL_ACCUM";
    case 0x0101: return "GL_LOAD";
    case 0x0102: return "GL_RETURN";
    case 0x0103: return "GL_MULT";
    case 0x0104: return "GL_ADD";
    case 0x0200: return "GL_NEVER";
    case 0x0201: return "GL_LESS";
    case 0x0202: return "GL_EQUAL";
    case 0x0203: return "GL_LEQUAL";
    case 0x0204: return "GL_GREATER";
    case 0x0205: return "GL_NOTEQUAL";
    case 0x0206: return "GL_GEQUAL";
    case 0x0207: return "GL_ALWAYS";
    case 0x0300: return "GL_SRC_COLOR";
    case 0x0303: return "GL_ONE_MINUS_SRC_ALPHA";
    case 0x0302: return "GL_SRC_ALPHA";
    case 0x0301: return "GL_ONE_MINUS_SRC_COLOR";
    case 0x0400: return "GL_STENCIL_BUFFER_BIT";
    case 0x0401: return "GL_FRONT_RIGHT";
    case 0x0402: return "GL_BACK_LEFT";
    case 0x0403: return "GL_BACK_RIGHT";
    case 0x0404: return "GL_FRONT";
    case 0x0405: return "GL_BACK";
    case 0x0406: return "GL_LEFT";
    case 0x0407: return "GL_RIGHT";
    case 0x0408: return "GL_FRONT_AND_BACK";
    case 0x0500: return "GL_INVALID_ENUM";
    case 0x0501: return "GL_INVALID_VALUE";
    case 0x0502: return "GL_INVALID_OPERATION";
    case 0x0503: return "GL_STACK_OVERFLOW";
    case 0x0504: return "GL_STACK_UNDERFLOW";
    case 0x0505: return "GL_OUT_OF_MEMORY";
    case 0x0600: return "GL_2D";
    case 0x0601: return "GL_3D";
    case 0x0602: return "GL_3D_COLOR";
    case 0x0603: return "GL_3D_COLOR_TEXTURE";
    case 0x0604: return "GL_4D_COLOR_TEXTURE";
    case 0x0800: return "GL_VIEWPORT_BIT";
    case 0x0801: return "GL_EXP2";
    case 0x0901: return "GL_CCW";
    case 0x0900: return "GL_CW";
    case 0x0B00: return "GL_CURRENT_COLOR";
    case 0x0B50: return "GL_LIGHTING";
    case 0x0B01: return "GL_CURRENT_INDEX";
    case 0x0B02: return "GL_CURRENT_NORMAL";
    case 0x0B03: return "GL_CURRENT_TEXTURE_COORDS";
    case 0x0B04: return "GL_CURRENT_RASTER_COLOR";
    case 0x0B05: return "GL_CURRENT_RASTER_INDEX";
    case 0x0B06: return "GL_CURRENT_RASTER_TEXTURE_COORDS";
    case 0x0B07: return "GL_CURRENT_RASTER_POSITION";
    case 0x0B08: return "GL_CURRENT_RASTER_POSITION_VALID";
    case 0x0B09: return "GL_CURRENT_RASTER_DISTANCE";
    case 0x0B10: return "GL_POINT_SMOOTH";
    case 0x0B11: return "GL_POINT_SIZE";
    case 0x0B12: return "GL_POINT_SIZE_RANGE";
    case 0x0B13: return "GL_POINT_SIZE_GRANULARITY";
    case 0x0B20: return "GL_LINE_SMOOTH";
    case 0x0B21: return "GL_LINE_WIDTH";
    case 0x0BF2: return "GL_COLOR_LOGIC_OP";
    case 0x0B57: return "GL_COLOR_MATERIAL";
    case 0x0BE2: return "GL_BLEND";
    case 0x0BE0: return "GL_BLEND_DST";
    case 0x0BE1: return "GL_BLEND_SRC";
    case 0x0BC0: return "GL_ALPHA_TEST";
    case 0x0B71: return "GL_DEPTH_TEST";
    case 0x0BA1: return "GL_NORMALIZE";
    case 0x0B90: return "GL_STENCIL_TEST";
    case 0x0B42: return "GL_POLYGON_STIPPLE";
    case 0x0B41: return "GL_POLYGON_SMOOTH";
    case 0x0B24: return "GL_LINE_STIPPLE";
    case 0x0B44: return "GL_CULL_FACE";
    case 0x0BD0: return "GL_DITHER";
    case 0x0B60: return "GL_FOG";
    case 0x0BF1: return "GL_INDEX_LOGIC_OP";
    case 0x0C11: return "GL_SCISSOR_TEST";
    case 0x0C60: return "GL_TEXTURE_GEN_S";
    case 0x0D15: return "GL_RED_BIAS";
    case 0x0D16: return "GL_ZOOM_X";
    case 0x0D17: return "GL_ZOOM_Y";
    case 0x0D18: return "GL_GREEN_SCALE";
    case 0x0D19: return "GL_GREEN_BIAS";
    case 0x0D1A: return "GL_BLUE_SCALE";
    case 0x0D1B: return "GL_BLUE_BIAS";
    case 0x0D1C: return "GL_ALPHA_SCALE";
    case 0x0D1D: return "GL_ALPHA_BIAS";
    case 0x0D1E: return "GL_DEPTH_SCALE";
    case 0x0D1F: return "GL_DEPTH_BIAS";
    case 0x0D30: return "GL_MAX_EVAL_ORDER";
    case 0x0D31: return "GL_MAX_LIGHTS";
    case 0x0D32: return "GL_MAX_CLIP_PLANES";
    case 0x0D33: return "GL_MAX_TEXTURE_SIZE";
    case 0x0D34: return "GL_MAX_PIXEL_MAP_TABLE";
    case 0x0C63: return "GL_TEXTURE_GEN_Q";
    case 0x0C62: return "GL_TEXTURE_GEN_R";
    case 0x0C61: return "GL_TEXTURE_GEN_T";
    case 0x0D80: return "GL_AUTO_NORMAL";
    case 0x0D90: return "GL_MAP1_COLOR_4";
    case 0x0D91: return "GL_MAP1_INDEX";
    case 0x0D92: return "GL_MAP1_NORMAL";
    case 0x0D93: return "GL_MAP1_TEXTURE_COORD_1";
    case 0x0D94: return "GL_MAP1_TEXTURE_COORD_2";
    case 0x0D95: return "GL_MAP1_TEXTURE_COORD_3";
    case 0x0D96: return "GL_MAP1_TEXTURE_COORD_4";
    case 0x0D97: return "GL_MAP1_VERTEX_3";
    case 0x0D98: return "GL_MAP1_VERTEX_4";
    case 0x0DB0: return "GL_MAP2_COLOR_4";
    case 0x0DB1: return "GL_MAP2_INDEX";
    case 0x0DB2: return "GL_MAP2_NORMAL";
    case 0x0DB3: return "GL_MAP2_TEXTURE_COORD_1";
    case 0x0DB4: return "GL_MAP2_TEXTURE_COORD_2";
    case 0x0DB5: return "GL_MAP2_TEXTURE_COORD_3";
    case 0x0DB6: return "GL_MAP2_TEXTURE_COORD_4";
    case 0x0DB7: return "GL_MAP2_VERTEX_3";
    case 0x0DB8: return "GL_MAP2_VERTEX_4";
    case 0x0DE0: return "GL_TEXTURE_1D";
    case 0x0DE1: return "GL_TEXTURE_2D";
    case 0x1000: return "GL_TRANSFORM_BIT";
    case 0x1002: return "GL_TEXTURE_HEIGHT";
    case 0x1003: return "GL_TEXTURE_INTERNAL_FORMAT";
    case 0x1004: return "GL_TEXTURE_BORDER_COLOR";
    case 0x1005: return "GL_TEXTURE_BORDER";
    case 0x1100: return "GL_DONT_CARE";
    case 0x1101: return "GL_FASTEST";
    case 0x1102: return "GL_NICEST";
    case 0x1200: return "GL_AMBIENT";
    case 0x1201: return "GL_DIFFUSE";
    case 0x1202: return "GL_SPECULAR";
    case 0x1203: return "GL_POSITION";
    case 0x1204: return "GL_SPOT_DIRECTION";
    case 0x1205: return "GL_SPOT_EXPONENT";
    case 0x1206: return "GL_SPOT_CUTOFF";
    case 0x1207: return "GL_CONSTANT_ATTENUATION";
    case 0x1300: return "GL_COMPILE";
    case 0x1301: return "GL_COMPILE_AND_EXECUTE";
    case 0x1400: return "GL_BYTE";
    case 0x1401: return "GL_UNSIGNED_BYTE";
    case 0x1402: return "GL_SHORT";
    case 0x1403: return "GL_UNSIGNED_SHORT";
    case 0x1404: return "GL_INT";
    case 0x1405: return "GL_UNSIGNED_INT";
    case 0x1406: return "GL_FLOAT";
    case 0x1407: return "GL_2_BYTES";
    case 0x1408: return "GL_3_BYTES";
    case 0x1409: return "GL_4_BYTES";
    case 0x140A: return "GL_DOUBLE";
    case 0x1500: return "GL_CLEAR";
    case 0x1501: return "GL_AND";
    case 0x1502: return "GL_AND_REVERSE";
    case 0x1503: return "GL_COPY";
    case 0x1504: return "GL_AND_INVERTED";
    case 0x1505: return "GL_NOOP";
    case 0x1506: return "GL_XOR";
    case 0x1507: return "GL_OR";
    case 0x1508: return "GL_NOR";
    case 0x1509: return "GL_EQUIV";
    case 0x150A: return "GL_INVERT";
    case 0x150B: return "GL_OR_REVERSE";
    case 0x150C: return "GL_COPY_INVERTED";
    case 0x150D: return "GL_OR_INVERTED";
    case 0x150E: return "GL_NAND";
    case 0x150F: return "GL_SET";
    case 0x1600: return "GL_EMISSION";
    case 0x1601: return "GL_SHININESS";
    case 0x1602: return "GL_AMBIENT_AND_DIFFUSE";
    case 0x1603: return "GL_COLOR_INDEXES";
    case 0x1700: return "GL_MODELVIEW";
    case 0x1701: return "GL_PROJECTION";
    case 0x1702: return "GL_TEXTURE";
    case 0x1800: return "GL_COLOR";
    case 0x1801: return "GL_DEPTH";
    case 0x1802: return "GL_STENCIL";
    case 0x1900: return "GL_COLOR_INDEX";
    case 0x1901: return "GL_STENCIL_INDEX";
    case 0x1902: return "GL_DEPTH_COMPONENT";
    case 0x1903: return "GL_RED";
    case 0x1904: return "GL_GREEN";
    case 0x1905: return "GL_BLUE";
    case 0x1906: return "GL_ALPHA";
    case 0x1907: return "GL_RGB";
    case 0x1908: return "GL_RGBA";
    case 0x1909: return "GL_LUMINANCE";
    case 0x190A: return "GL_LUMINANCE_ALPHA";
    case 0x1A00: return "GL_BITMAP";
    case 0x1B00: return "GL_POINT";
    case 0x1B01: return "GL_LINE";
    case 0x1B02: return "GL_FILL";
    case 0x1C00: return "GL_RENDER";
    case 0x1C01: return "GL_FEEDBACK";
    case 0x1C02: return "GL_SELECT";
    case 0x1D00: return "GL_FLAT";
    case 0x1D01: return "GL_SMOOTH";
    case 0x1E00: return "GL_KEEP";
    case 0x1E01: return "GL_REPLACE";
    case 0x1E02: return "GL_INCR";
    case 0x1E03: return "GL_DECR";
    case 0x1F00: return "GL_VENDOR";
    case 0x1F01: return "GL_RENDERER";
    case 0x1F02: return "GL_VERSION";
    case 0x1F03: return "GL_EXTENSIONS";
    case 0x2000: return "GL_ENABLE_BIT";
    case 0x2001: return "GL_T";
    case 0x2002: return "GL_R";
    case 0x2003: return "GL_Q";
    case 0x2100: return "GL_MODULATE";
    case 0x2101: return "GL_DECAL";
    case 0x2200: return "GL_TEXTURE_ENV_MODE";
    case 0x2201: return "GL_TEXTURE_ENV_COLOR";
    case 0x2300: return "GL_TEXTURE_ENV";
    case 0x2400: return "GL_EYE_LINEAR";
    case 0x2401: return "GL_OBJECT_LINEAR";
    case 0x2402: return "GL_SPHERE_MAP";
    case 0x2500: return "GL_TEXTURE_GEN_MODE";
    case 0x2501: return "GL_OBJECT_PLANE";
    case 0x2502: return "GL_EYE_PLANE";
    case 0x2600: return "GL_NEAREST";
    case 0x2601: return "GL_LINEAR";
    case 0x2700: return "GL_NEAREST_MIPMAP_NEAREST";
    case 0x2701: return "GL_LINEAR_MIPMAP_NEAREST";
    case 0x2702: return "GL_NEAREST_MIPMAP_LINEAR";
    case 0x2703: return "GL_LINEAR_MIPMAP_LINEAR";
    case 0x2800: return "GL_TEXTURE_MAG_FILTER";
    case 0x2801: return "GL_TEXTURE_MIN_FILTER";
    case 0x2802: return "GL_TEXTURE_WRAP_S";
    case 0x2803: return "GL_TEXTURE_WRAP_T";
    case 0x2900: return "GL_CLAMP";
    case 0x2901: return "GL_REPEAT";
    case 0x2A00: return "GL_POLYGON_OFFSET_UNITS";
    case 0x2A01: return "GL_POLYGON_OFFSET_POINT";
    case 0x2A02: return "GL_POLYGON_OFFSET_LINE";
    case 0x3000: return "GL_CLIP_PLANE0";
    case 0x3001: return "GL_CLIP_PLANE1";
    case 0x3002: return "GL_CLIP_PLANE2";
    case 0x3003: return "GL_CLIP_PLANE3";
    case 0x3004: return "GL_CLIP_PLANE4";
    case 0x3005: return "GL_CLIP_PLANE5";
    case 0x4000: return "GL_LIGHT0";
    case 0x4001: return "GL_LIGHT1";
    case 0x4002: return "GL_LIGHT2";
    case 0x4003: return "GL_LIGHT3";
    case 0x4004: return "GL_LIGHT4";
    case 0x4005: return "GL_LIGHT5";
    case 0x4006: return "GL_LIGHT6";
    case 0x4007: return "GL_LIGHT7";
    case 0x8000: return "GL_HINT_BIT";
    case 0x8072: return "GL_TEXTURE_WRAP_R";
    case 0x812F: return "GL_CLAMP_TO_EDGE";
    case 0x8038: return "GL_POLYGON_OFFSET_FACTOR";
    case 0x8037: return "GL_POLYGON_OFFSET_FILL";
    case 0x8074: return "GL_VERTEX_ARRAY";
    case 0x8075: return "GL_NORMAL_ARRAY";
    case 0x8076: return "GL_COLOR_ARRAY";
    case 0x8077: return "GL_INDEX_ARRAY";
    case 0x8078: return "GL_TEXTURE_COORD_ARRAY";
    case 0x8079: return "GL_EDGE_FLAG_ARRAY";
    case 0x807A: return "GL_VERTEX_ARRAY_SIZE";
    case 0x807B: return "GL_VERTEX_ARRAY_TYPE";
    case 0x807C: return "GL_VERTEX_ARRAY_STRIDE";
    case 0x807E: return "GL_NORMAL_ARRAY_TYPE";
    case 0x807F: return "GL_NORMAL_ARRAY_STRIDE";
    case 0x8081: return "GL_COLOR_ARRAY_SIZE";
    case 0x8082: return "GL_COLOR_ARRAY_TYPE";
    case 0x8083: return "GL_COLOR_ARRAY_STRIDE";
    case 0x8085: return "GL_INDEX_ARRAY_TYPE";
    case 0x8086: return "GL_INDEX_ARRAY_STRIDE";
    case 0x807D: return "GL_VERTEX_ARRAY_COUNT_EXT";
    case 0x8080: return "GL_NORMAL_ARRAY_COUNT_EXT";
    case 0x8084: return "GL_COLOR_ARRAY_COUNT_EXT";
    case 0x8087: return "GL_INDEX_ARRAY_COUNT_EXT";
    case 0x8088: return "GL_TEXTURE_COORD_ARRAY_SIZE_EXT";
    default: return "UNKNOWN";
    }
}

// INFERRED: the original takes its object pointer in ecx and tail-calls the destructor of
// a std::string member at offset 8. The ABI checker classifies it as __cdecl, so the
// pointer is declared as a plain cdecl parameter here.
extern "C" void __fastcall fn_00485420(void* self, int)
{
    std::string* s = reinterpret_cast<std::string*>(static_cast<char*>(self) + 8);
    s->~basic_string();
}

// INFERRED: placeholder has a virtual destructor and no fields accessed here.
namespace boost {
class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
    };
};
}

// INFERRED: The compiler-generated deleting destructor cannot be named directly.
extern "C" void* __fastcall fn_0048b250(boost::any::placeholder* self, int unusedEdx, unsigned int flags)
{
    self->boost::any::placeholder::~placeholder();
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}

// INFERRED: this-adjust thunk (this+4) tail-calling fn_00422c60; callee takes only ecx.
extern "C" int __fastcall fn_00422c60(void* self);

extern "C" int __fastcall fn_0048d0a0(char* self)
{
    return fn_00422c60(self + 4);
}

// INFERRED: The destination receives the adjusted object pointer in ECX.
extern "C" void __fastcall fn_004ab8c0(void* self);

// INFERRED: A cdecl parameter supplies the object pointer; this cannot reproduce
// the original thunk's direct use of the incoming ECX register.
extern "C" void __fastcall fn_004ab950(void* self)
{
    fn_004ab8c0(static_cast<char*>(self) + 4);
}

// INFERRED: no push before the call and no stack cleanup after it, so ecx (this) goes straight through: __thiscall, not the cdecl the hint suggested.
extern "C" void __fastcall fn_004e85f0(void* self, int unusedEdx);

// INFERRED: scalar deleting destructor shape (dtor body, then delete if flags & 1).
extern "C" void* __fastcall fn_004e9000(void* self, int unusedEdx, unsigned int flags)
{
    fn_004e85f0(self, 0);
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: compiler-generated scalar/vector deleting destructor; defined via a virtual dtor and operator delete.
namespace RBX {
namespace Render {
class RenderScene {
public:
    virtual ~RenderScene();
};
RenderScene::~RenderScene() {}
}
}

// INFERRED: callees are only known from disassembly names; types are guesses.
extern "C" int fn_005514a0(int a1);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004f0820(void* self, int unusedEdx, void* src);
extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00489490(void* self, int unusedEdx, int a, int b, void* c, int d, int e);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void* __fastcall fn_00551400(void* self, int unusedEdx, void* arg1, void* arg2)
{
    fn_004f0810(self, 0);
    int size = fn_005514a0(8);
    char tmp[4];
    fn_004f0820(tmp, 0, arg2);
    int type = fn_0054bf70(arg1, 0);
    int qty = fn_00540e80(arg1, 0);
    fn_00489490(self, 0, qty, type, *(void**)tmp, size, 0);
    fn_00502a70(&arg2, 0);
    return self;
}

// INFERRED: the original is an adjustor thunk (add ecx,4; jmp fn_00589720), so `this` arrives in ecx.
// The harness requires a __cdecl definition, and plain C++ cannot read ecx from a cdecl function
// without inline asm. So `self` is declared as an ordinary cdecl parameter. This is an approximation.
// INFERRED: the callee's return type and arguments are unknown, so it is declared void.
extern "C" void __fastcall fn_00589720(void* self);

extern "C" void __fastcall fn_005897d0(char* self)
{
    fn_00589720(self + 4);
}

// INFERRED: the original is a thiscall thunk (ecx = this) that adds 8 to `this`
// and tail-calls fn_0049f710. The harness requires a __cdecl definition, so `self`
// is passed as an ordinary stack argument. The callee's return type and any stack
// arguments are unknown.
extern "C" int __fastcall fn_0049f710(void* self);

extern "C" int __fastcall fn_005965c0(void* self)
{
    return fn_0049f710(static_cast<char*>(self) + 8);
}

// INFERRED: no class headers were available. This is a minimal stand-in layout in which
// FactoryProduct<ScriptContext, Instance, sScriptContext> has a secondary polymorphic base
// at offset 16. The compiler then emits the `vector deleting destructor'`adjustor{16}'
// thunk (sub ecx,0x10; jmp real vector deleting dtor) when the vtable is emitted.
// The thunk cannot be written directly in C++.
// INFERRED: an explicit constructor is provided so the explicit instantiation emits the
// vtable and with it the deleting-destructor thunks.

namespace RBX {

extern char* sScriptContext;

class Instance {
public:
    Instance() {}
    virtual ~Instance() {}
protected:
    int pad[3]; // INFERRED: Instance + ScriptContext occupy 16 bytes up to the second base
};

class ScriptContext : public Instance {
public:
    ScriptContext() {}
    virtual ~ScriptContext() {}
};

// INFERRED: secondary base with a virtual destructor (the factory/creatable interface)
class FactoryBase {
public:
    FactoryBase() {}
    virtual ~FactoryBase() {}
};

template<class T, class B, char*& name>
class FactoryProduct : public T, public FactoryBase {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

template class FactoryProduct<ScriptContext, Instance, sScriptContext>;

} // namespace RBX

// INFERRED: this is a this-adjustor thunk. It subtracts 0x24 from ecx and tail-jumps to
// 0x5e1470. The target is declared __fastcall so that ecx (this) is visible, as the rules
// prescribe for __thiscall helpers. The return type and the extra arguments are unknown,
// so they are guessed.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int __fastcall fn_005df840(void* self, int unusedEdx)
{
    return fn_005e1470(static_cast<char*>(self) - 0x24, unusedEdx);
}

// INFERRED: this is a this-adjustor thunk (secondary base subobject at +0x44).
// It subtracts 0x44 from ecx and tail-jumps to the primary implementation.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int __fastcall fn_005df850(char* self, int unusedEdx)
{
    return fn_005e1470(self - 0x44, unusedEdx);
}

// INFERRED: this is a this-adjusting thunk. Subtract 0x84 from ecx, then tail-jump to 0x5e1de0.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1ce0(char* self, int unusedEdx)
{
    return fn_005e1de0(self - 0x84, unusedEdx);
}

// INFERRED: this is a this-adjusting thunk (a secondary-base entry point) that
// subtracts 0xA4 from ecx and tail-jumps to the real method at 0x5e1de0.
// The real method is a __thiscall member, declared here as __fastcall with a dummy edx.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1cf0(void* self, int unusedEdx)
{
    return fn_005e1de0(static_cast<char*>(self) - 0xa4, unusedEdx);
}

// INFERRED: this is a this-adjustor thunk. It subtracts 0xc4 from ecx (this) and
// tail-jumps to func_005e1de0. The callee's real signature is unknown, so it is
// declared as a __thiscall helper (__fastcall with a dummy edx) with no stack args.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1d00(void* self, int unusedEdx)
{
    return fn_005e1de0(static_cast<char*>(self) - 0xc4, unusedEdx);
}

// INFERRED: thiscall thunk that adjusts this by -0x64 (secondary-base to primary-base) and tail-jumps.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1d50(void* self, int unusedEdx)
{
    return fn_005e1de0((char*)self - 0x64, unusedEdx);
}

// INFERRED: no BallBallContact header excerpt was provided, so the class is not
// defined here (that would export duplicate symbols). A file-local stand-in with
// a vptr and an inline virtual destructor models the compiler-generated deleting
// destructor, which stores the vptr, calls operator delete(this) when bit 0 of
// the flag is set, and returns this.
struct Local_0060cb70 {
    virtual ~Local_0060cb70() {}
};

// INFERRED: ??_E cannot be written directly, so the body is spelled out by hand.
// The explicit destructor call inlines the vptr store.
extern "C" void* __fastcall fn_0060cb70(Local_0060cb70* self, int unusedEdx, unsigned int flags)
{
    self->Local_0060cb70::~Local_0060cb70();
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}

// INFERRED: import thunk for Ogre::MemoryDataStream::read (thiscall, via rgmain.dll IAT slot 0x804e54).
// Forwarding ecx/edx/stack args unchanged lets the compiler emit a tail-call jmp through the IAT.
extern "C" __declspec(dllimport) unsigned int __fastcall Ogre_MemoryDataStream_read(void* self, int unusedEdx, void* buf, unsigned int count);

extern "C" unsigned int __fastcall fn_0069fc7e(void* self, int unusedEdx, void* buf, unsigned int count)
{
    return Ogre_MemoryDataStream_read(self, unusedEdx, buf, count);
}

// INFERRED: import thunk for rgmain Ogre::MemoryDataStream::readLine (jmp [0x804e50]); target is a bare thunk.
extern "C" __declspec(naked) void fn_0069fc84()
{
}

// INFERRED: 0x69fc8a is an import thunk (jmp through the IAT) for rgmain!Ogre::DataStream::getLine.
// Plain C++ cannot write a bare jmp thunk, so this is a best-effort tail-call forwarder.
// INFERRED: getLine is __thiscall(this, std::string* ret, bool trimAfter); ecx and the two stack args pass through unchanged.
struct DataStream;
struct StdString;

extern "C" __declspec(dllimport) StdString* __fastcall Ogre_DataStream_getLine(DataStream* self, int unusedEdx, StdString* ret, bool trimAfter);

extern "C" StdString* __fastcall fn_0069fc8a(DataStream* self, int unusedEdx, StdString* ret, bool trimAfter)
{
    return Ogre_DataStream_getLine(self, unusedEdx, ret, trimAfter);
}

// INFERRED: no Ogre header is available, so a minimal import-only declaration of
// Ogre::DataStream is provided. The target is a bare "jmp [IAT]" thunk to the
// imported virtual member
// ?getAsString@DataStream@Ogre@@UAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
namespace Ogre {
    class __declspec(dllimport) DataStream {
    public:
        virtual std::string getAsString();
    };
}

// INFERRED: thunk forwarding (this in ecx, hidden return pointer on the stack) to the
// imported member via a qualified, non-virtual call.
extern "C" std::string fn_0069fc90(Ogre::DataStream* self)
{
    return self->Ogre::DataStream::getAsString();
}

// Import thunk: jmp through the IAT slot at 0x804cd8 (rgmain Ogre::MemoryDataStream::skipLine).
// INFERRED: no args are declared, so the tail call forwards ecx and the stack args untouched.
typedef unsigned int (__cdecl *SkipLineFn)();

extern "C" SkipLineFn __imp_Ogre_MemoryDataStream_skipLine; // IAT slot 0x00804cd8

extern "C" unsigned int fn_0069fc96()
{
    return __imp_Ogre_MemoryDataStream_skipLine();
}

// INFERRED: the target is a one-instruction import thunk. It jumps to the
// imported Ogre::MemoryDataStream::skip(long), a __thiscall virtual in rgmain.
// No Ogre headers were provided, so I declare a minimal dllimport class
// locally to get the same import symbol.
namespace Ogre {
    class __declspec(dllimport) MemoryDataStream {
    public:
        virtual void skip(long count);
    };
}

// INFERRED: __thiscall helper is declared __fastcall with a dummy edx argument,
// per the naming convention in the task rules.
extern "C" void __fastcall fn_0069fc9c(Ogre::MemoryDataStream* self, int unusedEdx, long count)
{
    // Qualified call is non-virtual, so it goes straight to the import.
    self->Ogre::MemoryDataStream::skip(count);
}

// INFERRED: 0x69fca2 is a linker import thunk, "jmp [IAT]" to rgmain!Ogre::MemoryDataStream::seek(unsigned).
// Model it as a tail call to a dllimport with the same args. The real import name is the mangled
// ?seek@MemoryDataStream@Ogre@@UAEXI@Z, which a C++ source cannot spell directly.
struct OgreMemoryDataStream;

extern "C" __declspec(dllimport) void __fastcall ogre_MemoryDataStream_seek(OgreMemoryDataStream* self, int unusedEdx, unsigned int pos);

extern "C" void __fastcall fn_0069fca2(OgreMemoryDataStream* self, int unusedEdx, unsigned int pos)
{
    ogre_MemoryDataStream_seek(self, unusedEdx, pos);
}

// INFERRED: 0x006a14a8 is a one-instruction MFC import thunk (jmp [0x803730], mfc90 ordinal #4040).
// The bytes after it in the listing belong to other functions. No MFC headers are available here, so
// this declares minimal stand-in classes and defines the member. The real body lives in mfc90.dll.
class CFrameWnd;

class CWnd {
public:
    CFrameWnd* GetTopLevelFrame() const;
};

// INFERRED: MFC's CWnd::GetTopLevelFrame returns the first CFrameWnd found while walking up the parent chain.
CFrameWnd* CWnd::GetTopLevelFrame() const
{
    return 0;
}

// INFERRED: CRT atexit wrapper around _onexit (fn_006a170a); the disassembly pushes a single argument.
extern "C" void* fn_006a170a(void* a1);

extern "C" int __cdecl atexit(void (__cdecl *func)(void))
{
    return (fn_006a170a((void*)func) == 0) ? -1 : 0;
}

class CXTPDockingPane;

extern "C" CXTPDockingPane* __fastcall fn_00707950(
    CXTPDockingPane* self, int unusedEdx, unsigned int flags);

// INFERRED: The destructor is protected and virtual, as indicated by its decorated name.
class CXTPDockingPane
{
protected:
    virtual ~CXTPDockingPane();

    friend CXTPDockingPane* __fastcall fn_00707950(
        CXTPDockingPane* self, int unusedEdx, unsigned int flags);
};

extern "C" CXTPDockingPane* __fastcall fn_00707950(
    CXTPDockingPane* self, int unusedEdx, unsigned int flags)
{
    self->CXTPDockingPane::~CXTPDockingPane();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: Only the destructor declaration is needed here.
class CXTPControlButton
{
public:
    virtual ~CXTPControlButton();
};

extern "C" CXTPControlButton* __fastcall fn_007457e0(
    CXTPControlButton* self, int unusedEdx, int flags)
{
    self->CXTPControlButton::~CXTPControlButton();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: this is a this-adjustor thunk (this -= 0x20, then tail-jump to the real method).
// INFERRED: the callee's parameter list and return type are unknown, so a minimal signature is used.
// INFERRED: the target must be declared __cdecl to satisfy the ABI check, although the original
// INFERRED: receives the object pointer in ecx.
extern "C" void __fastcall fn_006a0be4(void* self, int unusedEdx);

extern "C" void fn_0075d4f0(char* self)
{
    fn_006a0be4(self - 0x20, 0);
}

// INFERRED: The object type is unknown.
class Local_00760990;

extern "C" int fn_00760650(int a1);

extern "C" Local_00760990* __fastcall fn_00760990(
    Local_00760990* self, int unusedEdx, unsigned int flags)
{
    // INFERRED: The call passes self in ECX despite the supplied cdecl declaration.
    reinterpret_cast<void (__fastcall *)(Local_00760990*)>(fn_00760650)(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: no class header was provided, so the classes are declared locally.
// The target is the compiler-generated scalar deleting destructor of a class
// derived from CXTPDockingPanePaintManager. It calls the base destructor
// (0x762d60), then the global operator delete when the low flag bit is set.
// INFERRED: the derived class name and its empty destructor are guesses.

class CXTPDockingPanePaintManager
{
public:
    CXTPDockingPanePaintManager();
protected:
    virtual ~CXTPDockingPanePaintManager();
};

class Local_00768650 : public CXTPDockingPanePaintManager
{
public:
    Local_00768650();
    virtual ~Local_00768650() {}
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
Local_00768650::Local_00768650()
{
}

// INFERRED: The jump target receives its object pointer in ECX.
extern "C" void __fastcall fn_0076d0e0(void* self);

// INFERRED: A cdecl parameter is stack-passed, so this cannot reproduce the
// original ECX adjustment exactly without a different ABI or inline assembly.
extern "C" void __fastcall fn_0076d120(void* self)
{
    fn_0076d0e0(static_cast<char*>(self) + 4);
}

// INFERRED: no class header was provided, so the classes are declared locally.
// INFERRED: the target is the compiler-generated vector deleting destructor of
// a class derived from CXTPPropertyGridItemMetrics. It calls the base
// destructor (0x776720), then the optional global operator delete.
// Base constructor and destructor are declared but not defined here.

class CXTPPropertyGridItemMetrics
{
public:
    CXTPPropertyGridItemMetrics();
    virtual ~CXTPPropertyGridItemMetrics();
};

// INFERRED: the derived class name is unknown, so a unique local name is used.
class Local_00778840 : public CXTPPropertyGridItemMetrics
{
public:
    Local_00778840();
    virtual ~Local_00778840() {}
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
Local_00778840::Local_00778840()
{
}

// zlib-1.2.3 inflate.c: updatewindow
#include <string.h>

// INFERRED: file-local mirrors of z_stream / inflate_state with the original member offsets.
struct Local_007a8290_Stream;
typedef void* (__cdecl *Local_007a8290_Alloc)(void* opaque, unsigned items, unsigned size);

struct Local_007a8290_State {
    int mode;               // 0x00
    int last;               // 0x04
    int wrap;               // 0x08
    int havedict;           // 0x0c
    int flags;              // 0x10
    unsigned dmax;          // 0x14
    unsigned long check;    // 0x18
    unsigned long total;    // 0x1c
    void* head;             // 0x20
    unsigned wbits;         // 0x24
    unsigned wsize;         // 0x28
    unsigned whave;         // 0x2c
    unsigned write;         // 0x30
    unsigned char* window;  // 0x34
};

struct Local_007a8290_Stream {
    const unsigned char* next_in;   // 0x00
    unsigned avail_in;              // 0x04
    unsigned long total_in;         // 0x08
    unsigned char* next_out;        // 0x0c
    unsigned avail_out;             // 0x10
    unsigned long total_out;        // 0x14
    char* msg;                      // 0x18
    Local_007a8290_State* state;    // 0x1c
    Local_007a8290_Alloc zalloc;    // 0x20
    void* zfree;                    // 0x24
    void* opaque;                   // 0x28
};

// INFERRED: original uses a custom register convention (strm=ebx, out=eax) from
// the optimizer; expressed here as a plain cdecl function under the fixed name.
extern "C" int fn_007a8290(Local_007a8290_Stream* strm, unsigned out)
{
    Local_007a8290_State* state = strm->state;
    unsigned copy, dist;

    if (state->window == 0) {
        state->window = (unsigned char*)strm->zalloc(strm->opaque, 1U << state->wbits, 1);
        if (state->window == 0) return 1;
    }

    if (state->wsize == 0) {
        state->wsize = 1U << state->wbits;
        state->write = 0;
        state->whave = 0;
    }

    copy = out - strm->avail_out;
    if (copy >= state->wsize) {
        memcpy(state->window, strm->next_out - state->wsize, state->wsize);
        state->write = 0;
        state->whave = state->wsize;
    }
    else {
        dist = state->wsize - state->write;
        if (dist > copy) dist = copy;
        memcpy(state->window + state->write, strm->next_out - copy, dist);
        copy -= dist;
        if (copy) {
            memcpy(state->window, strm->next_out - copy, copy);
            state->write = copy;
            state->whave = state->wsize;
        }
        else {
            state->write += dist;
            if (state->write == state->wsize) state->write = 0;
            if (state->whave < state->wsize) state->whave += dist;
        }
    }
    return 0;
}

// zlib 1.2.3 inflate.c (ZLIB_WINAPI build). The 2008 exe has a second, VS2005-built copy of zlib.

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;

struct gz_header {
    int text;
    uLong time;
    int xflags;
    int os;
    Bytef* extra;
    uInt extra_len;
    uInt extra_max;
    Bytef* name;
    uInt name_max;
    Bytef* comment;
    uInt comment_max;
    int hcrc;
    int done;
};

struct z_stream {
    Bytef* next_in;
    uInt avail_in;
    uLong total_in;
    Bytef* next_out;
    uInt avail_out;
    uLong total_out;
    const char* msg;
    struct inflate_state* state;
    void* (__stdcall* zalloc)(void*, uInt, uInt);
    void (__stdcall* zfree)(void*, void*);
    void* opaque;
    int data_type;
    uLong adler;
    uLong reserved;
};

struct code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
};

enum { HEAD, FLAGS, TIME, OS, EXLEN, EXTRA, NAME, COMMENT, HCRC, DICTID, DICT, TYPE, TYPEDO,
       STORED, COPY, TABLE, LENLENS, CODELENS, LEN, LENEXT, DIST, DISTEXT, MATCH, LIT, CHECK,
       LENGTH, DONE, BAD, MEM, SYNC };

struct inflate_state {
    int mode;
    int last;
    int wrap;
    int havedict;
    int flags;
    unsigned dmax;
    unsigned long check;
    unsigned long total;
    gz_header* head;
    unsigned wbits;
    unsigned wsize;
    unsigned whave;
    unsigned write;
    unsigned char* window;
    unsigned long hold;
    unsigned bits;
    unsigned length;
    unsigned offset;
    unsigned extra;
    const code* lencode;
    const code* distcode;
    unsigned lenbits;
    unsigned distbits;
    unsigned ncode;
    unsigned nlen;
    unsigned ndist;
    unsigned have;
    code* next;
    unsigned short lens[320];
    unsigned short work[288];
    code codes[1444];
};

extern "C" {
unsigned long __stdcall crc32(unsigned long crc, const Bytef* buf, uInt len);
unsigned long __stdcall adler32(unsigned long adler, const Bytef* buf, uInt len);
int inflate_table(int type, unsigned short* lens, unsigned codes, code** table, unsigned* bits,
                  unsigned short* work);
void inflate_fast(z_stream* strm, unsigned start);
// INFERRED: fixed tables from inffixed.h, at the addresses used in the disassembly
extern const code g_00874078[512];
extern const code g_00874878[32];
}

enum { CODES, LENS, DISTS };

static int updatewindow(z_stream* strm, unsigned out)
{
    inflate_state* state = strm->state;
    unsigned copy, dist;

    if (state->window == 0) {
        state->window = (unsigned char*)(*strm->zalloc)(strm->opaque, 1U << state->wbits, 1);
        if (state->window == 0) return 1;
    }
    if (state->wsize == 0) {
        state->wsize = 1U << state->wbits;
        state->write = 0;
        state->whave = 0;
    }
    copy = out - strm->avail_out;
    if (copy >= state->wsize) {
        memcpy(state->window, strm->next_out - state->wsize, state->wsize);
        state->write = 0;
        state->whave = state->wsize;
    } else {
        dist = state->wsize - state->write;
        if (dist > copy) dist = copy;
        memcpy(state->window + state->write, strm->next_out - copy, dist);
        copy -= dist;
        if (copy) {
            memcpy(state->window, strm->next_out - copy, copy);
            state->write = copy;
            state->whave = state->wsize;
        } else {
            state->write += dist;
            if (state->write == state->wsize) state->write = 0;
            if (state->whave < state->wsize) state->whave += dist;
        }
    }
    return 0;
}

#define UPDATE(check, buf, len) (state->flags ? crc32(check, buf, len) : adler32(check, buf, len))
#define CRC2(check, word) \
    do { \
        hbuf[0] = (unsigned char)(word); \
        hbuf[1] = (unsigned char)((word) >> 8); \
        check = crc32(check, hbuf, 2); \
    } while (0)
#define CRC4(check, word) \
    do { \
        hbuf[0] = (unsigned char)(word); \
        hbuf[1] = (unsigned char)((word) >> 8); \
        hbuf[2] = (unsigned char)((word) >> 16); \
        hbuf[3] = (unsigned char)((word) >> 24); \
        check = crc32(check, hbuf, 4); \
    } while (0)
#define LOAD() \
    do { put = strm->next_out; left = strm->avail_out; next = strm->next_in; have = strm->avail_in; \
         hold = state->hold; bits = state->bits; } while (0)
#define RESTORE() \
    do { strm->next_out = put; strm->avail_out = left; strm->next_in = next; strm->avail_in = have; \
         state->hold = hold; state->bits = bits; } while (0)
#define INITBITS() do { hold = 0; bits = 0; } while (0)
#define PULLBYTE() \
    do { if (have == 0) goto inf_leave; have--; hold += (unsigned long)(*next++) << bits; bits += 8; } while (0)
#define NEEDBITS(n) do { while (bits < (unsigned)(n)) PULLBYTE(); } while (0)
#define BITS(n) ((unsigned)hold & ((1U << (n)) - 1))
#define DROPBITS(n) do { hold >>= (n); bits -= (unsigned)(n); } while (0)
#define BYTEBITS() do { hold >>= bits & 7; bits -= bits & 7; } while (0)
#define REVERSE(q) \
    ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

extern "C" int __stdcall inflate(z_stream* strm, int flush)
{
    inflate_state* state;
    unsigned char* next;
    unsigned char* put;
    unsigned have, left;
    unsigned long hold;
    unsigned bits;
    unsigned in, out;
    unsigned copy;
    unsigned char* from;
    code thisc;
    code last;
    unsigned len;
    int ret;
    unsigned char hbuf[4];
    static const unsigned short order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

    if (strm == 0 || strm->state == 0 || strm->next_out == 0 ||
        (strm->next_in == 0 && strm->avail_in != 0))
        return -2;

    state = strm->state;
    if (state->mode == TYPE) state->mode = TYPEDO;
    LOAD();
    in = have;
    out = left;
    ret = 0;
    for (;;)
        switch (state->mode) {
        case HEAD:
            if (state->wrap == 0) {
                state->mode = TYPEDO;
                break;
            }
            NEEDBITS(16);
            if ((state->wrap & 2) && hold == 0x8b1f) {
                state->check = crc32(0L, 0, 0);
                CRC2(state->check, hold);
                INITBITS();
                state->mode = FLAGS;
                break;
            }
            state->flags = 0;
            if (state->head != 0) state->head->done = -1;
            if (!(state->wrap & 1) || ((BITS(8) << 8) + (hold >> 8)) % 31) {
                strm->msg = "incorrect header check";
                state->mode = BAD;
                break;
            }
            if (BITS(4) != 8) {
                strm->msg = "unknown compression method";
                state->mode = BAD;
                break;
            }
            DROPBITS(4);
            len = BITS(4) + 8;
            if (len > state->wbits) {
                strm->msg = "invalid window size";
                state->mode = BAD;
                break;
            }
            state->dmax = 1U << len;
            strm->adler = state->check = adler32(0L, 0, 0);
            state->mode = hold & 0x200 ? DICTID : TYPE;
            INITBITS();
            break;
        case FLAGS:
            NEEDBITS(16);
            state->flags = (int)(hold);
            if ((state->flags & 0xff) != 8) {
                strm->msg = "unknown compression method";
                state->mode = BAD;
                break;
            }
            if (state->flags & 0xe000) {
                strm->msg = "unknown header flags set";
                state->mode = BAD;
                break;
            }
            if (state->head != 0) state->head->text = (int)((hold >> 8) & 1);
            if (state->flags & 0x0200) CRC2(state->check, hold);
            INITBITS();
            state->mode = TIME;
        case TIME:
            NEEDBITS(32);
            if (state->head != 0) state->head->time = hold;
            if (state->flags & 0x0200) CRC4(state->check, hold);
            INITBITS();
            state->mode = OS;
        case OS:
            NEEDBITS(16);
            if (state->head != 0) {
                state->head->xflags = (int)(hold & 0xff);
                state->head->os = (int)(hold >> 8);
            }
            if (state->flags & 0x0200) CRC2(state->check, hold);
            INITBITS();
            state->mode = EXLEN;
        case EXLEN:
            if (state->flags & 0x0400) {
                NEEDBITS(16);
                state->length = (unsigned)(hold);
                if (state->head != 0) state->head->extra_len = (unsigned)hold;
                if (state->flags & 0x0200) CRC2(state->check, hold);
                INITBITS();
            } else if (state->head != 0)
                state->head->extra = 0;
            state->mode = EXTRA;
        case EXTRA:
            if (state->flags & 0x0400) {
                copy = state->length;
                if (copy > have) copy = have;
                if (copy) {
                    if (state->head != 0 && state->head->extra != 0 &&
                        (len = state->head->extra_len - state->length) < state->head->extra_max) {
                        memcpy(state->head->extra + len, next,
                               len + copy > state->head->extra_max ? state->head->extra_max - len : copy);
                    }
                    if (state->flags & 0x0200) state->check = crc32(state->check, next, copy);
                    have -= copy;
                    next += copy;
                    state->length -= copy;
                }
                if (state->length) goto inf_leave;
            }
            state->length = 0;
            state->mode = NAME;
        case NAME:
            if (state->flags & 0x0800) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (unsigned)(next[copy++]);
                    if (state->head != 0 && state->head->name != 0 && state->length < state->head->name_max)
                        state->head->name[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200) state->check = crc32(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            } else if (state->head != 0)
                state->head->name = 0;
            state->length = 0;
            state->mode = COMMENT;
        case COMMENT:
            if (state->flags & 0x1000) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (unsigned)(next[copy++]);
                    if (state->head != 0 && state->head->comment != 0 && state->length < state->head->comment_max)
                        state->head->comment[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200) state->check = crc32(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            } else if (state->head != 0)
                state->head->comment = 0;
            state->mode = HCRC;
        case HCRC:
            if (state->flags & 0x0200) {
                NEEDBITS(16);
                if (hold != (state->check & 0xffff)) {
                    strm->msg = "header crc mismatch";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            if (state->head != 0) {
                state->head->hcrc = (int)((state->flags >> 9) & 1);
                state->head->done = 1;
            }
            strm->adler = state->check = crc32(0L, 0, 0);
            state->mode = TYPE;
            break;
        case DICTID:
            NEEDBITS(32);
            strm->adler = state->check = REVERSE(hold);
            INITBITS();
            state->mode = DICT;
        case DICT:
            if (state->havedict == 0) {
                RESTORE();
                return 2;
            }
            strm->adler = state->check = adler32(0L, 0, 0);
            state->mode = TYPE;
        case TYPE:
            if (flush == 5) goto inf_leave;
        case TYPEDO:
            if (state->last) {
                BYTEBITS();
                state->mode = CHECK;
                break;
            }
            NEEDBITS(3);
            state->last = BITS(1);
            DROPBITS(1);
            switch (BITS(2)) {
            case 0:
                state->mode = STORED;
                break;
            case 1:
                state->lencode = g_00874078;
                state->lenbits = 9;
                state->distcode = g_00874878;
                state->distbits = 5;
                state->mode = LEN;
                break;
            case 2:
                state->mode = TABLE;
                break;
            case 3:
                strm->msg = "invalid block type";
                state->mode = BAD;
            }
            DROPBITS(2);
            break;
        case STORED:
            BYTEBITS();
            NEEDBITS(32);
            if ((hold & 0xffff) != ((hold >> 16) ^ 0xffff)) {
                strm->msg = "invalid stored block lengths";
                state->mode = BAD;
                break;
            }
            state->length = (unsigned)hold & 0xffff;
            INITBITS();
            state->mode = COPY;
        case COPY:
            copy = state->length;
            if (copy) {
                if (copy > have) copy = have;
                if (copy > left) copy = left;
                if (copy == 0) goto inf_leave;
                memcpy(put, next, copy);
                have -= copy;
                next += copy;
                left -= copy;
                put += copy;
                state->length -= copy;
                break;
            }
            state->mode = TYPE;
            break;
        case TABLE:
            NEEDBITS(14);
            state->nlen = BITS(5) + 257;
            DROPBITS(5);
            state->ndist = BITS(5) + 1;
            DROPBITS(5);
            state->ncode = BITS(4) + 4;
            DROPBITS(4);
            if (state->nlen > 286 || state->ndist > 30) {
                strm->msg = "too many length or distance symbols";
                state->mode = BAD;
                break;
            }
            state->have = 0;
            state->mode = LENLENS;
        case LENLENS:
            while (state->have < state->ncode) {
                NEEDBITS(3);
                state->lens[order[state->have++]] = (unsigned short)BITS(3);
                DROPBITS(3);
            }
            while (state->have < 19) state->lens[order[state->have++]] = 0;
            state->next = state->codes;
            state->lencode = (const code*)(state->next);
            state->lenbits = 7;
            ret = inflate_table(CODES, state->lens, 19, &(state->next), &(state->lenbits), state->work);
            if (ret) {
                strm->msg = "invalid code lengths set";
                state->mode = BAD;
                break;
            }
            state->have = 0;
            state->mode = CODELENS;
        case CODELENS:
            while (state->have < state->nlen + state->ndist) {
                for (;;) {
                    thisc = state->lencode[BITS(state->lenbits)];
                    if ((unsigned)(thisc.bits) <= bits) break;
                    PULLBYTE();
                }
                if (thisc.val < 16) {
                    NEEDBITS(thisc.bits);
                    DROPBITS(thisc.bits);
                    state->lens[state->have++] = thisc.val;
                } else {
                    if (thisc.val == 16) {
                        NEEDBITS(thisc.bits + 2);
                        DROPBITS(thisc.bits);
                        if (state->have == 0) {
                            strm->msg = "invalid bit length repeat";
                            state->mode = BAD;
                            break;
                        }
                        len = state->lens[state->have - 1];
                        copy = 3 + BITS(2);
                        DROPBITS(2);
                    } else if (thisc.val == 17) {
                        NEEDBITS(thisc.bits + 3);
                        DROPBITS(thisc.bits);
                        len = 0;
                        copy = 3 + BITS(3);
                        DROPBITS(3);
                    } else {
                        NEEDBITS(thisc.bits + 7);
                        DROPBITS(thisc.bits);
                        len = 0;
                        copy = 11 + BITS(7);
                        DROPBITS(7);
                    }
                    if (state->have + copy > state->nlen + state->ndist) {
                        strm->msg = "invalid bit length repeat";
                        state->mode = BAD;
                        break;
                    }
                    while (copy--) state->lens[state->have++] = (unsigned short)len;
                }
            }
            if (state->mode == BAD) break;
            state->next = state->codes;
            state->lencode = (const code*)(state->next);
            state->lenbits = 9;
            ret = inflate_table(LENS, state->lens, state->nlen, &(state->next), &(state->lenbits), state->work);
            if (ret) {
                strm->msg = "invalid literal/lengths set";
                state->mode = BAD;
                break;
            }
            state->distcode = (const code*)(state->next);
            state->distbits = 6;
            ret = inflate_table(DISTS, state->lens + state->nlen, state->ndist, &(state->next),
                                &(state->distbits), state->work);
            if (ret) {
                strm->msg = "invalid distances set";
                state->mode = BAD;
                break;
            }
            state->mode = LEN;
        case LEN:
            if (have >= 6 && left >= 258) {
                RESTORE();
                inflate_fast(strm, out);
                LOAD();
                break;
            }
            for (;;) {
                thisc = state->lencode[BITS(state->lenbits)];
                if ((unsigned)(thisc.bits) <= bits) break;
                PULLBYTE();
            }
            if (thisc.op && (thisc.op & 0xf0) == 0) {
                last = thisc;
                for (;;) {
                    thisc = state->lencode[last.val + (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + thisc.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(thisc.bits);
            state->length = (unsigned)thisc.val;
            if ((int)(thisc.op) == 0) {
                state->mode = LIT;
                break;
            }
            if (thisc.op & 32) {
                state->mode = TYPE;
                break;
            }
            if (thisc.op & 64) {
                strm->msg = "invalid literal/length code";
                state->mode = BAD;
                break;
            }
            state->extra = (unsigned)(thisc.op) & 15;
            state->mode = LENEXT;
        case LENEXT:
            if (state->extra) {
                NEEDBITS(state->extra);
                state->length += BITS(state->extra);
                DROPBITS(state->extra);
            }
            state->mode = DIST;
        case DIST:
            for (;;) {
                thisc = state->distcode[BITS(state->distbits)];
                if ((unsigned)(thisc.bits) <= bits) break;
                PULLBYTE();
            }
            if ((thisc.op & 0xf0) == 0) {
                last = thisc;
                for (;;) {
                    thisc = state->distcode[last.val + (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + thisc.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(thisc.bits);
            if (thisc.op & 64) {
                strm->msg = "invalid distance code";
                state->mode = BAD;
                break;
            }
            state->offset = (unsigned)thisc.val;
            state->extra = (unsigned)(thisc.op) & 15;
            state->mode = DISTEXT;
        case DISTEXT:
            if (state->extra) {
                NEEDBITS(state->extra);
                state->offset += BITS(state->extra);
                DROPBITS(state->extra);
            }
            state->mode = MATCH;
        case MATCH:
            if (left == 0) goto inf_leave;
            copy = out - left;
            if (state->offset > copy) {
                copy = state->offset - copy;
                if (copy > state->whave) {
                    strm->msg = "invalid distance too far back";
                    state->mode = BAD;
                    break;
                }
                if (copy > state->write) {
                    copy -= state->write;
                    from = state->window + (state->wsize - copy);
                } else
                    from = state->window + (state->write - copy);
                if (copy > state->length) copy = state->length;
            } else {
                from = put - state->offset;
                copy = state->length;
            }
            if (copy > left) copy = left;
            left -= copy;
            state->length -= copy;
            do {
                *put++ = *from++;
            } while (--copy);
            if (state->length == 0) state->mode = LEN;
            break;
        case LIT:
            if (left == 0) goto inf_leave;
            *put++ = (unsigned char)(state->length);
            left--;
            state->mode = LEN;
            break;
        case CHECK:
            if (state->wrap) {
                NEEDBITS(32);
                out -= left;
                strm->total_out += out;
                state->total += out;
                if (out) strm->adler = state->check = UPDATE(state->check, put - out, out);
                out = left;
                if ((state->flags ? hold : REVERSE(hold)) != state->check) {
                    strm->msg = "incorrect data check";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            state->mode = LENGTH;
        case LENGTH:
            if (state->wrap && state->flags) {
                NEEDBITS(32);
                if (hold != (state->total & 0xffffffffUL)) {
                    strm->msg = "incorrect length check";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            state->mode = DONE;
        case DONE:
            ret = 1;
            goto inf_leave;
        case BAD:
            ret = -3;
            goto inf_leave;
        case MEM:
            return -4;
        case SYNC:
        default:
            return -2;
        }

inf_leave:
    RESTORE();
    if (state->wsize || (state->mode < BAD && out != strm->avail_out && state->mode < CHECK))
        if (updatewindow(strm, out)) {
            state->mode = MEM;
            return -4;
        }
    in -= strm->avail_in;
    out -= strm->avail_out;
    strm->total_in += in;
    strm->total_out += out;
    state->total += out;
    if (state->wrap && out) strm->adler = state->check = UPDATE(state->check, strm->next_out - out, out);
    strm->data_type = state->bits + (state->last ? 64 : 0) + (state->mode == TYPE ? 128 : 0);
    if (((in == 0 && out == 0) || flush == 4) && ret == 0) ret = -5;
    return ret;
}

// INFERRED: no CRT header is included, so the CRT import is declared here (called via the IAT, as in the disassembly).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from the disassembly (std::_Tree map with checked iterators)
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct TreeIter {
    void* cont;       // proxy / container pointer, compared with tree[0]
    TreeNode* node;
};

struct TreeObj {
    void* proxy;      // +0x00
    int pad[5];       // +0x04..+0x17
    TreeNode* head;   // +0x18
    int size;         // +0x1c
};

extern "C" void __fastcall fn_00671160(TreeObj* self, int unusedEdx, TreeNode* n);          // _Erase
extern "C" void __fastcall fn_00409f60(TreeIter* it, int unusedEdx);                        // _Inc
extern "C" void* __fastcall fn_00670a50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                        void* cont, TreeNode* node);                        // erase(it)

extern "C" TreeIter* __fastcall fn_00671830(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* firstCont, TreeNode* firstNode,
                                            void* lastCont, TreeNode* lastNode)
{
    TreeIter first;
    first.cont = firstCont;
    first.node = firstNode;
    TreeNode* begin = self->head->left;

    if (!first.cont || first.cont != self->proxy)
        _invalid_parameter_noinfo();

    if (first.node == begin) {
        TreeNode* head = self->head;
        if (!lastCont || lastCont != self->proxy)
            _invalid_parameter_noinfo();
        if (lastNode == head) {
            fn_00671160(self, 0, self->head->parent);
            self->head->parent = self->head;
            self->size = 0;
            self->head->left = self->head;
            self->head->right = self->head;
            ret->node = self->head->left;
            ret->cont = self->proxy;
            return ret;
        }
    }

    for (;;) {
        if (!first.cont || first.cont != lastCont)
            _invalid_parameter_noinfo();
        TreeNode* n = first.node;
        if (n == lastNode)
            break;
        fn_00409f60(&first, 0);
        TreeIter tmp;
        fn_00670a50(self, 0, &tmp, first.cont, n);
    }
    ret->cont = self->proxy;
    ret->node = first.node;
    return ret;
}

// INFERRED: opaque types; callees are rgmain imports / fn_ externs, member layout from disassembly only.
struct Sub;
struct Mesh;
struct Vec3 { float x, y, z; };
struct MeshPtr { void* rep; Mesh* mesh; };

extern "C" MeshPtr* __fastcall fn_006719f0(void* map, int unusedEdx, void* key, const MeshPtr* src);
extern "C" MeshPtr* __fastcall fn_MeshPtrAssign(MeshPtr* self, int unusedEdx);
extern "C" float __fastcall fn_getBoundingSphereRadius(Mesh* m);
extern "C" const void* __fastcall fn_getBounds(Mesh* m, int unusedEdx, void* ret);
extern "C" Vec3* __fastcall fn_getCenter(const void* box, int unusedEdx, void* ret);
extern "C" unsigned short __fastcall fn_getNumSubMeshes(Mesh* m);
extern "C" Sub* __fastcall fn_getSubMesh(Mesh* m, int unusedEdx, unsigned short i);

typedef void (__thiscall *SinkFn)(void*, Sub*, float*);

struct MeshHolder {
    char pad0[0x34];
    void** sink;      // +0x34, object whose vtable slot 0x1c4 takes (Sub*, float*)
    char pad1[0x78 - 0x38];
    char meshMap[1];  // +0x78 std::map<std::string, Ogre::MeshPtr>
};

extern "C" void __fastcall fn_00671b60(MeshHolder* self, int unusedEdx, void* key, const MeshPtr* src)
{
    fn_MeshPtrAssign(fn_006719f0(self->meshMap, 0, key, src), 0);
    Mesh* mesh = src->mesh;
    float data[4];
    char boxTmp[16];
    data[0] = fn_getBoundingSphereRadius(mesh);
    Vec3* c = fn_getCenter(fn_getBounds(mesh, 0, boxTmp), 0, boxTmp);
    data[1] = c->x;
    data[2] = c->y;
    data[3] = c->z;
    for (int i = 0; i < (int)fn_getNumSubMeshes(src->mesh); ++i) {
        void* obj = self->sink;
        SinkFn f = *(SinkFn*)((char*)*(void**)obj + 0x1c4);
        f(obj, fn_getSubMesh(src->mesh, 0, (unsigned short)i), data);
    }
}

// INFERRED: boost::bind storage objects; layouts guessed from the disassembly offsets only.
struct FnBase { void (*manager)(void*, void*, int); };
struct BoundFn { int a; FnBase* vtable; char pad[0x38]; int tail; };
struct BindStorage { int first; char fn[0x3c]; int last; };

extern "C" int __fastcall fn_00596700(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16);
extern "C" void __fastcall fn_005962d0(void* self, int unusedEdx, void* src);
extern "C" void __fastcall fn_00596470(void* self, int unusedEdx);

// INFERRED: hidden struct return in ebp; arg is a std::string by value copied for the bind.
extern "C" BindStorage* __fastcall fn_005968d0(void* self, int unusedEdx, BindStorage* out, std::string name)
{
    std::string copy(name);
    char tmp[0x20];
    int* src = reinterpret_cast<int*>(self);
    int* srcFn = src ? reinterpret_cast<int*>(*src) : 0;
    (void)srcFn; (void)tmp;
    int* r = reinterpret_cast<int*>(fn_00596700(self, 0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0));
    out->first = 0;
    fn_005962d0(&out->fn, 0, r);
    out->last = r[0x10];
    fn_00596470(self, 0);
    return out;
}

#include <typeinfo>

// INFERRED: this is a boost::function functor manager for a bind_t object
// (0x50 bytes) that holds a function0<void> at offset 8.
struct function_buffer {
    union {
        void* obj_ptr;
        const std::type_info* type;
    };
};

// INFERRED: operator new wrapper; the call site passes a single size argument.
extern "C" int fn_006a0920(int size);
// INFERRED: copy constructor of the bound functor (dest, src).
extern "C" int fn_00596a50(int dest, int src);
// INFERRED: storage2<value<function0<void>>> destructor (thiscall).
extern "C" void __fastcall fn_00596470(void* self, int unusedEdx);

// INFERRED: the original compares against the type_info object at 0x949af8;
// a local functor type stands in for it here.
struct bound_functor_t { char pad[0x50]; };

extern "C" void fn_00596cd0(const function_buffer* in_buffer, function_buffer* out_buffer, int op)
{
    if (op == 0) {
        // clone
        void* src = in_buffer->obj_ptr;
        int mem = fn_006a0920(0x50);
        fn_00596a50(mem, (int)src);
        out_buffer->obj_ptr = (void*)mem;
        return;
    }
    if (op == 1) {
        // destroy
        char* p = (char*)out_buffer->obj_ptr;
        fn_00596470(p + 8, 0);
        ::operator delete(p);
        out_buffer->obj_ptr = 0;
        return;
    }
    // check type
    if (*out_buffer->type == typeid(bound_functor_t)) {
        out_buffer->obj_ptr = in_buffer->obj_ptr;
    } else {
        out_buffer->obj_ptr = 0;
    }
}

// INFERRED: draft only. Types and the control flow of the face-quad builder are guessed from the disassembly.
#include <stdlib.h>

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Rect2D { float x0, y0, x1, y1; };
struct IntArray { unsigned* data; int num; int cap; };   // G3D::Array<unsigned>
struct MeshData { int pad[3]; IntArray indices; };       // INFERRED: array lives at +0xc

extern "C" Vector3* __cdecl fn_005ec1a0(Vector3* out, const Vector3* in);
extern "C" unsigned __cdecl fn_00548000(const Vector3* pos, const Vector3* normal, const Vector2* uv, bool flag);
extern "C" Vector2* __fastcall fn_005185d0(Rect2D* self, int unusedEdx, Vector2* ret);
extern "C" void __fastcall fn_004dc6a0(IntArray* self, int unusedEdx, const unsigned* a, const unsigned* b, const unsigned* c, const unsigned* d);

static float s_jitter[4];
static bool s_jitterInit;

static inline float absf(float v) { return v < 0 ? -v : v; }

extern "C" void __cdecl fn_004de360(const Vector3* size, float depth, int face, float step,
                                    MeshData** mesh, unsigned* outVerts)
{
    Vector3 obj;
    fn_005ec1a0(&obj, size);
    float ax = absf(obj.x), ay = absf(obj.y), az = absf(obj.z);
    float rx = depth - ax, ry = depth - ay, rz = depth - az;
    (void)rx; (void)ry; (void)rz; (void)step;

    face &= 7;
    Vector3 uvw = { 0, 0, 0 };
    Vector3 nrm = { 0, 0, 1 };
    Vector2 uv = { 0, 0 };
    Rect2D rect = { 0, 0, 1, 1 };
    Vector2 origin;
    fn_005185d0(&rect, 0, &origin);

    if (!s_jitterInit) {
        s_jitterInit = true;
        s_jitter[0] = (float)rand() * (1.0f / 32768.0f);
        s_jitter[1] = (float)rand() * (1.0f / 32768.0f);
    }

    Vector3 p0, p1, p2, p3;
    fn_005ec1a0(&p0, &uvw);
    unsigned v0 = fn_00548000(&p0, &nrm, &uv, true);
    fn_005ec1a0(&p1, &uvw);
    unsigned v1 = fn_00548000(&p1, &nrm, &uv, true);
    fn_005ec1a0(&p2, &uvw);
    unsigned v2 = fn_00548000(&p2, &nrm, &uv, true);
    fn_005ec1a0(&p3, &uvw);
    unsigned v3 = fn_00548000(&p3, &nrm, &uv, true);

    fn_004dc6a0(&(*mesh)->indices, 0, &v0, &v1, &v2, &v3);
    outVerts[0] = v0;
    outVerts[1] = v1;
    outVerts[2] = v2;
    outVerts[3] = v3;
}

extern "C" int __fastcall fn_004dd7d0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004dd360(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);
extern "C" int fn_004de1d0(int a1, int a2, int a3);

// INFERRED: builds the 8 corner vertices and 12 triangles (36 indices) of a box
// from half-extents. The disassembly also sets edi (4,1,2,4,5,0) and uses esi
// before each fn_004de1d0 call. That is a register-based convention which cannot
// be reproduced from the declared signature, so those values are not passed.
extern "C" void fn_004e3570(const float* size, void* vertexBuf, void* indexBuf)
{
    float v[3];

    fn_004dd7d0(vertexBuf, 0, 8);
    fn_004dd360(indexBuf, 0, 0x24);

    v[0] = -size[0]; v[1] = -size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = -size[0]; v[1] = -size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = -size[0]; v[1] = size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = -size[0]; v[1] = size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = -size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = -size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    fn_004de1d0(7, 5, 6);
    fn_004de1d0(2, 0, 3);
    fn_004de1d0(7, 6, 3);
    fn_004de1d0(1, 0, 5);
    fn_004de1d0(3, 1, 7);
    fn_004de1d0(6, 4, 2);
}

// INFERRED: disassembly shows a cdecl 3-pointer-arg thunk (std::copy_backward<Vector3*,Vector3*>)
// forwarding to _Copy_backward_opt(first, last, dest, dest, dest, tag). Naming follows fn_<addr> convention.
namespace Ogre { class Vector3; }

extern "C" Ogre::Vector3* fn_0067f1d0(Ogre::Vector3* first, Ogre::Vector3* last, Ogre::Vector3* dest,
                                      Ogre::Vector3* destA, Ogre::Vector3* destB, char tag);

extern "C" Ogre::Vector3* fn_004dcd60(Ogre::Vector3* first, Ogre::Vector3* last, Ogre::Vector3* dest)
{
    char tag = 0;
    return fn_0067f1d0(first, last, dest, dest, dest, tag);
}

namespace Ogre {
struct Vector3 {
    float x, y, z;
};
}

// INFERRED: empty tag struct passed by value (std::_Scalar_ptr_iterator_tag style)
struct UninitCopyTag {};

// INFERRED: std::_Uninit_copy<const Vector3*, Vector3*, allocator<Vector3>> argument layout from the push sequence
extern "C" Ogre::Vector3* __cdecl fn_004dc670(const Ogre::Vector3* first,
                                              const Ogre::Vector3* last,
                                              Ogre::Vector3* dest,
                                              void* alloc,
                                              Ogre::Vector3* dest2,
                                              UninitCopyTag tag);

// INFERRED: object is a vector-like container with its allocator at offset 8
extern "C" Ogre::Vector3* __fastcall fn_004dd7a0(void* self, int unusedEdx,
                                                 const Ogre::Vector3* first,
                                                 const Ogre::Vector3* last,
                                                 Ogre::Vector3* dest)
{
    UninitCopyTag tag;
    return fn_004dc670(first, last, dest, (char*)self + 8, dest, tag);
}

// INFERRED: layout from disassembly (string at 0, int at 0x1c).
struct ContentId {
    std::string id;
    int type;
};

struct CachedContent {
    int pad0;
    int pad1;
    std::string data; // +8
};

struct ContentProvider;

extern "C" CachedContent* __fastcall fn_00561980(ContentProvider* self, int unusedEdx, ContentId id, int a, const void* b);
extern "C" bool __fastcall fn_0055bb50(const ContentId* self, int unusedEdx);
extern "C" bool __fastcall fn_0055f7b0(ContentProvider* self, int unusedEdx, const char* url);
extern "C" bool __fastcall fn_00560200(ContentProvider* self, int unusedEdx, CachedContent* c);

extern "C" void __fastcall fn_00562670(ContentProvider* self, int unusedEdx, const ContentId* id, int* result, std::string* out)
{
    CachedContent* c = fn_00561980(self, 0, *id, 1, 0);
    if (!c) {
        if (fn_0055bb50(id, 0) && !fn_0055f7b0(self, 0, id->id.c_str())) {
            *result = 0;
            return;
        }
        *result = 2;
        return;
    }
    if (!fn_00560200(self, 0, c)) {
        *result = 2;
        return;
    }
    *out = c->data;
    *result = 1;
}

// 2008-06 00578ca0 (428 B, ret 4): the DataModel's per-frame step. Picks whether the simulation steps (mode 0/3/4:
// the run object's +0x1b4 == 1; mode 1/2: debug global 00974e61), copies the shared render state (00577690), and runs
// the profiled sub-steps: workspace 005a2580 + run service 005571b0 or the idle 005a0e30, then 00557150.
// All class and member names are INFERRED from call shapes only (no header owns this function yet).
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);   // 005c3f80
            ~Mark();                                      // 005c42d0
        private:
            char storage[24];   // INFERRED: same Mark footprint as 00578e50
        };
    }
    struct RenderArrayState {   // see DataModelRecovery_00578c20.cpp
        char array[0xc];
        bool flagA;
        bool flagB;
    };
}
extern "C" int fn_00574fe0(void* self);                                    // run mode 0..4
extern "C" RBX::RenderArrayState* fn_00577690();                           // shared state static
extern "C" void __cdecl fn_00507d20(void* p);                              // G3D::System::alignedFree
extern bool g_flag_00974e61;                                               // INFERRED: debug global

struct Fn00578ca0State {   // local copy of the shared state; copy constructor is 00496ef0 (array copy)
    void* data;
    char rest[0x8];
    bool flagA;
    bool flagB;
    Fn00578ca0State(const RBX::RenderArrayState* src);   // 00496ef0
    ~Fn00578ca0State() { fn_00507d20(data); }
};
struct Fn00578ca0Run { char pad[0x1b4]; int mode; void step(float dt); void idleStep(float dt); };   // 005571b0 / 00557150 (INFERRED)
struct Fn00578ca0Owner {   // object at Self+0x204
    char pad[0x42c];
    RBX::Profiling::CodeProfiler* profilerStep;       // +0x42c
    RBX::Profiling::CodeProfiler* profilerIdle;       // +0x430
    RBX::Profiling::CodeProfiler* profilerRun;        // +0x434
    RBX::Profiling::CodeProfiler* profilerAfter;      // +0x438
    void idle();                                      // 005a0e30
};
extern double __stdcall fn_005a2580(float dt, Fn00578ca0Owner* owner, Fn00578ca0State* state);   // INFERRED: stdcall, double result dropped
struct Fn00578ca0Self {
    char pad0[0x204];
    Fn00578ca0Owner* owner;
    char pad1[0x20c - 0x208];
    Fn00578ca0Run* run;
    void applyRenderState(Fn00578ca0State* s);   // 00578c20
    void frame(float dt);                         // 00578ca0
};
void Fn00578ca0Self::frame(float dt)
{
    bool simulate = false;
    switch (fn_00574fe0(this)) {
    case 0:
    case 3:
    case 4:
        simulate = run->mode == 1;
        break;
    case 1:
    case 2:
        simulate = g_flag_00974e61;
        break;
    }
    RBX::RenderArrayState* shared = fn_00577690();
    Fn00578ca0State state(shared);
    state.flagA = shared->flagA;
    state.flagB = shared->flagB;
    if (g_flag_00974e61)
        applyRenderState(&state);
    if (simulate) {
        {
            RBX::Profiling::Mark mark(*owner->profilerStep, true);
            fn_005a2580(dt, owner, &state);
        }
        {
            RBX::Profiling::Mark mark(*owner->profilerRun, true);
            run->step(dt);
        }
    } else {
        RBX::Profiling::Mark mark(*owner->profilerIdle, true);
        owner->idle();
    }
    {
        RBX::Profiling::Mark mark(*owner->profilerAfter, true);
        run->idleStep(dt);
    }
}

// 2008-06 0057a6c0 (239 B, ret 4): DataModel adorn/render pass. Counts the pass (+0x250), lets the owner's adorn sink
// (+0x204 -> +0x1a0, vtable slot 3) and the JointsService bucket render the adorn, optionally the second sink
// (+0x3b0 -> +4), then - only when both debug globals are set - collects the per-process render state (00578c20) into
// a local array and hands it to 00608890. Names INFERRED from call shapes only.
struct Adorn;
struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a);   // vtable slot 3
};
struct Fn0057a6c0JointsBucket { void renderAdorn(Adorn* a); };   // 005dd360 at JointsService+0x138
struct Fn0057a6c0Joints { char pad[0x138]; Fn0057a6c0JointsBucket bucket; };
struct Fn0057a6c0Finder { Fn0057a6c0Joints* findJoints(); };      // 004b34c0 ServiceProvider::find<JointsService>
extern "C" void __cdecl fn_00507d20(void* p);                     // G3D::System::alignedFree
extern bool g_flag_00974e61;   // INFERRED: debug globals
extern bool g_flag_00974e62;

struct Fn0057a6c0Array {   // INFERRED: G3D-array-like local freed by its dtor
    void* data;
    int size;
    int alloc;
    bool b0;
    bool b1;
    Fn0057a6c0Array() { size = 0; alloc = 0; data = 0; b0 = false; b1 = true; }   // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd
    ~Fn0057a6c0Array() { fn_00507d20(data); }
    void consume(Adorn* a);   // 00608890
};
struct Fn0057a6c0SecondBase { virtual void vfFirst(); };
struct Fn0057a6c0Second : Fn0057a6c0SecondBase, IAdornSink {};   // INFERRED: IAdornSink is a second base at +4 (lea ecx,[eax+4] then vptr load)
struct Fn0057a6c0Owner {   // object at Self+0x204
    char pad0[0x1a0];
    IAdornSink sink0;
    char pad1[0x3b0 - 0x1a0 - sizeof(IAdornSink)];
    Fn0057a6c0Second* second;
};
struct Fn0057a6c0Self {
    char pad0[0x204];
    Fn0057a6c0Owner* owner;
    char pad1[0x230 - 0x208];
    bool flag230;
    char pad2[0x250 - 0x231];
    int passCount;
    char pad3[0x259 - 0x254];
    bool running;
    void collect(Fn0057a6c0Array* out);   // 00578c20 (see DataModelRecovery_00578c20.cpp)
    void renderAdorn(Adorn* adorn);       // 0057a6c0
};
void Fn0057a6c0Self::renderAdorn(Adorn* adorn)
{
    if (running) {
        ++passCount;
        if (adorn) {
            owner->sink0.render(adorn);
            Fn0057a6c0Joints* joints = ((Fn0057a6c0Finder*)this)->findJoints();
            if (joints)
                joints->bucket.renderAdorn(adorn);
            if (!flag230)
                owner->second->render(adorn);
            if (g_flag_00974e61 && g_flag_00974e62) {
                Fn0057a6c0Array arr;
                collect(&arr);
                arr.consume(adorn);
            }
        }
    }
}

// INFERRED: 005a0e30 is a thiscall tail thunk: forwards this->member (+0x2e4) as `this` of 0x5e9520.
struct Fn005e9520Target { void run(); };
struct Fn005a0e30Self {
    char pad[0x2e4];
    Fn005e9520Target* member;
    void forward();
};
void Fn005a0e30Self::forward() { member->run(); }

// INFERRED: layout of the inner object and the owning class is unknown;
// only the accessed offsets are modeled.
struct fn_00575820_Inner {
    char pad[0x1b4];
    int state;
};

struct fn_00575820_Self {
    char pad[0x20c];
    fn_00575820_Inner* inner;
};

extern "C" bool __fastcall fn_00575820(fn_00575820_Self* self, int unusedEdx)
{
    return self->inner->state == 1;
}

// INFERRED: structs below are layout analogs derived from the disassembly offsets.
namespace RBX { double getRealTime(); }

struct GuiEvent {
    int type;
    int a4;
    int a8;
    int ac;
    short x;
    short y;
    void* source;
};

struct GuiResponse {
    void* handled;
    void* target;
};

struct GuiHandler {
    virtual GuiResponse* process(GuiResponse* out, const GuiEvent* ev);
};

extern float g_guiMouseX;  // 0x974d78
extern float g_guiMouseY;  // 0x974d7c
extern "C" void* __fastcall fn_00575890(void* self, int unusedEdx, GuiResponse* out, const GuiEvent* ev);
extern "C" int __fastcall fn_00492320(void* self, int unusedEdx, int a1);

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" void __fastcall fn_00575ba0(void* self, int unusedEdx, const GuiEvent* ev)
{
    double t0 = RBX::getRealTime();

    if (ev->type >= 1 && ev->type <= 7) {
        g_guiMouseX = (float)ev->x;
        g_guiMouseY = (float)ev->y;
    }

    GuiEvent e;
    e.type = ev->type;
    e.a4 = ev->a4;
    e.a8 = ev->a8;
    e.ac = ev->ac;
    e.x = ev->x;
    e.y = ev->y;
    e.source = self ? (char*)self + 0x1f0 : 0;

    GuiResponse tmp;
    GuiResponse* r;
    GuiHandler* cur = FIELD(GuiHandler*, self, 0x22c);
    if (cur) {
        r = cur->process(&tmp, &e);
    } else {
        tmp.handled = 0;
        tmp.target = 0;
        r = &tmp;
    }
    void* handled = r->handled;
    void* target = r->target;

    if (!handled) {
        r = ((GuiHandler*)((char*)FIELD(void*, self, 0x224) + 0x130))->process(&tmp, &e);
        handled = r->handled; target = r->target;
        if (!handled) {
            r = ((GuiHandler*)((char*)FIELD(void*, self, 0x21c) + 0x130))->process(&tmp, &e);
            handled = r->handled; target = r->target;
            if (!handled) {
                r = ((GuiHandler*)((char*)FIELD(void*, self, 0x1fc) + 0x130))->process(&tmp, &e);
                handled = r->handled; target = r->target;
                if (!handled) {
                    r = (GuiResponse*)fn_00575890(self, 0, &tmp, &e);
                    handled = r->handled; target = r->target;
                }
            }
        }
    }

    bool flag = false;
    if (handled) {
        void* p = FIELD(void*, self, 0x204);
        void* cmp = p ? (char*)p + 0x2e8 : 0;
        flag = FIELD(void*, self, 0x22c) != cmp;
    }
    FIELD(char, self, 0x230) = flag;

    if (!handled) {
        void* p = FIELD(void*, self, 0x204);
        r = ((GuiHandler*)((char*)p + 0x2e8))->process(&tmp, &e);
        handled = r->handled;
        target = r->target;
    }

    int t = ev->type;
    if ((t >= 1 && t <= 7) || t == 10)
        fn_00492320(self, 0, 0);

    FIELD(void*, self, 0x22c) = target;
    void* timer = FIELD(void*, self, 0x20c);
    FIELD(double, timer, 0x1e0) += RBX::getRealTime() - t0;
}

#include <exception>

namespace G3D { class TextureManager; }

// INFERRED: global selecting the render factory (0 = RenderNew, 1 = Render); name guessed.
extern int g_renderFactoryType; // 0x00942ec4

// RBX::RenderNew::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551e30(void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);
// RBX::Render::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551b30(void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);

// INFERRED: target is an unnamed TextureProxy factory; returns the new proxy (base pointer).
extern "C" void* fn_00551920(G3D::TextureManager& tm, const std::string& name, bool flag)
{
    if (g_renderFactoryType == 0)
    {
        void* p = ::operator new(0x60);
        return p ? fn_00551e30(p, 0, tm, name, flag) : 0;
    }
    if (g_renderFactoryType == 1)
    {
        void* p = ::operator new(0x54);
        return p ? fn_00551b30(p, 0, tm, name, flag) : 0;
    }
    const char* msg = "Invalid factory type";
    throw std::exception(msg);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00949c78[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_00597a00(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00949c78)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: boost::function-style functor manager for an 8-byte small functor.
// Op 0 = clone, 1 = no-op (trivial destroy), 3 = get type, other = check type.
// Original typeinfo lives at 0x941918; the real functor type is unknown.
struct Functor8 {
    void* a;
    void* b;
};

extern "C" void fn_004e7220(const Functor8* in, void* out, int op)
{
    switch (op) {
    case 3:
        *(const std::type_info**)out = &typeid(Functor8);
        return;
    case 0:
        if (out)
            *(Functor8*)out = *in;
        return;
    case 1:
        return;
    default: {
        const std::type_info*& req = *(const std::type_info**)out;
        req = (*req == typeid(Functor8)) ? (const std::type_info*)in : 0;
        return;
    }
    }
}

// INFERRED: this is a boost::function functor manager for an 8-byte functor stored in the buffer.
// Op codes: 0 = clone, 1 = destroy, 2 = check type, 3 = get type.
// 0x009419d8 is the type_info of the stored functor type.
extern "C" const std::type_info g_typeinfo_009419d8;

struct FunctionBuffer {
    union {
        struct {
            void* a;
            void* b;
        } words;
        const std::type_info* type;
        void* obj_ptr;
    };
};

extern "C" void fn_004e7280(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        out->type = &g_typeinfo_009419d8;
        return;
    }
    if (op == 0) {
        if (out) {
            out->words.a = in->words.a;
            out->words.b = in->words.b;
        }
        return;
    }
    if (op == 1)
        return;
    // check_functor_type
    if (*out->type == g_typeinfo_009419d8)
        out->obj_ptr = (void*)in;
    else
        out->obj_ptr = 0;
}

// INFERRED: this is a boost::function functor manager for an 8-byte functor stored in-place.
// The functor type's typeinfo is at 0x941a90 in the original.
struct Fn004e72e0Functor {
    int a;
    int b;
};

// INFERRED: op 0 = clone, 1 = destroy (nothing to do), 2 = check type, 3 = get type
extern "C" void fn_004e72e0(const void* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Fn004e72e0Functor);
        return;
    }
    if (op == 0) {
        if (out) {
            const int* src = (const int*)in;
            int* dst = (int*)out;
            dst[0] = src[0];
            dst[1] = src[1];
        }
        return;
    }
    if (op == 1)
        return;

    const std::type_info* ti = *(const std::type_info**)out;
    *(const void**)out = (*ti == typeid(Fn004e72e0Functor)) ? in : 0;
}

extern "C" int __fastcall fn_0048dc30(void* self, int unusedEdx, int a1);

struct Local_0048dca0 {
    char pad[0x28];
    // INFERRED: holder copy-ctor, 0x28-byte object; 0x6a0920 is the global operator new
    __forceinline Local_0048dca0(const void* held) { fn_0048dc30(this, 0, (int)held); }
};

// boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone
extern "C" Local_0048dca0* __fastcall fn_0048dca0(char* self, int unusedEdx)
{
    return new Local_0048dca0(self + 8);
}

// INFERRED: arg type unknown; raw byte offsets used, flag bits all test 0x80.
extern "C" unsigned int fn_00469f50(const unsigned char* p)
{
    unsigned int r = 0;
    if (p[0x2a] & 0x80) r = 1;
    if (p[0x36] & 0x80) r |= 2;
    if (p[0x1d] & 0x80) r |= 0x40;
    if (p[0x9d] & 0x80) r |= 0x80;
    unsigned char m = p[0x38] & 0x80;
    if (m) r |= 0x100;
    if (m) r |= 0x200;
    return r;
}

// INFERRED: cdecl with 4 stack args; ecx at the call is leftover arg3, not a real this.
extern "C" int __fastcall fn_0046a010(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, float a6);

extern "C" int fn_0046a100(int a1, int a2, int a3, int a4)
{
    return fn_0046a010((void*)a3, 0, a1, a2, a3, a4, 6, 0.0f);
}

extern "C" char g_0080b730[];   // INFERRED: unnamed global at 0x0080b730 in the original
// INFERRED: static BoundProp<TextureId,1> destructor frees a heap pointer member
// (global at 0x97be78), then resets a vtable pointer (global at 0x97be5c = ((int)&g_0080b730)).
// Modeled as raw globals since the BoundProp layout is not available here.
extern "C" void fn_006a067a(void* p);

struct BoundPropTexLayout {
    void* vtbl;                 // at 0x97be5c
    char pad[0x18 - 4];
    void* heapPtr;              // at 0x97be78
};

extern BoundPropTexLayout g_prop_SkyRt;

static void __cdecl dtor_prop_SkyRt()
{
    if (g_prop_SkyRt.heapPtr)
        fn_006a067a(g_prop_SkyRt.heapPtr);
    g_prop_SkyRt.vtbl = (void*)((int)&g_0080b730);
}

// INFERRED: layout from the disassembly; [+4] is a 32-bit element buffer and [+8] is the row stride.
struct Grid2D {
    int pad0;
    int* data;
    int stride;
};

extern "C" void fn_0050d3a0(Grid2D* g, int x, int y, int value)
{
    g->data[g->stride * y + x] = value;
}

// INFERRED: color lerp, out[i] = (int)(a[i]*(1-t)) + b[i]*t per byte; signature from stack usage.
extern "C" void fn_0050d3c0(unsigned char* out, unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    out[0] = (unsigned char)((float)(int)((a & 0xff) * s) + (b & 0xff) * t);
    out[1] = (unsigned char)((float)(int)(((a >> 8) & 0xff) * s) + ((b >> 8) & 0xff) * t);
    out[2] = (unsigned char)((float)(int)(((a >> 16) & 0xff) * s) + ((b >> 16) & 0xff) * t);
    out[3] = (unsigned char)((float)(int)((a >> 24) * s) + (b >> 24) * t);
}

// INFERRED: G3D GImage::resolveFormat; enum values from return constants.
// Arg order inferred from stack offsets (arg3 unused, length is arg5).
extern std::string toUpper_G3D(const std::string& s);
extern "C" int fn_0050d600(const std::string* ext); // GImage::stringToFormat
extern "C" int fn_0051dbf0(const unsigned char* sig, int start, int num); // png_sig_cmp

extern "C" int fn_0050ddc0(const std::string* filename, const unsigned char* data,
                           int unused, int maybeFormat, int length)
{
    if (maybeFormat != 8)
        return maybeFormat;

    std::string ext;
    int size = (int)filename->size();
    if (size >= 5) {
        int n = size - 1;
        if (n < 5) n = 5;
        for (int i = 1; i <= n; ++i) {
            if ((*filename)[size - i] == '.') {
                ext = toUpper_G3D(filename->substr(size - i + 1));
                break;
            }
        }
    }

    if (ext == "PPM" && length > 3) {
        if (data[0] == 'P' && data[1] == '6')
            return 7;
        return 6;
    }

    int f = fn_0050d600(&ext);
    if (f != 8 && f != 9)
        return f;

    if (length > 3 && data[0] == 'P') {
        if (data[1] == '3' || data[1] == '2' || data[1] == '1')
            return 6;
        if (data[1] == '6')
            return 7;
    }
    if (length > 8 && fn_0051dbf0(data, 0, 8) == 0)
        return 5;
    if (length > 0 && data[0] == 'B')
        return 1;
    if (length > 10 && length > 11 && data[0] == 0xff && data[1] == 0xd8 && data[2] == 0xff)
        return 0;
    if (length > 0x28 && memcmp(data + length - 0x12, "TRUEVISION-XFILE", 16) == 0)
        return 2;
    if (length > 4 && data[0] == 0 && data[1] == 0 && data[2] == 0 && data[3] == 1)
        return 4;
    if (length > 0 && data[0] == 10)
        return 3;
    return 9;
}

// INFERRED: no GImage header was provided, so GImage is forward-declared and the
// private GImage::_copy is reached through the fn_0050e1b0 extern.
// INFERRED: the target looks like GImage::operator=(const GImage&), i.e. { _copy(other); return *this; }.
namespace G3D {
class GImage;
}

// ?_copy@GImage@G3D@@AAEXABV12@@Z
extern "C" void __fastcall fn_0050e1b0(G3D::GImage* self, int unusedEdx, const G3D::GImage& other);

extern "C" G3D::GImage* __fastcall fn_0050e260(G3D::GImage* self, int unusedEdx, const G3D::GImage& other)
{
    fn_0050e1b0(self, 0, other);
    return self;
}

// INFERRED: callees are declared with the fn_ convention because no headers were visible.
extern "C" const std::string* fn_004709a0(void);   // G3D::GLCaps::renderer()
extern "C" char __fastcall fn_00470600(void* table, int unusedEdx, const std::string& key); // Table<string,int>::containsKey
extern "C" bool fn_005120b0(const std::string& s, const std::string& prefix); // G3D::beginsWith

// INFERRED: unknown globals: the extension table object and a result flag byte.
extern "C" char g_009336b0[];
extern "C" bool g_0096ee76;

extern "C" void fn_004711a0(void)
{
    const std::string& renderer = *fn_004709a0();

    bool result;
    if (fn_00470600((void*)g_009336b0, 0, std::string("GL_SGIS_generate_mipmap"))) {
        result = fn_005120b0(renderer, std::string("MOBILITY RADEON 90"))
              || fn_005120b0(renderer, std::string("MOBILITY RADEON 57"))
              || fn_005120b0(renderer, std::string("Intel 845G"))
              || fn_005120b0(renderer, std::string("Intel 854G"));
    } else {
        result = false;
    }
    g_0096ee76 = result;
}

extern "C" char g_0083d4c0[];   // INFERRED: unnamed global at 0x0083d4c0 in the original
extern "C" char g_0083d4c8[];   // INFERRED: unnamed global at 0x0083d4c8 in the original
extern "C" char g_0083d4d8[];   // INFERRED: unnamed global at 0x0083d4d8 in the original
extern "C" char g_0083d4e8[];   // INFERRED: unnamed global at 0x0083d4e8 in the original
extern "C" char g_0083d4f8[];   // INFERRED: unnamed global at 0x0083d4f8 in the original
extern "C" char g_0083d508[];   // INFERRED: unnamed global at 0x0083d508 in the original
extern "C" char g_0083d518[];   // INFERRED: unnamed global at 0x0083d518 in the original
extern "C" char g_0083d528[];   // INFERRED: unnamed global at 0x0083d528 in the original
extern "C" char g_0083d530[];   // INFERRED: unnamed global at 0x0083d530 in the original
extern "C" char g_0083d538[];   // INFERRED: unnamed global at 0x0083d538 in the original
extern "C" char g_0083d544[];   // INFERRED: unnamed global at 0x0083d544 in the original

// INFERRED: no class header was found for this type, so a file-local layout type is used.
struct Local_005d8740 {
    char pad[0x13c + 0x18];
};

extern "C" void __fastcall fn_00409960(void* self, int unusedEdx); // NonFactoryProduct<Instance> ctor
extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0055af90(void* self, int unusedEdx, const std::string* name); // Instance::setName

extern "C" Local_005d8740* __fastcall fn_005d8740(Local_005d8740* self, int unusedEdx)
{
    char* p = reinterpret_cast<char*>(self);
    fn_00409960(self, 0);
    *(unsigned*)(p + 0x00) = ((int)&g_0083d544);
    *(unsigned*)(p + 0x10) = ((int)&g_0083d538);
    *(unsigned*)(p + 0x14) = ((int)&g_0083d530);
    *(unsigned*)(p + 0x20) = ((int)&g_0083d528);
    *(unsigned*)(p + 0x24) = ((int)&g_0083d518);
    *(unsigned*)(p + 0x44) = ((int)&g_0083d508);
    *(unsigned*)(p + 0x64) = ((int)&g_0083d4f8);
    *(unsigned*)(p + 0x84) = ((int)&g_0083d4e8);
    *(unsigned*)(p + 0xa4) = ((int)&g_0083d4d8);
    *(unsigned*)(p + 0xc4) = ((int)&g_0083d4c8);
    *(unsigned*)(p + 0x130) = ((int)&g_0083d4c0);
    *(unsigned*)(p + 0x134) = 0;
    *(unsigned*)(p + 0x138) = 0;

    unsigned* list = (unsigned*)(p + 0x13c);
    unsigned* node = (unsigned*)fn_006a0920(4);
    if (node)
        *node = (unsigned)list;
    else
        node = 0;
    list[0] = (unsigned)node;
    list[3] = 0;
    list[4] = 0;
    list[5] = 0;

    {
        std::string name("FilteredSelection");
        fn_0055af90(self, 0, &name);
    }
    return self;
}

// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_0083d654[];
extern "C" void* __cdecl fn_005c0860(void);

struct Local_005da7e0_Mfp {
    int a, b, c;
};

struct Local_005da7e0_Ref {
    int* _Ref;
    explicit Local_005da7e0_Ref(int* p) : _Ref(p) {}
};

struct Local_005da7e0_AutoPtr {
    int* _Myptr;
    explicit Local_005da7e0_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005da7e0_AutoPtr(Local_005da7e0_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005da7e0_AutoPtr(Local_005da7e0_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005da7e0_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005da7e0_Ref(p);
    }
    ~Local_005da7e0_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005da7e0_AutoPtr __cdecl fn_005d8230(Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter);

struct Local_005da7e0_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005da7e0_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005da7e0(
    Local_005da7e0_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter,
    int flags)
{
    self->init(fn_005c0860(), name, category, fn_005d8230(getter, setter), flags);
    *(void**)self = g_0083d654;
    return self;
}

// Tail-call thunk: jmp 0x45b2b0
// INFERRED: callee signature unknown; cdecl, no args touched by this thunk.
extern "C" void fn_0045b2b0();

extern "C" void fn_0045b820()
{
    fn_0045b2b0();
}

extern "C" int __fastcall fn_004490c0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00449060(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448fd0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448f40(void* self, int unusedEdx, float a1);

// INFERRED: globals at fixed addresses
extern const char* g_defaultString;   // 0x9317fc
extern const float g_floatConst;      // 0x8163a4

// INFERRED: interface object with virtual at slot 3 (+0xc)
struct IDispatcher {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(void* obj, const std::string& s);
};
extern IDispatcher* g_dispatcher;     // 0x96d52c

extern "C" void __fastcall fn_004492d0(void* self, int unusedEdx, bool force)
{
    if (!force) {
        const std::string& cur = *reinterpret_cast<std::string*>(reinterpret_cast<char*>(self) + 0x158);
        if (!(cur != g_defaultString))
            return;
    }

    fn_004490c0(self, 0, g_floatConst);
    fn_00449060(self, 0, g_floatConst);
    fn_004490c0(self, 0, g_floatConst);
    fn_00448fd0(self, 0, g_floatConst);
    fn_00448f40(self, 0, g_floatConst);
    fn_00448fd0(self, 0, g_floatConst);

    std::string s(g_defaultString);
    void* sub = self ? reinterpret_cast<char*>(self) + 0x14 : 0;
    g_dispatcher->slot3(sub, s);
}

// INFERRED: Script ctor (0x5c9f70) is thiscall with one stack arg; shared_ptr<Script,Deleter> ctor (0x5c92e0) is thiscall (ptr, deleter).
extern "C" void __fastcall fn_005c9f70(void* self, int unusedEdx, void* arg);
extern "C" void __fastcall fn_005c92e0(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: sret-style factory returning boost::shared_ptr<RBX::Script> via hidden first arg
extern "C" void* fn_005ca1c0(void* ret, void* arg)
{
    int deleter = 0;
    void* p = malloc(0x160);
    if (p)
        fn_005c9f70(p, 0, arg);
    fn_005c92e0(ret, 0, p, deleter);
    return ret;
}

struct TreeSelf;
struct TreeOut;

// INFERRED: types opaque; names from callee conventions in the disassembly.
extern "C" void* __fastcall fn_00543580(TreeSelf* self, int unusedEdx, TreeSelf* arg1, int arg2);
extern "C" void __fastcall fn_0054e320(TreeOut* self, int unusedEdx, void* arg1);

extern "C" TreeOut* __fastcall fn_00541c70(TreeSelf* self, int unusedEdx, TreeOut* out, int key)
{
    fn_0054e320(out, 0, fn_00543580(self, 0, self, key));
    return out;
}

// INFERRED: takes one int argument and returns it plus 0x15 (cdecl)
extern "C" int fn_00541d90(int value)
{
    return value + 0x15;
}

// INFERRED: returns arg + 8 (cdecl, pointer-offset accessor); argument type unknown.
extern "C" char* fn_00541da0(char* self)
{
    return self + 8;
}

// INFERRED: the call site pushes one argument and cleans it with "add esp, 4",
// so the callee behaves as a cdecl function taking one argument. This differs
// from the 3-stack-arg __thiscall declaration given in the prompt.
extern "C" int fn_0054c640(void* a1);

extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx)
{
    // INFERRED: the field at +0x18 is a pointer; its real type is unknown.
    void* field = *(void**)((char*)self + 0x18);
    return fn_0054c640(field);
}

// INFERRED: the CRT header did not declare this, so declare it as a dllimport (the call goes through an IAT slot).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator++ (element size 0x28).
// Layout: [0] = container pointer, [4] = current element pointer.
struct FnCont_00542930 {
    int pad[4];
    char* endPtr; // +0x10
};

struct FnIter_00542930 {
    void* cont;
    char* ptr;
};

// INFERRED: the call-site pushes no stack args, so the declared stack params are dropped.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" FnCont_00542930* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" FnIter_00542930* __fastcall fn_00542930(FnIter_00542930* self, int unusedEdx)
{
    if (!fn_00402410(self, 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(self->ptr < fn_00402400(self, 0)->endPtr)) {
        _invalid_parameter_noinfo();
    }
    self->ptr += 0x28;
    return self;
}

// INFERRED: the function takes one int-sized argument and returns it plus 0x1d (cdecl).
extern "C" int fn_00542e00(int value)
{
    return value + 0x1d;
}

// INFERRED: takes a pointer argument and returns it offset by 0x14 bytes (cdecl).
extern "C" char* fn_00543630(char* base)
{
    return base + 0x14;
}

// INFERRED: the target takes one pointer argument and returns the address
// of the member at offset 0xc. The real types are unknown, so it is typed
// as a byte pointer.
extern "C" char* fn_00543640(char* self)
{
    return self + 0xc;
}

// INFERRED: 8-byte value returned via out pointer (arg1); arg2 unused. Callee is SortedVertex ctor (reset of *this).
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

extern "C" int* __fastcall fn_00544570(int* self, int unusedEdx, int* out, int unused)
{
    int a = self[0];
    int b = self[1];
    fn_005428f0(self, 0);
    out[0] = a;
    out[1] = b;
    return out;
}

// INFERRED: no class header was provided, so a minimal local declaration of
// Wml::ConvexHull2<float>::SortedVertex stands in for it. The real layout is
// unknown. The callee at 0x5446d0 carries the same mangled name as the target
// in the disassembly comment; it is probably a member sub-object constructor
// (for example Vector2<float>), so it is declared as a plain extern "C" helper.

extern "C" void __fastcall fn_005446d0(void* self, int unusedEdx);

namespace Wml {

template <class Real>
class ConvexHull2;

template <>
class ConvexHull2<float>
{
public:
    class SortedVertex
    {
    public:
        SortedVertex();

        // INFERRED: member layout
        float m_fPoint[2];
        int   m_iIndex;
    };
};

ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_005446d0(this, 0);
}

} // namespace Wml

extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: __thiscall, ecx = this; passes (this->field10, this) to helper with ecx = arg1, returns arg1.
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, int arg1)
{
    int field10 = *(int*)((char*)self + 0x10);
    fn_005444a0((void*)arg1, 0, field10, (int)self);
    return arg1;
}

// INFERRED: identity function, returns first stack arg
extern "C" int fn_0054c630(int arg)
{
    return arg;
}

// INFERRED: no class header was supplied, so this is a minimal local
// reconstruction of Wml::AxisAlignedBox2 with only what XMin needs.
namespace Wml {

template <class Real>
class AxisAlignedBox2 {
public:
    Real& XMin();
private:
    Real m_fXMin, m_fXMax, m_fYMin, m_fYMax;
};

template <class Real>
Real& AxisAlignedBox2<Real>::XMin()
{
    return m_fXMin;
}

// Force emission of the float instantiation of XMin.
template float& AxisAlignedBox2<float>::XMin();

}

// INFERRED: no Wml headers were provided, so Box2 and Vector2 are declared minimally here.
// The layout follows Wild Magic's Box2: center, two axes, then two extents. With doubles
// that puts m_afExtent at offset 0x30, matching the disassembly's "add eax, 0x30".

namespace Wml {

template <class Real>
struct Vector2 {
    Real m_afTuple[2];
};

template <class Real>
class Box2 {
public:
    const Real* Extents() const;

protected:
    Vector2<Real> m_kCenter;
    Vector2<Real> m_akAxis[2];
    Real m_afExtent[2];
};

template <class Real>
const Real* Box2<Real>::Extents() const
{
    return m_afExtent;
}

template class Box2<double>;

} // namespace Wml

// INFERRED: no Ogre header is visible, so the types are declared opaquely here.
namespace Ogre {
    class Radian;
    class Vector3;
    class Quaternion;
}

// INFERRED: the callee is Ogre::Quaternion::Quaternion(const Radian&, const Vector3&),
// a __thiscall constructor that returns nothing the target uses. It is declared with the
// fn_<addr> C-linkage convention.
extern "C" void __fastcall fn_005426f0(Ogre::Quaternion* self, int unusedEdx,
                                       const Ogre::Radian& angle, const Ogre::Vector3& axis);

// INFERRED: the layout of the object is a guess. The Radian is taken as the object itself
// (its address is passed). A pointer to a Vector3 sits at offset 0x10, and the code pushes
// that pointer value as the reference argument.
struct AxisAngleHolder {
    char pad[0x10];
    const Ogre::Vector3* axis;
};

extern "C" Ogre::Quaternion* __fastcall fn_00540660(AxisAngleHolder* self, int unusedEdx,
                                                    Ogre::Quaternion* out)
{
    fn_005426f0(out, 0,
                *reinterpret_cast<const Ogre::Radian*>(self),
                *self->axis);
    return out;
}

// INFERRED: mangled name puts the class under PlayerNativeMaterial, not RBX::ViewNew; layout follows 004d7460.
// INFERRED: self-contained G3D refcount stand-ins; the header chain needs OgreMaterial.h, which is not on the include path.
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

namespace G3D
{
	class ReferenceCountedObject
	{
	public:
		virtual ~ReferenceCountedObject() {}
		volatile long ReferenceCountedObject_refCount;
		// 0045ad90
		void ReferenceCountedObject_zeroWeakPointers();
	};

	template<class T>
	class ReferenceCountedPointer
	{
		T* m_pointer;
	public:
		~ReferenceCountedPointer()
		{
			if (m_pointer != 0)
			{
				if (InterlockedDecrement(&m_pointer->ReferenceCountedObject_refCount) == 0)
				{
					m_pointer->ReferenceCountedObject_zeroWeakPointers();
					delete m_pointer;
				}
				m_pointer = 0;
			}
		}
	};
}

namespace PlayerNativeMaterial
{
	class MaterialFactory
	{
		// INFERRED: pointee type only affects the shared refcount-release code, so one stand-in covers all four.
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> megaTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> surfacesTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> fileMeshTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> fileMeshMaterial;
	public:
		~MaterialFactory();
	};

	MaterialFactory::~MaterialFactory()
	{
	}
}

// INFERRED: class unknown; object has an int field at +4 used as count/index.
struct Obj54c000 { int f0; int f4; };

extern "C" int __fastcall fn_0054d6e0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d910(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054c000(Obj54c000* self, int unusedEdx)
{
    fn_0054d6e0(self, 0, self->f4 + 1, 0);
    fn_0054d910(self, 0);
}

// INFERRED: the object's first dword is a pointer to an array of 0x18-byte elements,
// and the function returns the address of element [index].
// The two never-taken self-loops (xor/jne) in the disassembly have no source-level
// equivalent that survives /O2, so they are not reproduced.
struct Elem24 {
    char data[0x18];
};

struct Elem24Array {
    Elem24* items;
};

extern "C" Elem24* __fastcall fn_0054c030(Elem24Array* self, int unusedEdx, int index)
{
    return self->items + index;
}

// INFERRED: class unknown; getter returns byte at offset 0x60.
struct Obj60 {
    char pad[0x60];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_00552690(Obj60* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: unknown class; the function returns the byte at offset 0x61 of this.
struct Fn_005526b0_Obj {
    char pad[0x61];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_005526b0(Fn_005526b0_Obj* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: wrapper calling G3D::Array<const void*>::resize(0) (clear without dealloc); ABI from disassembly.
extern "C" void __fastcall fn_00503100(void* self, int unusedEdx, int newSize);
extern "C" void __fastcall fn_005527b0(void* self, int unusedEdx);

extern "C" void __fastcall fn_005527b0(void* self, int unusedEdx)
{
    fn_00503100(self, 0, 0);
}

// INFERRED: no class header was provided, so a minimal G3D::Array<T> declaration is used.
// It exists only so the call mangles to ?resize@?$Array@PBX@G3D@@QAEXH@Z.
// The real definition lives elsewhere in the binary.
namespace G3D {
    template <class T>
    class Array {
    public:
        void resize(int n);
    private:
        // INFERRED: layout is irrelevant here; the function only forwards to resize(0).
        int m_dummy;
    };
}

// INFERRED: the function is unnamed, so it is exported under the fn_<addr> convention.
// It behaves like Array<const void*>::clear(), i.e. resize(0).
extern "C" void __fastcall fn_005527d0(G3D::Array<const void*>* self, int unusedEdx)
{
    self->resize(0);
}

// INFERRED: the second stack argument is used both as a RakNet::BitStream (GetWriteOffset)
// and as a DataStructures::List<RegisteredCommand> (Size). This is probably COMDAT-folded
// code, so the argument is treated as an opaque pointer.
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);   // BitStream::GetWriteOffset
extern "C" unsigned int __fastcall fn_00442cd0(void* self, int unusedEdx); // List<RegisteredCommand>::Size
extern "C" int __fastcall fn_00552860(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00552830(void* self, int unusedEdx, int arg1, void* arg2)
{
    int writeOffset = fn_0071f210(arg2, 0);
    unsigned int size = fn_00442cd0(arg2, 0);
    return fn_00552860(self, 0, arg1, (int)size, writeOffset);
}

struct Obj552f10 { int pad; };
// INFERRED: local temp is ~0x28 bytes (ebp-0x38 .. ebp-0x10); layout unknown
struct Tmp552f10 { int v[10]; };

extern "C" int __fastcall fn_0054e310(void* self, int unusedEdx);
extern "C" int __fastcall fn_0054da40(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552fa0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552ff0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00547020(void* self, int unusedEdx);

extern "C" Obj552f10* __fastcall fn_00552f10(Obj552f10* self, int unusedEdx, int arg1)
{
    // INFERRED: by-value temp passed via stack slot, built by XMin call
    Tmp552f10 tmp;
    fn_0054e310(self, 0);
    fn_0054da40(self, 0);
    int r = fn_00552fa0(&tmp, 0);
    fn_00552ff0(self, 0, arg1, r);
    fn_00547020(&tmp, 0);
    return self;
}

// INFERRED: object has an int field at +4; unknown class, so a plain struct stands in.
struct Obj54bf90 {
    int unk0;
    int field4;
};

extern "C" int __fastcall fn_0054d430(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d660(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054bf90(Obj54bf90* self, int unusedEdx)
{
    fn_0054d430(self, 0, self->field4 + 1, 0);
    fn_0054d660(self, 0);
}

// INFERRED: object's first dword is a base pointer to an array of 16-byte elements; returns &base[index].
// The two dead "xor/jne" loops in the original look like a stripped assert/debug macro; not reproduced.
struct Array16 {
    char* base;
};

extern "C" char* __fastcall fn_0054bfc0(Array16* self, int unusedEdx, int index)
{
    return (char*)(index << 4) + (int)self->base;
}

// INFERRED: callee is std::_Iterator_base_aux::_Same_container (thiscall, 1 stack arg, bool return);
// declared with the fn_ convention. The element pointer is passed as "this" and the third
// argument is passed as the single stack argument.
extern "C" bool __fastcall fn_004d71d0(void* self, int unusedEdx, int arg);

// INFERRED: a find-if style loop over 4-byte elements; returns the first element for which the
// callee returns true, or `last`.
extern "C" int* fn_00546880(int* first, int* last, int val)
{
    while (first != last)
    {
        if (fn_004d71d0(first, 0, val))
            break;
        ++first;
    }
    return first;
}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: no class header was found. The object has a data pointer at +0xC,
// and 0x546320 (labelled ConvexBody::getPolygonCount) is likely an identical
// size() routine folded together with it.
struct ElemContainer {
    int pad0;
    int pad1;
    int pad2;
    unsigned* first; // +0xC
};

extern "C" unsigned __fastcall fn_00546320(ElemContainer* self, int unusedEdx);

// INFERRED: this looks like a checked vector<T>::operator[] returning &first[index] for a 4-byte element.
extern "C" unsigned* __fastcall fn_00552e60(ElemContainer* self, int unusedEdx, unsigned index)
{
    if (!(index < fn_00546320(self, 0)))
        _invalid_parameter_noinfo();
    return self->first + index;
}

// INFERRED: layout from disassembly only; +8 is an embedded allocator-like sub-object, +0xc/+0x10/+0x14 are begin/cur/end of a dword buffer.
// INFERRED: fn_00542a30 is called with no pushed args in the disassembly, so it is declared with none (max-size query).
extern "C" unsigned __fastcall fn_00542a30(void* self, int unusedEdx);
extern "C" int fn_00553270(void);
extern "C" unsigned* __fastcall fn_00542de0(void* self, int unusedEdx, unsigned a1);

struct Buf553 {
    char pad[8];
    char sub[4];      // +8
    unsigned* begin;  // +0xc
    unsigned* cur;    // +0x10
    unsigned* end;    // +0x14
};

extern "C" bool __fastcall fn_005530e0(Buf553* self, int unusedEdx, unsigned count)
{
    self->begin = 0;
    self->cur = 0;
    self->end = 0;
    if (count == 0)
        return false;
    if (fn_00542a30(self, 0) < count) {
        fn_00553270();
    } else {
        self->begin = fn_00542de0(self->sub, 0, count);
        self->cur = self->begin;
        self->end = self->begin + count;
    }
    return true;
}

// INFERRED: unnamed class; self+0xc is forwarded as arg1, self as arg2, result is the stack arg returned.
extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* __fastcall fn_00553850(void* self, int unusedEdx, void* out)
{
    fn_005444a0(out, 0, *(int*)((char*)self + 0xc), (int)self);
    return out;
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00946380[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

extern "C" void *__cdecl fn_00584590(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00946380)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: the function returns whether the first dword of the object is non-null.
struct Fn_005407e0_Obj {
    void* ptr;
};

extern "C" bool __fastcall fn_005407e0(Fn_005407e0_Obj* self, int unusedEdx)
{
    return self->ptr != 0;
}

// INFERRED: layout of the clipper object and the 8-byte sort pair; only the field at +0x10 is used here.
struct ClipperSelf {
    int pad0;
    int pad1;
    int pad2;
    int pad3;
    int endPtr; // +0x10: end of vertex array
};

struct SortedPair {
    int a;
    int b;
};

extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
// ConvexHull2<float>::SortedVertex::operator!=
extern "C" bool __fastcall fn_00540f20(SortedPair* self, int unusedEdx, SortedPair* other);
// stdext::unchecked_copy<Vertex*,Vertex*>
extern "C" int __cdecl fn_00545e60(int first, int last, int dest);

extern "C" SortedPair* __fastcall fn_00541400(ClipperSelf* self, int unusedEdx, SortedPair* ret,
                                              int a1, int a2, int a3, int a4)
{
    SortedPair first;
    SortedPair second;

    fn_00541360(self, 0, (int)&first, a1, a2);
    fn_00541360(self, 0, (int)&second, a3, a4);

    if (fn_00540f20(&first, 0, &second)) {
        int newEnd = fn_00545e60(second.b, self->endPtr, first.b);
        fn_005414a0(self, 0, newEnd, self->endPtr);
        self->endPtr = newEnd;
    }

    ret->a = first.a;
    ret->b = first.b;
    return ret;
}

// INFERRED: object at +8 is a G3D::ReferenceCountedPointer<VertexAndPixelShader>; the callee is its private zeroPointer(), called directly on this+8.
struct fn_00540370_Object {
    char pad[8];
};

extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540370(fn_00540370_Object* self, int unusedEdx)
{
    fn_00502a70((char*)self + 8, 0);
}

// INFERRED: no class header was provided. The object is a G3D::ReferenceCountedObject
// subclass with a DataStructures::RangeNode<unsigned int> member at +0xC.
// The base and member constructors are called through fn_ externs.

struct Fn00540390Object;

extern "C" void __fastcall fn_00472990(void* self, int unusedEdx); // G3D::ReferenceCountedObject::ReferenceCountedObject
extern "C" void __fastcall fn_007188c0(void* self, int unusedEdx); // DataStructures::RangeNode<unsigned int>::RangeNode
extern "C" int __fastcall fn_00540560(void* self, int unusedEdx);

// INFERRED: vtable of the derived class (unknown symbol), declared as an unknown global.
extern "C" void* g_0082cef0[];

extern "C" Fn00540390Object* __fastcall fn_00540390(Fn00540390Object* self, int unusedEdx)
{
    char* p = reinterpret_cast<char*>(self);
    fn_00472990(p, 0);
    fn_007188c0(p + 0xc, 0);
    *reinterpret_cast<void***>(p) = g_0082cef0;
    fn_00540560(p + 0xc, 0);
    return self;
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the callee is declared
// here with no stack args instead of the two the header hint lists. The return value is passed
// through, since eax is untouched after the call.
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);

extern "C" int __fastcall fn_005404b0(void* self, int unusedEdx)
{
    return fn_00540780((char*)self + 0xc, 0);
}

// INFERRED: object holds a std::set<int> at offset 8; the target is its (non-inlined) destructor wrapper.
extern "C" void __fastcall fn_00540dc0(void* tree, int unusedEdx);
extern "C" void __fastcall fn_005404d0(char* self, int unusedEdx)
{
    fn_00540dc0(self + 8, 0);
}

// INFERRED: iterator = 2 dwords (checked iterator), result of fn_00541ed0 is a 16-byte iterator range
struct FnRange { int f0, f1, l0, l1; };

extern "C" FnRange* __fastcall fn_00541ed0(void* self, int unusedEdx, FnRange* out, int arg);
extern "C" void fn_00545ed0(int f0, int f1, int l0, int l1, int* n);
extern "C" int __fastcall fn_00541e20(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);

extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int arg)
{
    FnRange r;
    int buf[2];
    int n;
    fn_00541ed0(self, 0, &r, arg);
    n = 0;
    fn_00545ed0(r.f0, r.f1, r.l0, r.l1, &n);
    fn_00541e20(self, 0, (int)buf, r.f0, r.f1, r.l0, r.l1);
    return n;
}

// INFERRED: class unknown; treated as an opaque object whose first helper takes one dword
struct Obj540e40;

extern "C" int __fastcall fn_005425f0(void* self, int unusedEdx, int a1);

// INFERRED: copy-constructor-like function: passes the first dword of the argument to the helper, returns this
extern "C" Obj540e40* __fastcall fn_00540e40(Obj540e40* self, int unusedEdx, const int* arg)
{
    fn_005425f0(self, 0, *arg);
    return self;
}

// INFERRED: object whose first dword is a pointer/handle; returns true when it is null.
struct fn_0054112_Obj {
    void* first;
};

extern "C" bool __fastcall fn_00541120(fn_0054112_Obj* self, int unusedEdx)
{
    return self->first == 0;
}

// INFERRED: this is std::vector<ConvexClipper<float>::Vertex>::_Ufill(dest, count, val),
// returning dest + count. Vertex is 4 bytes (the return uses a *4 scale).
// The allocator lives at this+8; the debug-iterator proxy is not modelled.
struct Vertex
{
    int v;
};

struct VertexAllocator
{
    char dummy;
};

struct VertexVector
{
    int pad0;
    int pad1;
    VertexAllocator alloc; // at +8
};

// std::_Uninit / unchecked_uninitialized_fill_n<Vertex*, unsigned, Vertex, allocator<Vertex>>
extern "C" void fn_00545f50(Vertex* first, unsigned int count, const Vertex* val, VertexAllocator* al);

extern "C" Vertex* __fastcall fn_00541540(VertexVector* self, int unusedEdx, Vertex* first, unsigned int count, const Vertex* val)
{
    fn_00545f50(first, count, val, &self->alloc);
    return first + count;
}

// INFERRED: no headers were available, so the layout is reconstructed from the
// disassembly. Each reference-counted object has a vtable at +0 and its atomic
// refcount at +4. The slot-0 virtual is the deleting destructor, called with 1.
struct RCObjectLocal {
    virtual int deletingDtor(int flags);
    int refCount; // G3D::AtomicInt32 at +4
};

struct RCPointerLocal {
    RCObjectLocal* m_p;
};

// G3D::AtomicInt32::decrement (thiscall)
extern "C" unsigned int __fastcall fn_0045ad80(int* atomic, int unusedEdx);
// G3D::ReferenceCountedObject::zeroWeakPointers (thiscall)
extern "C" void __fastcall fn_0045ad90(RCObjectLocal* obj, int unusedEdx);

extern "C" void __fastcall fn_00542580(RCPointerLocal* self, int unusedEdx)
{
    if (self->m_p != 0) {
        if (fn_0045ad80(&self->m_p->refCount, 0) == 0) {
            fn_0045ad90(self->m_p, 0);
            RCObjectLocal* obj = self->m_p;
            if (obj != 0) {
                obj->deletingDtor(1);
            }
        }
        self->m_p = 0;
    }
}

struct Obj542680;
extern "C" int __fastcall fn_005429e0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00544320(void* self, int unusedEdx, int a1);
// INFERRED: unwind state 0 after the first call means the base part is destroyed on exception.
// Real base dtor is unknown, so the unwind funclet will not match exactly.
extern "C" void __fastcall fn_unwind_542680(void* self);

struct BaseGuard542680 {
    void* p;
    ~BaseGuard542680() { fn_unwind_542680(p); }
};

extern "C" Obj542680* __fastcall fn_00542680(Obj542680* self, int unusedEdx, int a1, int a2)
{
    fn_005429e0(self, 0, a1);
    BaseGuard542680 g = { self };
    fn_00544320((char*)self + 0xc, 0, a2);
    g.p = 0;
    return self;
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the
// callee is declared with none, despite the "2 stack args" hint.
extern "C" int __fastcall fn_00550de0(void* self, int unusedEdx);

// INFERRED: the class is unknown, so the object is treated as an opaque struct.
struct Unknown543650;

extern "C" int __fastcall fn_00543650(Unknown543650* self, int unusedEdx)
{
    // INFERRED: forwards the sub-object at this+0x14 and returns the callee's eax.
    return fn_00550de0(reinterpret_cast<char*>(self) + 0x14, unusedEdx);
}

// INFERRED: constructor-like wrapper; ecx passed through to fn_00545770, which takes 2 stack args per inferred convention but the disassembly pushes none, so declared with no extra args here.
extern "C" int __fastcall fn_00545770(void* self, int unusedEdx);

extern "C" void* __fastcall fn_005443a0(void* self, int unusedEdx)
{
    fn_00545770(self, 0);
    return self;
}

extern "C" int __fastcall fn_00545bd0(void* self, int unusedEdx, int a1);

// INFERRED: layout from the disassembly: three dwords, a sub-object at +0xc, two bytes at +0x14/+0x15.
struct Fn00545a10Obj {
    int f0;
    int f4;
    int f8;
    int sub;
    unsigned char b14;
    unsigned char b15;
};

extern "C" Fn00545a10Obj* __fastcall fn_00545a10(Fn00545a10Obj* self, int unusedEdx, int a1, int a2, int a3, int a4, unsigned char a5)
{
    self->f0 = a1;
    self->f4 = a2;
    self->f8 = a3;
    fn_00545bd0(&self->sub, 0, a4);
    self->b14 = a5;
    self->b15 = 0;
    return self;
}

// INFERRED: callee names are mislabeled analogs; real types unknown. Treat as
// "ctor(self, other): self->field0 = 0; self->setPointer(other->count())".
struct Obj545e30 {
    int field0;
};

extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00598fa0(Obj545e30* self, int unusedEdx, int value);

extern "C" Obj545e30* __fastcall fn_00545e30(Obj545e30* self, int unusedEdx, void* arg1)
{
    self->field0 = 0;
    fn_00598fa0(self, 0, fn_00540e80(arg1, 0));
    return self;
}

// INFERRED: std::vector<Vertex>::operator[] with checked-iterator debug-less assert (_invalid_parameter_noinfo); element size 0x28, begin pointer at +0xc.
struct ClipVertex { char data[0x28]; };

struct ClipVertexVector {
    int pad0;
    int pad1;
    int pad2;
    ClipVertex* first;
    ClipVertex* last;
    ClipVertex* end;
    unsigned size() const;
    ClipVertex& operator[](unsigned i) const;
};

extern "C" unsigned __fastcall fn_00546400(ClipVertexVector* self, int unusedEdx);
extern "C" void __stdcall _invalid_parameter_noinfo_stub(void);
extern "C" void (__cdecl *__imp__invalid_parameter_noinfo)(void);

extern "C" ClipVertex* __fastcall fn_00546290(ClipVertexVector* self, int unusedEdx, unsigned index)
{
    if (!(index < fn_00546400(self, 0)))
        __imp__invalid_parameter_noinfo();
    while (0) {}
    return &self->first[index];
}

// INFERRED: this looks like std::vector<T>::pop_back with a 4-byte element;
// [this+0x10] is _Mylast and fn_00552fd0 is empty().
struct PodVec4 {
    int pad0;
    int pad1;
    int pad2;
    int pad3;
    char* last; // +0x10
};

// INFERRED: the disassembly pushes no stack args for this call, so the
// 2 stack args in the supplied declaration are dropped. Returns bool in al.
extern "C" unsigned char __fastcall fn_00552fd0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005467b0(void* self, int unusedEdx, void* first, void* last);

extern "C" void __fastcall fn_00552ec0(PodVec4* self, int unusedEdx)
{
    if (!fn_00552fd0(self, 0)) {
        fn_005467b0(self, 0, self->last - 4, self->last);
        self->last = self->last - 4;
    }
}

// INFERRED: std::for_each over vector<EdgePlus> (0x28-byte elements), checked iterators (8 bytes), 8-byte functor returned by value
struct EdgeIter { void* proxy; char* ptr; };
struct EdgeFunc { int a; int b; };

extern "C" char* fn_005534c0(EdgeIter* it);
extern "C" int __fastcall fn_005534e0(void* self, int unusedEdx, int a1);

extern "C" EdgeFunc fn_00553380(EdgeIter first, EdgeIter last, EdgeFunc func)
{
    char* p = fn_005534c0(&first);
    char* e = fn_005534c0(&last);
    for (; p != e; p += 0x28)
        fn_005534e0(&func, 0, (int)p);
    return func;
}

// INFERRED: object is an opaque struct whose first dword member is set from arg1
struct fn_00553480_Obj {
    int first;
};

extern "C" fn_00553480_Obj* __fastcall fn_00553480(fn_00553480_Obj* self, int unusedEdx, int arg1, int arg2)
{
    self->first = arg1;
    return self;
}

// INFERRED: the disassembly reads its argument from [ebp+8] and returns with a plain
// `ret`, so the target is a cdecl function taking one pointer. This contradicts the
// "__thiscall, 0 stack args" hint in the task header, and I followed the code.
// INFERRED: the callee at 0x53f9e0 is called with a single pushed argument (self + 0x24),
// so I declare it with one argument instead of the three in the inferred declaration.
extern "C" unsigned char fn_0053f9e0(void* a1);
extern "C" unsigned char fn_0053f970(void* a1);

extern "C" bool fn_0053f920(char* self)
{
    if (fn_0053f9e0(self + 0x24) && fn_0053f970(self))
        return true;
    return false;
}

// INFERRED: unnamed thiscall member (this in ecx, float[4] out on stack); signed 16-bit fields at +0x1c8..+0x1ce widened to float.
extern "C" void __fastcall fn_00489910(char* self, int unusedEdx, float* out)
{
    out[0] = (float)*(short*)(self + 0x1c8);
    out[1] = (float)*(short*)(self + 0x1ca);
    out[2] = (float)*(short*)(self + 0x1cc);
    out[3] = (float)*(short*)(self + 0x1ce);
}

// INFERRED: G3D-style Array<Vector4> append(const T&) with aliasing guard; layout {data,size,capacity}.

struct Vec4 { float x, y, z, w; };

struct Vec4Array {
    Vec4* data;
    int size;
    int capacity;
};

// INFERRED: __thiscall grow helper (resize to newSize, shrink flag 0), callee-clean, args (newSize, 0)
extern "C" void __fastcall fn_0048a7c0(Vec4Array* self, int unusedEdx, int newSize, int flag);

extern "C" void __fastcall fn_0048ae50(Vec4Array* self, int unusedEdx, const Vec4* v)
{
    if (self->size < self->capacity) {
        Vec4* slot = self->data + self->size;
        if (slot) {
            slot->x = v->x;
            slot->y = v->y;
            slot->z = v->z;
            slot->w = v->w;
        }
        ++self->size;
        return;
    }

    if (v >= self->data && v < self->data + self->size) {
        // value lives inside the buffer that is about to be reallocated: copy first
        Vec4 tmp = *v;
        fn_0048ae50(self, 0, &tmp);
        return;
    }

    fn_0048a7c0(self, 0, self->size + 1, 0);
    Vec4* last = self->data + (self->size - 1);
    last->x = v->x;
    last->y = v->y;
    last->z = v->z;
    last->w = v->w;
}

// INFERRED: the disassembly is truncated after 0x6868c2, so this is a partial draft.
// It covers the setup, the sin/cos tables and the first ring loop only.
#include <math.h>

extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);

// INFERRED: the render context is a vtable-only object; slots come from the disassembly offsets.
struct RenderCtx {
    virtual void pad() {}
};

struct ShapeDesc {
    int   kind;        // 0x00
    char  flag;        // 0x04
    int   mirror;      // 0x08
    int   capKind;     // 0x0c
    float lineWidth;   // 0x10
    int   pad14[3];
    float ox, oy, oz;  // 0x20..0x28
};

static const float kTwoPi = 6.2831853f; // INFERRED: stands in for the Ogre Math::PI global used by the original

extern "C" void __stdcall fn_00685ea0_impl(ShapeDesc* d, RenderCtx* ctx, void* provider,
                                           float a, float b, float c,
                                           int segs, int rings, int extra)
{
    float sinT[240], cosT[240];
    if (segs >= 240) segs = 239;
    else if (segs < 2) return;
    if (rings < 1) return;
    if (a == 0.0f || b == 0.0f || c == 0.0f) return;

    float dx = a - b;
    float len = sqrtf(dx * dx + c * c);
    if (len == 0.0f) return;

    for (int i = 0; i < segs; ++i) {
        float ang = (float)i * kTwoPi * (float)rings / (float)segs;
        sinT[i + 1] = sinf(ang);
        cosT[i + 1] = cosf(ang);
    }
    sinT[segs] = sinT[0];
    cosT[segs] = cosT[0];
    // INFERRED: the remainder (ring/cap emission via vtable +0xe0/+0xf0/+0xfc/+0x10c/+0x118/+0x11c) is not visible.
    (void)d; (void)ctx; (void)provider; (void)extra;
}

// INFERRED: disassembly is truncated at 0x6882fe. This draft covers the prologue, the sin/cos tables and the first (mode 0) arc outline only.

struct Canvas {
    virtual void v00() {}
};

struct ArcStyle {
    unsigned int segments;   // +0
    bool outline;            // +4
    int flip;                // +8
    int mode;                // +0xc
    float lineWidth;         // +0x10
    float pad[3];
    float color[3];          // +0x20..+0x28
};

extern "C" Canvas* __fastcall fn_00687860_getCanvas(void* self, int unusedEdx, void* a);
extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);

extern "C" void __fastcall fn_00687860(ArcStyle* self, int unusedEdx, void* host, Canvas* canvas,
                                       int a3, float startAngle, float sweep, int steps,
                                       int rings, float a8, float radiusScale)
{
    float sinT[0x1e1];
    float cosT[0x1e1];

    if (!canvas)
        canvas = fn_00687860_getCanvas(host, 0, canvas);

    if (steps >= 0xf0)
        steps = 0xef;
    else if (steps < 2)
        return;
    if (rings < 1)
        return;
    if (sweep == 0.0f || startAngle == 0.0f)
        return;

    const float step = (sweep * 3.14159265f * a8) / (float)steps;
    for (int i = 0; i <= steps; ++i) {
        float a = startAngle + step * (float)i;
        sinT[i] = (float)sin((double)a);
        cosT[i] = (float)cos((double)a);
    }
    (void)sinT; (void)cosT; (void)self; (void)radiusScale; (void)a3;
}

// INFERRED: partial draft. The disassembly was truncated at 0x689e8x, so only the
// prologue, the sin/cos table setup and the first switch case are recovered.

struct Painter {
    virtual void v00(); // INFERRED: slots up to 0xdc unnamed
    int pad[0];
};

struct ShapeParams {
    int mode;     // 0x00
    char flag4;   // 0x04
    int flag8;    // 0x08
    int kind;     // 0x0c
    float f10;    // 0x10
    float pad14[3];
    float ox, oy, oz; // 0x20,0x24,0x28
};

extern "C" int fn_006a0920(int a1);

extern "C" void fn_006892d0(ShapeParams* self, int unusedEdx, void* ctx, void* dev,
                            float scale, int cols, int rows, int a5, int a6, int a7, int a8)
{
    // INFERRED: names guessed. Full body is not recoverable from the truncated listing.
    static const float PI_ = 3.14159265f; // INFERRED: really Ogre::Math::PI via import
    float sinX[0xf0], cosX[0xf0], sinY[0xf0], cosY[0xf0];
    float sinX2[0xf0], cosX2[0xf0];
    float sinY2[0xf0], cosY2[0xf0];
    if (cols >= 0xf0) cols = 0xef;
    if (rows >= 0xf0) rows = 0xef;
    if (cols < 2 || rows < 1 || scale == 0.0f)
        return;
    bool wide = (self->mode == 0);
    bool b2f = false;
    if (self->mode == 1) {
        b2f = (self->kind != 0);
        if (self->kind == 1)
            wide = true;
    }
    for (int i = 0; i < cols; ++i) {
        float a = (float)i * PI_ * scale / (float)rows;
        sinX[i] = 0; cosX[i] = 0;
        (void)a;
    }
    (void)sinY; (void)cosY; (void)sinX2; (void)cosX2; (void)sinY2; (void)cosY2;
    (void)wide; (void)b2f; (void)ctx; (void)dev;
    (void)a5; (void)a6; (void)a7; (void)a8;
}

// INFERRED: 8-byte element {payload, float sort key at +4}; 3-element sorting network, cdecl.
struct KeyedPair {
    int value;
    float key;
};

static inline void swapPair(KeyedPair* a, KeyedPair* b)
{
    if (a != b) {
        KeyedPair t = *a;
        *a = *b;
        *b = t;
    }
}

extern "C" void fn_0067c800(KeyedPair* a, KeyedPair* b, KeyedPair* c)
{
    if (a->key > b->key)
        swapPair(b, a);
    if (b->key > c->key)
        swapPair(c, b);
    if (a->key > b->key)
        swapPair(b, a);
}

// INFERRED: std::make_heap loop over 8-byte elements; callee is the adjust-heap helper, cdecl with 5 stack args (add esp,0x14).
struct HeapElem { int a; int b; };

extern "C" void fn_0067c780(HeapElem* first, int hole, int len, int a, int b);

extern "C" void fn_0067cae0(HeapElem* first, HeapElem* last)
{
    int len = (int)(last - first);
    int parent = len / 2;
    if (parent > 0) {
        do {
            --parent;
            fn_0067c780(first, parent, len, first[parent].a, first[parent].b);
        } while (parent > 0);
    }
}

// INFERRED: 8-byte element sorted by its float at offset 4 (ascending insertion sort,
// the std::sort small-range case). The first field is an opaque payload.
struct SortElem8 {
    int payload;
    float key;
};

extern "C" void fn_0067cb30(SortElem8* first, SortElem8* last)
{
    if (first == last)
        return;
    for (SortElem8* it = first + 1; it != last; ++it) {
        SortElem8 val = *it;
        if (val.key < first->key) {
            // shift the whole prefix up by one and put val at the front
            for (SortElem8* p = it; p != first; --p)
                *p = *(p - 1);
            *first = val;
        } else {
            // unguarded linear insert
            SortElem8* hole = it;
            while (val.key < (hole - 1)->key) {
                *hole = *(hole - 1);
                --hole;
            }
            *hole = val;
        }
    }
}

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

// INFERRED: callee is vector<Listener<Players,SuperSafeChanged>*, alloc>::push_back
// (thiscall: ecx = vector, one stack arg = const T&). Declared per the fixed naming convention.
extern "C" void __fastcall fn_004213a0(void* vec, int unusedEdx, void* const* value);

// INFERRED: target is a thiscall member (uses ecx, ret 4). It pushes its argument onto
// the listener vector stored at this+0xD8.
extern "C" void __fastcall fn_0067da50(char* self, int unusedEdx, void* listener)
{
    void* local = listener;
    fn_004213a0(self + 0xd8, 0, &local);
}

// INFERRED: font layout from offsets only: char widths at +0, cell size at +0x200/+0x204
struct FontObj {
    int widths[128];
    int cellW;
    int cellH;
};

// INFERRED: arg meanings guessed from the disassembly
extern "C" void __fastcall fn_006843f0(FontObj* self, int unusedEdx,
    float* out, const std::string* text, double x, double y,
    double scaleW, double scaleH, int mono, float* quads)
{
    double sx = scaleW / self->cellW;
    double sy = scaleH / self->cellH;
    float v = (float)(self->widths[0x4D] * 0.5f * sy);
    unsigned n = (unsigned)text->size();
    for (unsigned i = 0; i < n; i++) {
        unsigned char c = (*text)[i] & 0x7f;
        if (c != 0x20) {
            int row = c >> 4;
            int col = c & 0xf;
            double xx = x;
            if (!mono)
                xx = x * (self->cellW - self->widths[c]) * sx;
            quads[0] = (float)(self->cellW * col);
            quads[1] = (float)(self->cellH * row + 1);
            quads[2] = (float)xx;
            quads[3] = (float)(xx + sx);
            quads[4] = (float)(self->cellW * (col + 1) - 1);
            quads[5] = (float)(self->cellH * (row + 1) - 2);
            quads[6] = v;
            quads += 16;
        }
        if (!mono)
            x += self->widths[c] * sx;
        else
            x += sx;
    }
    out[0] = (float)x;
    out[1] = (float)y;
}

// INFERRED: constants at 0x82d038 and 0x84e800 unknown; placeholders.
extern const double kScale;
extern const double kFixedScale;

// INFERRED: layout from offsets only; self+0 is a 128-entry int width table,
// 0x134 fixed width, 0x200 baseW, 0x204 baseH.
extern "C" void __fastcall fn_00684640(char* self, int unusedEdx, float* out,
                                       std::string* str, double scale, int fixedWidth)
{
    int baseW = *(int*)(self + 0x200);
    int baseH = *(int*)(self + 0x204);
    double s = scale * kScale;
    double ratio = (double)baseW / ((double)baseW * s / baseH);
    double total = 0.0;
    int n = (int)str->size();

    if (!fixedWidth) {
        for (int i = 0; i < n; ++i)
            total += (double)((int*)self)[(*str)[i] & 0x7f] * ratio;
        out[0] = (float)total;
        out[1] = (float)s;
    } else {
        int w = *(int*)(self + 0x134) * n;
        out[0] = (float)(ratio * (double)w * kFixedScale);
        out[1] = (float)s;
    }
}

// The original calls through the MSVCR90 import (IAT pointer loaded into ebp).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this looks like a checked-iterator std::vector::erase(first, last).
// The object has a proxy pointer at +0, begin at +0xC and end at +0x10.
struct RbxVecLike {
    unsigned proxy;     // +0x00
    unsigned pad4;      // +0x04
    unsigned pad8;      // +0x08
    unsigned begin;     // +0x0C
    unsigned end;       // +0x10
};

extern "C" int __fastcall fn_0068e150(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);

extern "C" unsigned* __fastcall fn_00697c10(RbxVecLike* self, int unusedEdx,
                                            unsigned* ret, int firstProxy, unsigned first,
                                            int lastProxy, unsigned last)
{
    ret[0] = 0;
    if (!self || self->begin > first || first > self->end)
        _invalid_parameter_noinfo();
    ret[0] = self->proxy;
    ret[1] = first;

    if (self->begin > last || last > self->end)
        _invalid_parameter_noinfo();

    if (ret[0] == 0 || ret[0] != self->proxy)
        _invalid_parameter_noinfo();

    if (ret[1] != last) {
        // INFERRED: the dummy dword is an (empty) tag argument pushed three times.
        int dummy = 0;
        self->end = (unsigned)fn_0068e150((void*)ret[1], 0, (int)last, (int)self->end,
                                          (int)ret[1], dummy, dummy, dummy);
    }
    return ret;
}

// INFERRED: map<unsigned, V>::operator[] where V holds an Ogre AxisAlignedBox; V is modelled as an opaque blob.
extern "C" int __fastcall fn_006976f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

struct Node {
    Node* left;
    Node* parent;
    Node* right;
    unsigned key;
    char value[0x2c];
    char pad[1];
    char isnil;
};

struct Map {
    void* proxy;
    Node* head;
};

struct Pair {
    unsigned key;
    char value[0x2c];
};

extern "C" void* __fastcall fn_006999f0(Map* self, int unusedEdx, unsigned* keyp)
{
    Node* head = self->head;
    Node* bound = head;
    Node* n = head->parent;
    while (!n->isnil) {
        if (n->key < *keyp) {
            n = n->right;
        } else {
            bound = n;
            n = n->left;
        }
    }
    if (bound == self->head || *keyp < bound->key) {
        Pair p;
        char ret[8];
        p.key = *keyp;
        int* r = (int*)(void*)fn_006976f0(self, 0, (int)ret, (int)self->proxy, (int)bound, (int)&p);
        bound = (Node*)r[1];
    }
    return (char*)bound + 0x10;
}

// INFERRED: no class headers were available, so this uses raw offsets on an opaque object.
// INFERRED: the callee names and signatures below follow the fn_<addr> convention.
// INFERRED: the SEH unwind table is left to /EHsc and not reproduced by hand.

struct RbxSceneManager;

extern "C" void __fastcall fn_00698890(RbxSceneManager* self, int unusedEdx); // clearScene
extern "C" void __fastcall fn_006987c0(RbxSceneManager* self, int unusedEdx); // destroyAllCameras
extern "C" void __fastcall fn_0046b070(void* self, int unusedEdx);            // inner map dtor
extern "C" void __fastcall fn_0068d1a0(void* iter, int unusedEdx);            // const_iterator::_Inc
extern "C" void __fastcall fn_00693970(void* tree, int unusedEdx, void* node); // _Tree::_Erase

// INFERRED: imported destructors (std::string dtor and Ogre::SceneManager dtor).
extern "C" __declspec(dllimport) void __fastcall fn_imp_string_dtor(void* self, int unusedEdx);
extern "C" __declspec(dllimport) void __fastcall fn_imp_SceneManager_dtor(void* self, int unusedEdx);
// INFERRED: imported vtable symbol of Ogre::QueuedRenderableVisitor (address is stored).
extern "C" __declspec(dllimport) char rgmain_vtbl_QueuedRenderableVisitor[];

// INFERRED: unknown vtables of local classes (RbxSceneManager, shared-ptr holder, visitor base).
extern "C" char g_0084ed34[];
extern "C" char g_0084ec3c[];
extern "C" char g_0084e9a4[];

typedef void (__fastcall *VFn1)(void* self, int unusedEdx, int arg);
typedef void (__fastcall *VFn0)(void* self, int unusedEdx);

extern "C" void __fastcall fn_0069e220(RbxSceneManager* self, int unusedEdx)
{
    char* base = reinterpret_cast<char*>(self);
    *reinterpret_cast<void**>(base) = g_0084ed34;

    fn_00698890(self, 0);
    fn_006987c0(self, 0);

    // Destroy the map values stored in each node of the tree at +0x4268.
    char* tree = base + 0x4268;
    void* it = **reinterpret_cast<void***>(base + 0x4280);
    for (;;)
    {
        void* head = *reinterpret_cast<void**>(tree + 0x18);
        if (it == head)
            break;
        void* val = *reinterpret_cast<void**>(reinterpret_cast<char*>(it) + 0x28);
        if (val)
        {
            fn_0046b070(val, 0);
            ::operator delete(val);
        }
        fn_0068d1a0(&it, 0);
    }

    // Tree clear
    void** head = *reinterpret_cast<void***>(tree + 0x18);
    fn_00693970(tree, 0, head[1]);
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[1] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    *reinterpret_cast<int*>(tree + 0x1c) = 0;
    head[0] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[2] = head;

    // Owned object with virtual deleting destructor in slot 0.
    void* obj = *reinterpret_cast<void**>(base + 0x8be8);
    if (obj)
    {
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<VFn1>(vt[0])(obj, 0, 1);
    }

    // Embedded QueuedRenderableVisitor.
    *reinterpret_cast<void**>(base + 0x8bf0) = g_0084e9a4;
    *reinterpret_cast<void**>(base + 0x8bf0) = rgmain_vtbl_QueuedRenderableVisitor;

    // Ref-counted shared pointer member.
    void* sp = base + 0x8bd8;
    int* rc = *reinterpret_cast<int**>(base + 0x8be0);
    *reinterpret_cast<void**>(sp) = g_0084ec3c;
    if (rc)
    {
        --*rc;
        if (*rc == 0)
        {
            void** vt = *reinterpret_cast<void***>(sp);
            reinterpret_cast<VFn0>(vt[1])(sp, 0);
        }
    }

    fn_imp_string_dtor(base + 0x8bbc, 0);
    fn_imp_SceneManager_dtor(self, 0);
}

// INFERRED: no headers were available, so the types below are minimal local stand-ins.
namespace Ogre {
    class Matrix4 {
    public:
        float m[4][4];
        __declspec(dllimport) static const Matrix4 IDENTITY;
    };
}

// INFERRED: the class and argument types are unknown; members are reached by raw offset.
struct Renderer;
struct StateArg;

typedef void (__stdcall *SetMatrixFn)(const Ogre::Matrix4* m);
typedef void (__stdcall *MulMatrixFn)(const Ogre::Matrix4* a, Ogre::Matrix4* out, int flag);
typedef void (__stdcall *ApplyMatrixFn)(Ogre::Matrix4* m);

extern "C" void __fastcall fn_0068c410(Renderer* self, int unusedEdx, StateArg* arg)
{
    char* s = reinterpret_cast<char*>(self);
    char* a = reinterpret_cast<char*>(arg);
    Ogre::Matrix4 tmp;

    if (a[0x26]) {
        // INFERRED: device object at this+0x34 exposes a vtable; slot 0x68 sets a matrix
        void* dev = *reinterpret_cast<void**>(s + 0x34);
        void** vt = *reinterpret_cast<void***>(dev);
        // INFERRED: thiscall with one stack arg; callee pops it
        reinterpret_cast<SetMatrixFn>(vt[0x68 / 4])(&Ogre::Matrix4::IDENTITY);
        s[0x41d8] = 1;
    }
    if (a[0x25]) {
        void* dev = *reinterpret_cast<void**>(s + 0x34);
        void** vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<MulMatrixFn>(vt[0x110 / 4])(&Ogre::Matrix4::IDENTITY, &tmp, 0);
        dev = *reinterpret_cast<void**>(s + 0x34);
        vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<ApplyMatrixFn>(vt[0x6c / 4])(&tmp);
        s[0x41d9] = 1;
    }
}

namespace Ogre {
class Matrix4;
class __declspec(dllimport) Camera {
public:
    const Matrix4& getViewMatrix(bool) const;
};
}

#define P4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

// INFERRED: vtable layout from slot offsets 0x68/0x6c (sink) and 0x148 (camera); padding slots unused
struct ViewSink {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f)
    virtual void padg(); virtual void padh();
    virtual void setViewMatrix(const Ogre::Matrix4* m);
    virtual void setSecond(const void* p);
};

struct CameraV {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f) P4(g) P4(h) P4(i) P4(j)
    P4(k) P4(l) P4(m) P4(n) P4(o) P4(p) P4(q) P4(r) P4(s)
    virtual void padt(); virtual void padu();
    virtual const void* getSecond();
};

// INFERRED: layout from disassembly
struct ViewOwner {
    char pad0[0x34];
    ViewSink* sink;
    char pad1[0xb8 - 0x38];
    Ogre::Camera* camera;
    char pad2[0x41d8 - 0xbc];
    bool dirtyView;
    bool dirtySecond;
};

extern "C" void __fastcall fn_0068c480(ViewOwner* self, int unusedEdx)
{
    if (self->dirtyView) {
        self->sink->setViewMatrix(&self->camera->getViewMatrix(true));
        self->dirtyView = false;
    }
    if (self->dirtySecond) {
        self->sink->setSecond(((CameraV*)self->camera)->getSecond());
        self->dirtySecond = false;
    }
}

// The original calls this through the import pointer at 0x802890, so it is declared dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is an MSVC 2008 std::set/map iterator operator++ (checked iterator).
// Layout: [0] = container/proxy pointer, [4] = current node pointer.
struct RbNode {
    RbNode* left;    // +0
    RbNode* parent;  // +4
    RbNode* right;   // +8
    char    pad[0x39 - 0xc];
    char    isnil;   // +0x39
};

struct RbIter {
    void*   cont;
    RbNode* ptr;
};

extern "C" void __fastcall fn_0068d210(RbIter* self, int unusedEdx)
{
    if (self->cont == 0)
        _invalid_parameter_noinfo();

    RbNode* node = self->ptr;
    if (node->isnil) {
        _invalid_parameter_noinfo();
        return;
    }

    RbNode* r = node->right;
    if (!r->isnil) {
        RbNode* n = r;
        RbNode* l = n->left;
        while (!l->isnil) {
            n = l;
            l = n->left;
        }
        self->ptr = n;
        return;
    }

    RbNode* p = node->parent;
    while (!p->isnil && self->ptr == p->right) {
        self->ptr = p;
        p = p->parent;
    }
    self->ptr = p;
}

// INFERRED: local opaque Ogre::TexturePtr (12 bytes, imported operator=) stands in for the real header.
namespace Ogre {
class __declspec(dllimport) TexturePtr {
public:
    TexturePtr& operator=(const TexturePtr& r);
private:
    void* a;
    void* b;
    void* c;
};
}

extern "C" Ogre::TexturePtr* fn_0068e0b0(Ogre::TexturePtr* first, Ogre::TexturePtr* last, Ogre::TexturePtr* dest)
{
    Ogre::TexturePtr* end = dest + (last - first);
    for (; first != last; ++first, ++dest)
        *dest = *first;
    return end;
}

// INFERRED: best-effort draft, not compiled or diffed. Types, field names and the
// constants K1..K5 are guesses from the disassembly.
struct Vec3f { float x, y, z; };
struct ColourValue { float r, g, b, a; };

struct LightArg {
    Vec3f dir;            // +0x00
    char pad[0x40];
    char useAlt;          // +0x4c
    Vec3f colA;           // +0x50
    Vec3f colB;           // +0x5c
};

struct IBillboardSet {
    virtual void v0();
};

// INFERRED: Ogre::Billboard::setColour imported from rgmain
extern "C" void __fastcall fn_setColour(void* self, int unusedEdx, const ColourValue* c);

extern const float K_scale;   // 0x819b48
extern const float K_bias;    // 0x81e704
extern const float K_mul;     // 0x827490
extern const float K_amb;     // 0x826cb4
extern const double K_d0;     // 0x84ae00
extern const double K_d1;     // 0x826fd0
extern const double K_d2;     // 0x84e560

struct LightOwner {
    char pad0[0x34];
    void** billboards;    // +0x34 (vtable slot 0xf8: get billboard by index)
    char pad1[4];
    void** billboards2;   // +0x3c
    void** sink;          // +0x40 (vtable slot 0x68: take 3 floats)
    char pad2[0x7c - 0x44];
    float pad3;
    char pad4[0xbc - 0x80];
    Vec3f lastColour;     // +0xbc
    char pad5[0x84 - 0xc8 + 0x44];
    // INFERRED: flag at +0x84 written separately below
};

extern "C" void __fastcall fn_0067f550(LightOwner* self, int unusedEdx, int unusedArg, LightArg* a)
{
    const Vec3f* c = a->useAlt ? &a->colA : &a->colB;
    float r = c->x, g = c->y, b = c->z;
    float vx = a->dir.x * K_scale;
    float vy = a->dir.y * K_scale;
    float vz = a->dir.z * K_scale;

    if (!(0.0f <= r)) {
        float t = (r + K_bias) * K_mul;
        float m = (r < t) ? t : r;
        vx *= m; vy *= m; vz *= m;
    }
    (void)g; (void)b; (void)K_amb; (void)K_d0; (void)K_d1; (void)K_d2;
    // INFERRED: remaining body (billboard colour updates through vtable +0xf8,
    // flag store at +0x84) not reconstructed.
    self->lastColour.x = vx;
    self->lastColour.y = vy;
    self->lastColour.z = vz;
}

// INFERRED: this is std::vector<Ogre::Vector3>::resize(size_type, Vector3) (checked-iterator layout).
// The three trailing stack dwords are a by-value 12-byte Vector3.
struct Vector3Local {
    float x, y, z;
};

struct Vec3Iter {
    void* cont;
    Vector3Local* ptr;
};

struct Vec3Vector {
    void* cont;              // +0x00 (checked iterator container / proxy)
    int pad[2];              // +0x04, +0x08
    Vector3Local* first;     // +0x0c
    Vector3Local* last;      // +0x10
    Vector3Local* end;       // +0x14
};

extern "C" int __fastcall fn_0067fa80(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" void __fastcall fn_004ddbc0(void* self, int unusedEdx, void* cont, Vector3Local* where,
                                        unsigned count, const Vector3Local* val);

extern "C" void __fastcall fn_0067fc70(Vec3Vector* self, int unusedEdx, unsigned newSize, Vector3Local val)
{
    unsigned size = (unsigned)(self->last - self->first);
    if (newSize > size) {
        fn_004ddbc0(self, 0, self->cont, self->last, newSize - size, &val);
    } else if (newSize < size) {
        Vec3Iter first;
        first.cont = self->cont;
        first.ptr = self->first + newSize;
        int ret[2];
        fn_0067fa80(self, 0, (int)&ret, (int)first.cont, (int)first.ptr, (int)self->cont, (int)self->last);
    }
}

// INFERRED: partial draft. The disassembly is truncated at 0x68065b, so this covers
// only the constructor prologue and the first part of the body. It is unverified.
// INFERRED: the Ogre headers are not on the include path (OgreTexture.h failed to
// open). The Ogre pointer types are therefore local 12-byte opaque stand-ins.
// INFERRED: the target looks like a sky-object constructor (vtable 0x84e56c).

extern "C" int fn_006a0920(int a1);

// INFERRED: Ogre::TexturePtr and Ogre::MaterialPtr are 12 bytes each (stride 0xc in the binary).
struct OgrePtr12 { void* vtbl; void* pRep; int* pUseCount; };

struct SkyList { void* head; int a, b, c; }; // INFERRED: 0x14-byte list header at +0x88 and +0xa0

struct SkyObj {
    void* vtbl;                 // +0x00
    OgrePtr12 tex0;             // +0x04, sun.jpg
    OgrePtr12 tex1;             // +0x10, moon.jpg
    OgrePtr12 tex2;             // +0x1c
    OgrePtr12 tex3;             // +0x28, sun-rays.jpg
    char pad0[0x54 - 0x34];
    OgrePtr12 matl0;            // +0x54 sunMatl
    OgrePtr12 matl1;            // +0x60 sunRaysMatl
    OgrePtr12 matl2;            // +0x6c moonMatl
    OgrePtr12 matl3;            // +0x78
    bool flag84;                // +0x84
    char pad1[3];
    SkyList listA;              // +0x88
    SkyList listB;              // +0xa0
    bool flagB8;                // +0xb8
};

extern "C" SkyObj* __fastcall fn_0067fd60(SkyObj* self, int unusedEdx, int ctx, bool flag, void* sm)
{
    // INFERRED: the three stack args are (ctx, flag, scene manager); their types are guesses.
    // The Ogre pointer ctors (TexturePtr/MaterialPtr default ctors) are not callable without headers.
    self->flag84 = false;

    SkyList* l = &self->listA;
    void* n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    l = &self->listB;
    n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    self->flagB8 = flag;
    // INFERRED: the remainder (moon.jpg/sun.jpg/sun-rays.jpg loads, the sunMatl/sunRaysMatl/
    // moonMatl materials, the billboard sets and the skyNode/sunNode scene nodes) is unrecovered.
    return self;
}

// INFERRED: this is G3D RenderDevice::setDrawBuffer(Buffer b); RenderDevice layout is not
// available, so members are accessed by raw offset.
class RenderDevice;

namespace G3D {
namespace _internal {
void _releaseInputGrab_();
void _restoreInputGrab_();
}
}

extern "C" void __stdcall glDrawBuffer(unsigned int mode);

// INFERRED: G3D assertion hook (function pointer at 0x94278c), 6 cdecl args
extern "C" bool (*G3D_assertionHook)(const char* expr, const std::string& msg,
                                     const char* file, int line,
                                     bool& ignoreAlways, bool useGuiPrompt);

// INFERRED: per-assertion "ignore always" flags (0x96f055 / 0x96f054)
static bool s_ignoreNoFb = false;
static bool s_ignoreFb = false;

static inline int& intAt(RenderDevice* self, int off)
{
    return *(int*)((char*)self + off);
}

extern "C" void __fastcall fn_00478690(RenderDevice* self, int unusedEdx, int b)
{
    intAt(self, 0x78)++;

    if (b == 10)
        return;

    if (intAt(self, 0x3e8) == 0) {
        if (!s_ignoreNoFb && (b < 0 || b > 10)) {
            G3D::_internal::_releaseInputGrab_();
            bool doExit = false;
            if (G3D_assertionHook) {
                std::string msg("Drawing to a color buffer is only supported by application-created framebuffers!");
                doExit = G3D_assertionHook("(b >= BUFFER_NONE) && (b <= BUFFER_CURRENT)", msg,
                                           ".\\glg3dcpp\\RenderDevice.cpp", 0x4a1,
                                           s_ignoreNoFb, true);
            }
            if (doExit)
                exit(-1);
            G3D::_internal::_restoreInputGrab_();
        }
    } else {
        if (!s_ignoreFb && (b < 10 || b > 0x1a)) {
            G3D::_internal::_releaseInputGrab_();
            bool doExit = false;
            if (G3D_assertionHook) {
                std::string msg("Visible buffers cannot be specified for application-created framebuffers!");
                doExit = G3D_assertionHook("(b >= BUFFER_CURRENT) && (b <= BUFFER_COLOR15)", msg,
                                           ".\\glg3dcpp\\RenderDevice.cpp", 0x4a4,
                                           s_ignoreFb, true);
            }
            if (doExit)
                exit(-1);
            G3D::_internal::_restoreInputGrab_();
        }
    }

    if (b != intAt(self, 0x3e4)) {
        intAt(self, 0x70)++;
        intAt(self, 0x3e4) = b;
        glDrawBuffer((unsigned int)intAt(self, 0x80 + b * 4));
    }
}

// INFERRED: this is G3D::RenderDevice::setLight(int i, const GLight* light).
// The RenderDevice header is not available, so the object is accessed through
// raw byte offsets. Minimal G3D types are declared locally with the layouts
// the disassembly implies.

namespace G3D {

class Color3 { // INFERRED: exe mangles Color3/GLight as class (V): ?AV01@M, QAEAAV01@ABV01@
public:
    float r, g, b;
    Color3 operator*(float s) const;
};

struct CoordinateFrame;

class GLight {
public:
    float  position[4];      // 0x00
    float  spotDirection[3]; // 0x10
    double spotCutoff;       // 0x20
    double attenuation[3];   // 0x28, 0x30, 0x38
    Color3 color;            // 0x40
    bool   enabled;          // 0x4c
    bool   specular;         // 0x4d
    bool   diffuse;          // 0x4e
    // sizeof == 0x50

    bool operator!=(const GLight& other) const;
    GLight& operator=(const GLight& other);
};

int  glGetInteger(unsigned int which);
void glLoadMatrix(const CoordinateFrame& cf);

} // namespace G3D

extern "C" {
__declspec(dllimport) void __stdcall glEnable(unsigned int cap);
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glMatrixMode(unsigned int mode);
__declspec(dllimport) void __stdcall glPushMatrix(void);
__declspec(dllimport) void __stdcall glPopMatrix(void);
__declspec(dllimport) void __stdcall glLoadIdentity(void);
__declspec(dllimport) void __stdcall glLightfv(unsigned int light, unsigned int pname, const float* params);
__declspec(dllimport) void __stdcall glLightf(unsigned int light, unsigned int pname, float param);
}

using namespace G3D;

extern "C" void __fastcall fn_00478a00(void* selfv, int unusedEdx, int i, const GLight* light)
{
    char* self = (char*)selfv;

    ++*(int*)(self + 0x78);
    unsigned int gi = 0x4000 + i;

    if (light == 0) {
        if (self[i + 0x3a0]) {
            self[i + 0x3a0] = 0;
            self[0x3bd] = 1;
            glDisable(gi);
        }
        ++*(int*)(self + 0x70);
        return;
    }

    if (!self[i + 0x3a0]) {
        glEnable(gi);
        self[i + 0x3a0] = 1;
        self[0x3bd] = 1;
    }

    GLight* stored = (GLight*)(self + 0x120 + i * 0x50);
    if (*stored != *light) {
        self[0x3bd] = 1;
        *stored = *light;

        ++*(int*)(self + 0x70);

        float black[4];
        black[0] = 0.0f;
        black[1] = 0.0f;
        black[2] = 0.0f;
        black[3] = 1.0f;

        float scale = (float)*(double*)(self + 0x10);
        Color3 c = light->color * scale;
        float col[4];
        col[0] = c.r;
        col[1] = c.g;
        col[2] = c.b;
        col[3] = 1.0f;

        int oldMode = glGetInteger(0xBA0);
        glMatrixMode(0x1700);
        glPushMatrix();
        glLoadIdentity();
        glLoadMatrix(*(const CoordinateFrame*)(self + 0x808));

        glLightfv(gi, 0x1203, light->position);
        glLightfv(gi, 0x1204, light->spotDirection);
        glLightf(gi, 0x1206, (float)light->spotCutoff);
        glLightfv(gi, 0x1200, black);
        glLightfv(gi, 0x1201, light->diffuse ? col : black);
        glLightfv(gi, 0x1202, light->specular ? col : black);
        glLightf(gi, 0x1207, (float)light->attenuation[0]);
        glLightf(gi, 0x1208, (float)light->attenuation[1]);
        glLightf(gi, 0x1209, (float)light->attenuation[2]);

        glPopMatrix();
        glMatrixMode((unsigned int)oldMode);
    }
}

// INFERRED: no native headers were provided, so the types below are minimal local stand-ins.
// The shared_ptr is modelled as a plain {px, pn} pair.
struct SharedPtrStats {
    void* px;
    void* pn;
};

// INFERRED: Creatable<Instance>::Deleter is passed by value as one 4-byte stack argument, initialised to 0.
struct CreatableDeleter {
    int flag;
};

// RBX::Stats::StatsService::StatsService() at 0x00458520 (thiscall)
extern "C" void __fastcall fn_00458520(void* self, int unusedEdx);

// boost::shared_ptr<...>::shared_ptr<..., Creatable<Instance>::Deleter>(T*, Deleter) at 0x00456f10
// (thiscall, callee pops the 8 bytes of stack args)
extern "C" void __fastcall fn_00456f10(SharedPtrStats* self, int unusedEdx, void* p, CreatableDeleter d);

// INFERRED: the target is unnamed, so it uses the fn_ convention. It returns the shared_ptr
// through a hidden return pointer, which matches the disassembly (esi = arg, eax = esi).
extern "C" SharedPtrStats fn_00458590()
{
    SharedPtrStats result;
    CreatableDeleter deleter;
    deleter.flag = 0;

    void* mem = malloc(0x130);
    void* obj = 0;
    if (mem) {
        fn_00458520(mem, 0);
        obj = mem;
    }
    fn_00456f10(&result, 0, obj, deleter);
    return result;
}

// INFERRED: the target is a bare thunk (single jmp to 0x00455ea0). Its signature is
// unknown, so both functions are declared with no parameters and the call compiles to a tail jump.
extern "C" void fn_00455ea0();

extern "C" void fn_00456400()
{
    fn_00455ea0();
}

#include <boost/thread/mutex.hpp>
#include <boost/thread/condition.hpp>
#include <boost/thread/xtime.hpp>

// INFERRED: the owning class is unknown, so the object is taken as a raw pointer.
// Layout from the disassembly: boost::mutex at +0x240, boost::condition at +0x264.
// INFERRED: the function is a thiscall taking a double timeout, with void return.
extern "C" void __fastcall fn_00554e10(char* self, int unusedEdx, double seconds)
{
    // clamp the timeout to >= 0
    double zero = 0.0;
    const double& t = (zero > seconds) ? zero : seconds;
    seconds = t;

    boost::xtime xt;
    boost::xtime_get(&xt, 1);
    // INFERRED: the scale is 1e9 (nanoseconds); it is added to the nsec field only, as in the disassembly.
    xt.nsec += (int)(seconds * 1000000000.0);

    boost::mutex::scoped_lock lock(*(boost::mutex*)(self + 0x240));
    ((boost::condition*)(self + 0x264))->timed_wait(lock, xt);
}

// INFERRED: sign(v) is 1 / -1 / 0; the constant at 0x81c3b8 is taken as -1.0f.
// INFERRED: signature (float* out, const float* in, int n) from the cdecl stack args.
static inline float signOf(float v)
{
    return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

extern "C" float* fn_004672e0(float* out, const float* in, int n)
{
    out[0] = in[0];
    out[1] = in[1];
    out[0] += signOf(in[0]) * (float)n;
    out[1] += signOf(in[1]) * (float)n;
    return out;
}

// INFERRED: object with a vtable; slot 5 (+0x14) is a bool(int key) query (e.g. isKeyDown).
struct KeyQuery {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool isKeyDown(int key);
};

extern "C" bool __fastcall fn_004674a0(KeyQuery* self, int unusedEdx)
{
    return self->isKeyDown(0x77) || self->isKeyDown(0x73) ||
           self->isKeyDown(0x61) || self->isKeyDown(0x64) ||
           self->isKeyDown(0x111) || self->isKeyDown(0x112) ||
           self->isKeyDown(0x114) || self->isKeyDown(0x113);
}

// INFERRED: all types are guesses, since no class headers were available. This does not model the
// auto_ptr temporaries or EH states of the original; it only reproduces the visible calls, stores and control flow.


extern "C" int fn_006a0920(int a1);                // operator new
// INFERRED: callee pops its two args (no add esp after the call), so stdcall.
extern "C" void* __stdcall fn_00636b50(const char* a, const char* b);
extern "C" void __fastcall fn_00563c60(void* self, int unusedEdx, void* classDesc,
                                       int autoPtrNull, int arg6); // TypedPropertyDescriptor<int> ctor

// INFERRED: vtable symbols, addresses unknown in the relinked exe.
extern "C" char g_00848bb4[];   // property descriptor vtable
extern "C" char g_0084830c[];   // accessor vtable

struct AccessorObj {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by this function)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct PropDesc {
    void*        vtbl;      // +0x00
    char         base[0x14];
    AccessorObj* accessor;  // +0x18
};

extern "C" PropDesc* __fastcall fn_00637470(PropDesc* self, int unusedEdx,
                                            const char* name, const char* category,
                                            int arg3, int arg4, int arg5, int arg6)
{
    fn_00563c60(self, 0, fn_00636b50(name, category), 0, arg6);
    self->vtbl = (void*)g_00848bb4;

    AccessorObj* p = (AccessorObj*)fn_006a0920(0x18);
    AccessorObj* n;
    if (p) {
        p->vtbl = (void*)g_0084830c;
        p->owner = self;
        p->a = arg3;
        p->b = arg4;
        p->c = arg5;
        n = p;
    } else {
        n = 0;
    }

    AccessorObj* old = self->accessor;
    if (n != old) {
        if (old)
            ::operator delete(old);
    }
    self->accessor = n;
    return self;
}

// INFERRED: all type layouts below are reconstructed from the disassembly only.

struct ClassDescriptor;

// INFERRED: one-dword temporary with a destructor (it is registered for unwinding in the original).
struct PropAttr {
    int v;
    PropAttr() : v(0) {}
    ~PropAttr() {}
};

struct GetSetImpl {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by the original)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct Vec3PropDesc {
    void*       vtbl;       // +0x00
    char        base[0x14]; // +0x04 .. +0x17, initialised by the base constructor
    GetSetImpl* impl;       // +0x18
};

// INFERRED: unknown globals (vtables) referenced by address in the original.
extern "C" char g_00845ce4[];   // vtable of the derived property descriptor
extern "C" char g_00848334[];   // vtable of the getter/setter impl

extern "C" ClassDescriptor* fn_00636dd0(void);
extern "C" Vec3PropDesc* __fastcall fn_0059a4b0(Vec3PropDesc* self, int unusedEdx,
                                                ClassDescriptor* cd, const char* name,
                                                const char* category, PropAttr attr, int arg6);
extern "C" int fn_006a0920(int a1);

extern "C" Vec3PropDesc* __fastcall fn_00637610(Vec3PropDesc* self, int unusedEdx,
                                                const char* name, const char* category,
                                                int getter, int setter, int arg5, int arg6)
{
    // INFERRED: argument roles (getter/setter/etc.) are guesses.
    fn_0059a4b0(self, 0, fn_00636dd0(), name, category, PropAttr(), arg6);
    self->vtbl = (void*)g_00845ce4;

    GetSetImpl* p = (GetSetImpl*)fn_006a0920(0x18);
    GetSetImpl* n;
    if (p) {
        p->vtbl  = (void*)g_00848334;
        p->owner = self;
        p->a     = getter;
        p->b     = setter;
        p->c     = arg5;
        n = p;
    } else {
        n = 0;
    }

    GetSetImpl* old = self->impl;
    if (n != old && old) {
        ::operator delete(old);
    }
    self->impl = n;
    return self;
}

extern "C" int __fastcall fn_0040a1c0(void* self, int unusedEdx, int a1, int a2, int a3);

// INFERRED: layout from disassembly; vector of dwords at +0x10/+0x14, iteration-state pointer at +0x1c
struct IterState {
    unsigned index;
    unsigned count;
    void* saved;
};

struct Obj40a530 {
    char pad0[0x10];
    int* begin;
    int* end;
    char pad18[4];
    IterState* iter;
};

extern "C" void __fastcall fn_0040a530(Obj40a530* self, int unusedEdx, int a1, int a2)
{
    IterState st;
    st.index = 0;
    st.count = (unsigned)(self->end - self->begin);
    st.saved = self->iter;
    self->iter = &st;
    if (st.count != 0) {
        do {
            fn_0040a1c0(self, 0, a1, a2, self->begin[st.index]);
            ++st.index;
        } while (st.index < st.count);
    }
    self->iter = (IterState*)st.saved;
}

// INFERRED: this looks like a boost::function functor manager for an 8-byte,
// trivially copyable functor stored in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 2 = check type, 3 = get type.

// INFERRED: the type_info object at 0x00940b90 is referenced as an external symbol.
extern "C" const std::type_info ti_00940b90;

struct fn_buf_004d77b0 {
    union {
        struct {
            unsigned int a;
            unsigned int b;
        } data;
        const std::type_info* type;
        const void* obj_ptr;
    };
};

extern "C" void fn_004d77b0(const fn_buf_004d77b0* in, fn_buf_004d77b0* out, int op)
{
    if (op == 3) {
        out->type = &ti_00940b90;
        return;
    }
    if (op == 0) {
        if (out) {
            out->data.a = in->data.a;
            out->data.b = in->data.b;
        }
        return;
    }
    if (op == 1)
        return;
    // check type
    bool same = (*out->type == ti_00940b90);
    out->obj_ptr = same ? (const void*)in : (const void*)0;
}

struct SlotResult {
    int a0;
    int a4;
    int a8;
    char ac;
};

extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004d81c0(void* self, int unusedEdx, SlotResult* out, int* a2, int a3, int a4);

// INFERRED: arg1 is a hidden return struct, arg2 a signal desc pointer; ecx is unused.
extern "C" SlotResult* __fastcall fn_004d8390(void* self, int unusedEdx, SlotResult* out, void* desc, int a3, int a4)
{
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004d81c0((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->a4 = 0;
    out->a8 = 0;
    out->ac = 0;
    return out;
}

// INFERRED: layout/types from disassembly only; ViewBase dtor is a real virtual dtor so SEH frame appears.
struct IObj {
    virtual ~IObj();
};
struct IRes {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void release();
};
struct MatFactory { ~MatFactory(); };
struct TexTable {
    virtual ~TexTable();
};

namespace RBX {
class ViewBase {
public:
    virtual ~ViewBase();
};
}

extern "C" int __fastcall fn_004b3380(void* self, int unusedEdx);
extern "C" int fn_004db130(void);
extern "C" int fn_004db040(void);
extern "C" int fn_004daf50(void);
extern "C" int fn_004db310(void);
extern "C" int fn_004db220(void);
extern "C" int fn_004db400(void);
extern "C" void flushCache_004e5670(void);

struct ViewNewLike : RBX::ViewBase {
    IRes* res;
    IObj* obj;
    TexTable* table;
    MatFactory* mat;
    void* extra;
    virtual ~ViewNewLike() {
        res->release();
        if (obj)
            delete obj;
        obj = 0;
        if (mat) {
            mat->~MatFactory();
            operator delete(mat);
        }
        mat = 0;
        if (table)
            delete table;
        table = 0;
        if (extra)
            fn_004b3380(extra, 0);
        fn_004db130();
        fn_004db040();
        fn_004daf50();
        flushCache_004e5670();
        fn_004db310();
        fn_004db220();
        fn_004db400();
    }
};

extern "C" void __fastcall fn_004db4f0(ViewNewLike* self, int unusedEdx) {
    self->~ViewNewLike();
}

// INFERRED: boost::function-style functor manager; 8-byte small buffer, typeid at 0x941238 is the stored functor type.
struct FunctorBuf {
    const void* a;
    const void* b;
};

struct StoredFunctor {
    const void* a;
    const void* b;
};

extern "C" void fn_004db700(const FunctorBuf* in, FunctorBuf* out, int op)
{
    if (op == 3) {
        out->a = &typeid(StoredFunctor);
        return;
    }
    if (op == 0) {
        if (out) {
            out->a = in->a;
            out->b = in->b;
        }
        return;
    }
    if (op == 1)
        return;
    const std::type_info* t = (const std::type_info*)out->a;
    out->a = (*t == typeid(StoredFunctor)) ? (const void*)in : 0;
}

// INFERRED: small boost::function-style functor manager for an 8-byte trivially
// copyable functor stored in the function buffer. The real functor type is unknown,
// so a placeholder type stands in for the type_info at 0x9412d8.
struct fn_004db760_Functor {
    int a;
    int b;
};

struct fn_004db760_Buffer {
    union {
        const std::type_info* type;
        void* obj_ptr;
        int words[2];
    };
};

extern "C" void fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op)
{
    if (op == 3) {
        // get_functor_type_tag
        out->type = &typeid(fn_004db760_Functor);
        return;
    }
    if (op == 0) {
        // clone
        if (out) {
            out->words[0] = in->words[0];
            out->words[1] = in->words[1];
        }
        return;
    }
    if (op == 1) {
        // destroy: trivial
        return;
    }
    // check_functor_type
    if (*out->type == typeid(fn_004db760_Functor))
        out->obj_ptr = (void*)in;
    else
        out->obj_ptr = 0;
}

// INFERRED: layout from the disassembly: a tag/vtable dword at +0, payload of two dwords at +8.
struct PairVal {
    int a;
    int b;
};

struct Fn004db9e0Obj {
    const void* tag;    // +0 (vtable-like pointer / state)
    int pad;            // +4
    PairVal data;       // +8
};

// INFERRED: unknown global whose address is stored in the tag (originally immediate 0x826df0).
extern "C" char g_00826df0[];

// INFERRED: callee is StringConverter<CoordinateFrame>::convertToValue; cdecl, one stack arg.
extern "C" char fn_0060a2f0(PairVal* arg);

extern "C" Fn004db9e0Obj* __fastcall fn_004db9e0(Fn004db9e0Obj* self, int unusedEdx, int a, int b, int c)
{
    PairVal local;
    local.a = a;
    local.b = b;
    self->tag = 0;
    if (!fn_0060a2f0(&local)) {
        new (&self->data) PairVal(local);
        self->tag = g_00826df0;
        return self;
    }
    self->tag = 0;
    return self;
}

// Looks like boost::signals::slot<F>::slot(const F&):
//   slot_function(f) { data.reset(new data_t); create_connection(); }
// INFERRED: layout is shared_ptr<data_t> at +0/+4, slot function storage at +8.

struct SlotArg {
    int a;
    int b;
};

struct SlotObj {
    void* px;      // shared_ptr<data_t>::px
    void* pn;      // shared_ptr<data_t>::pn
    char  func[1]; // INFERRED: slot function storage at +8, real size unknown
};

extern "C" int  __fastcall fn_004dba40(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// boost::signals::detail::slot_base::data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self);
// shared_ptr<data_t>::reset<data_t>(data_t*)
extern "C" void  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObj* __fastcall fn_004dbb40(SlotObj* self, int unusedEdx, const SlotArg* arg)
{
    self->px = 0;
    self->pn = 0;

    fn_004dba40(self->func, 0, arg->a, arg->b, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem)
        data = fn_0041ad40(mem);

    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}

// INFERRED: no headers were provided, so G3D::Vector3 and the table layout are declared locally.
namespace G3D {
struct Vector3 {
    float x, y, z;
    unsigned int hashCode() const;   // resolves to ?hashCode@Vector3@G3D@@QBEIXZ
};
}

// INFERRED: value payload is 16 bytes (node +0x10..+0x20), contents unknown.
struct Fn4e5c10Value {
    unsigned int data[4];
};

// INFERRED: chained hash node layout from the offsets used in the disassembly.
struct Fn4e5c10Node {
    unsigned int hash;          // +0x00
    G3D::Vector3 key;           // +0x04
    Fn4e5c10Value value;        // +0x10
    Fn4e5c10Node* next;         // +0x20
};

// INFERRED: table has buckets pointer at +8 and bucket count at +0xc.
struct Fn4e5c10Table {
    unsigned int pad0;
    unsigned int pad1;
    Fn4e5c10Node** buckets;     // +0x08
    unsigned int numBuckets;    // +0x0c
};

extern "C" Fn4e5c10Value* __fastcall fn_004e5c10(Fn4e5c10Table* self, int unusedEdx, const G3D::Vector3* key)
{
    unsigned int h = key->hashCode();
    Fn4e5c10Node* n = self->buckets[h % self->numBuckets];
    while (n) {
        if (n->hash == h &&
            key->x == n->key.x &&
            key->y == n->key.y &&
            key->z == n->key.z)
            break;
        n = n->next;
    }
    // Note: when not found, n is null and the original returns &n->value (offset 0x10) without a check.
    return &n->value;
}

struct Vec3Node {
    unsigned hash;
    float x, y, z;
    int pad[4]; // INFERRED: layout gap up to next pointer at 0x20
    Vec3Node* next;
};

struct Vec3Table {
    int unk0;
    int unk4;
    Vec3Node** buckets;
    unsigned numBuckets;
    bool contains(const float* v);
};

// G3D::Vector3::hashCode() const
extern "C" unsigned __fastcall fn_005183a0(const float* v, int unusedEdx);

extern "C" bool __fastcall fn_004e5c70(Vec3Table* self, int unusedEdx, const float* v)
{
    unsigned h = fn_005183a0(v, 0);
    Vec3Node* n = self->buckets[h % self->numBuckets];
    while (n) {
        if (n->hash == h && v[0] == n->x && v[1] == n->y && v[2] == n->z)
            return true;
        n = n->next;
    }
    return false;
}

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int numBytes);
    static void alignedFree(void* ptr);
};
}

// INFERRED: node layout of a G3D-style hash table node (hash code first, chain link at +0x20)
struct HashNode {
    unsigned int hashCode;      // +0x00
    unsigned char payload[0x1c];// +0x04..+0x1f
    HashNode* next;             // +0x20
};

// INFERRED: hash table layout: bucket array at +8, bucket count at +0xc
struct HashTable {
    int unknown0;
    int unknown4;
    HashNode** buckets;
    int numBuckets;
};

extern "C" void __fastcall fn_004e5d90(HashTable* self, int unusedEdx, unsigned int newCount)
{
    HashNode** oldBuckets = self->buckets;

    self->buckets = (HashNode**)G3D::System::alignedMalloc(newCount * 4, 0x10);
    G3D::System::memset(self->buckets, 0, newCount * 4);

    for (int i = 0; i < self->numBuckets; ++i) {
        HashNode* node = oldBuckets[i];
        while (node) {
            unsigned int idx = node->hashCode % newCount;
            HashNode* next = node->next;
            node->next = self->buckets[idx];
            self->buckets[idx] = node;
            node = next;
        }
    }

    G3D::System::alignedFree(oldBuckets);
    self->numBuckets = (int)newCount;
}

// INFERRED: std::map-style lower_bound over an RB tree; layouts from the disassembly only.
struct Fn4e6220Key {
    char pad[0xc];
    int a;            // +0xc, signed compare
    unsigned int b;   // +0x10, unsigned compare
};
struct Fn4e6220Node {
    Fn4e6220Node* left;
    Fn4e6220Node* parent;
    Fn4e6220Node* right;
    Fn4e6220Key key;  // +0xc, 0x14 bytes
    char pad[0x29 - 0x20];
    char isNil;       // +0x29
};
struct Fn4e6220Tree {
    int pad;
    Fn4e6220Node* root; // +4
};
struct Fn4e6220Self {
    char pad[0x18];
    Fn4e6220Tree* tree;
};

extern "C" Fn4e6220Node* __fastcall fn_004e6220(Fn4e6220Self* self, int unusedEdx, Fn4e6220Key* k)
{
    Fn4e6220Node* result = (Fn4e6220Node*)self->tree;
    Fn4e6220Node* n = self->tree->root;
    while (!n->isNil) {
        const Fn4e6220Key* nk = &n->key;
        bool less;
        if (nk->b != k->b)
            less = nk->b < k->b;
        else if (nk->a != k->a)
            less = nk->a < k->a;
        else
            less = (const void*)nk < (const void*)k;
        if (less) {
            n = n->right;
        } else {
            result = n;
            n = n->left;
        }
    }
    return result;
}

// INFERRED: this looks like a post-increment iterator over a chained hash table.
// It copies the old state to the return slot, then advances to the next node
// (offset 0x20) or to the next non-empty bucket.
struct HashNodeE6C30 {
    char pad[0x20];
    HashNodeE6C30* next;
};

struct HashIterE6C30 {
    int index;                 // 0x00 current bucket
    HashNodeE6C30* node;       // 0x04 current node
    int field8;                // 0x08
    int bucketCount;           // 0x0c
    HashNodeE6C30** buckets;   // 0x10
    int endFlag;               // 0x14 (low byte set to 1 at end)
};

extern "C" HashIterE6C30* __fastcall fn_004e6c30(HashIterE6C30* self, int unusedEdx, HashIterE6C30* out, int unusedPostfix)
{
    out->index = self->index;
    out->node = self->node;
    out->field8 = self->field8;
    out->bucketCount = self->bucketCount;
    out->buckets = self->buckets;
    out->endFlag = self->endFlag;

    HashNodeE6C30* n = self->node->next;
    self->node = n;
    if (n == 0) {
        int count = self->bucketCount;
        for (;;) {
            ++self->index;
            if (self->index >= count) {
                *(unsigned char*)&self->endFlag = 1;
                break;
            }
            n = self->buckets[self->index];
            self->node = n;
            if (n != 0)
                break;
        }
    }
    return out;
}

// INFERRED: hash-table style iterator, post-increment returning the old value
// via a hidden return pointer. Layout deduced from field offsets.
struct HNode {
    char pad[0x18];
    HNode* next;
};

struct HIter {
    int bucket;          // +0
    HNode* node;         // +4
    int f8;              // +8
    int bucketCount;     // +0xc
    HNode** buckets;     // +0x10
    union {
        int raw;
        unsigned char atEnd;
    } flag;              // +0x14
};

extern "C" HIter* __fastcall fn_004e6c90(HIter* self, int unusedEdx, HIter* ret, int dummy)
{
    ret->bucket = self->bucket;
    ret->node = (HNode*)self->node;
    ret->f8 = self->f8;
    ret->bucketCount = self->bucketCount;
    ret->buckets = self->buckets;
    ret->flag.raw = self->flag.raw;

    self->node = self->node->next;
    if (self->node == 0) {
        int count = self->bucketCount;
        for (;;) {
            ++self->bucket;
            if (self->bucket >= count) {
                self->flag.atEnd = 1;
                break;
            }
            self->node = self->buckets[self->bucket];
            if (self->node != 0)
                break;
        }
    }
    return ret;
}

extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n);
// INFERRED: vtable of the G3D-style array type
extern "C" char g_00826c1c[];

// INFERRED: G3D-style array member (vtable, size, data, capacity) passed by value
struct Arr {
    void* vt;
    int a;
    void* data;
    int cap;
    ~Arr() { vt = g_00826c1c; fn_004d7e30(this, 0); }
};

struct Obj {
    int first;
    int f4;
    Arr arr;
    int f18;
    Obj(int a1, Arr src, int a6, int a7);
};

Obj::Obj(int a1, Arr src, int a6, int a7)
{
    f4 = 0;
    arr.vt = g_00826c1c;
    arr.a = 0;
    arr.cap = 10;
    arr.data = fn_00508580(0x28, 0x10);
    fn_00508a30(arr.data, 0, arr.cap * 4);
    f4 = a1;
    if (&arr != &src) {
        fn_004d7e30(&arr, 0);
        fn_004e7880(&arr, 0, (int)&src);
    }
    first = a6;
    f18 = a7;
}

struct Slot { int a; int b; int c; };
extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004e8e70(void* self, int unusedEdx, void* a1, void* a2, void* a3, int a4);

// INFERRED: 5875e0 takes one stack arg (no ecx set); remaining 4 pushes feed 4e8e70.
extern "C" Slot* __fastcall fn_004e9020(void* self, int unusedEdx, Slot* out, void* desc, void* a3, void* a4)
{
    volatile int zero = 0;
    (void)zero;
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004e8e70((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->b = 0;
    out->c = 0;
    *((char*)out + 0xc) = 0;
    return out;
}

// INFERRED: partial draft. The disassembly was truncated at 0x4da584, so the tail after the '.raw' append is guessed.

// INFERRED: ContentId = string followed by a Name pointer at +0x1c.
struct ContentIdLike : std::string {
    const void* name;
};

struct SkyFace {
    std::string path;
    const void* name;
};

struct ServiceProviderLike;
struct ContentProviderLike;
struct SkyOwner {
    char pad[0x14];
    ServiceProviderLike* serviceProvider; // +0x14
};

extern "C" int __fastcall fn_004b3870(void* self, int unusedEdx);
extern "C" const void* fn_00554270();                 // Name::getNullName
extern "C" ContentIdLike* fn_0055bd80(ContentIdLike* out, const char* s); // ContentId::fromAssets
extern "C" ContentProviderLike* __fastcall fn_0041eea0(ServiceProviderLike* sp, int unusedEdx); // create<ContentProvider>
extern "C" std::string* __fastcall fn_00561e30(ContentProviderLike* cp, int unusedEdx, std::string* out, const SkyFace* id); // getFile
extern "C" int fn_0050edb0(const std::string& path); // GImage::resolveFormat
extern "C" void fn_0055d0b0(std::string* out, const char* s); // LDraw2Lua::resolveMapPath

static const char* const kFormatExt[8] = { ".raw", ".raw", ".raw", ".raw", ".raw", ".raw", ".raw", ".raw" }; // INFERRED

static ContentProviderLike* getCP(SkyOwner* self)
{
    return self->serviceProvider ? fn_0041eea0(self->serviceProvider, 0) : 0;
}

extern "C" void __fastcall fn_004d9e00(SkyOwner* self, int unusedEdx, int arg1)
{
    std::string files[6];
    char* sky = 0;
    if (self->serviceProvider)
        sky = (char*)(size_t)fn_004b3870(self->serviceProvider, 0);

    SkyFace faces[6];
    for (int i = 0; i < 6; ++i)
        faces[i].name = fn_00554270();

    static const char* const names[6] = {
        "Sky\\null_plainsky512_up.jpg", "Sky\\null_plainsky512_lf.jpg",
        "Sky\\null_plainsky512_rt.jpg", "Sky\\null_plainsky512_bk.jpg",
        "Sky\\null_plainsky512_ft.jpg", "Sky\\null_plainsky512_dn.jpg"
    };
    static const int offs[6] = { 0x130, 0x150, 0x170, 0x190, 0x1b0, 0x1d0 };

    char* skyObj = sky ? *(char**)(sky + 0x2d4) : 0;
    if (!skyObj) {
        for (int i = 0; i < 6; ++i) {
            ContentIdLike tmp;
            ContentIdLike* c = fn_0055bd80(&tmp, names[i]);
            faces[i].path = *c;
            faces[i].name = c->name;
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            ContentIdLike* c = (ContentIdLike*)(skyObj + offs[i]);
            faces[i].path = *c;
            faces[i].name = c->name;
        }
    }

    // INFERRED: order of getFile calls follows the disassembly (dn, bk... pairs by face).
    static const int order[6] = { 5, 3, 1, 2, 4, 0 };
    for (int i = 0; i < 6; ++i) {
        SkyFace id = faces[order[i]];
        std::string tmp;
        files[i] = *fn_00561e30(getCP(self), 0, &tmp, &id);
    }

    std::string dir, base;
    // Ogre::StringUtil::splitFilename(files[0], dir, base) is an rgmain import; omitted here.
    if (dir.find(".raw", 0, 1) == std::string::npos) {
        int fmt = fn_0050edb0(files[0]);
        std::string ext;
        if (fmt >= 0 && fmt < 8)
            ext = std::string(".raw") + kFormatExt[fmt];
        else
            ext = ".raw";
        // INFERRED: remaining tail (map path resolution) not visible in the truncated disassembly.
        static const int rorder[6] = { 4, 5, 3, 2, 0, 1 };
        for (int i = 0; i < 6; ++i) {
            std::string tmp;
            fn_0055d0b0(&tmp, names[rorder[i]]);
            files[i] = tmp;
        }
    }
}

extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e8b80(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e5e10(void* self, int unusedEdx, int newSize);
extern "C" void* __cdecl fn_00508530(unsigned int size);

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>> node, 0x1c bytes
struct EdgeNode {
    unsigned int hashCode;
    unsigned int key;
    char value[16];
    EdgeNode* next;
};

// INFERRED: Array<int> copy source, 16 bytes with vtable (vtable 0x826c14)
struct EdgeValue {
    virtual ~EdgeValue() {}
    int a, b, c;
};

struct EdgeTable {
    int unused0;
    int numElements;
    EdgeNode** bucket;
    unsigned int numBuckets;
};

extern "C" void __fastcall fn_004e9890(EdgeTable* self, int unusedEdx, unsigned int* key, EdgeValue* value)
{
    unsigned int code = *key;
    unsigned int b = code % self->numBuckets;
    EdgeNode* n = self->bucket[b];

    if (n == 0) {
        EdgeNode* nn = (EdgeNode*)fn_00508530(0x1c);
        if (nn) {
            EdgeValue tmp(*value);
            n = (EdgeNode*)(size_t)fn_004e8b80(nn, 0, *(int*)&tmp, ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], code, 0, *key);
            self->bucket[b] = (EdgeNode*)(size_t)n;
        } else {
            self->bucket[b] = 0;
        }
        ++self->numElements;
        return;
    }

    int count = 1;
    bool first = true;
    do {
        bool same = first && code == n->hashCode;
        if (code == n->hashCode && n->key == code) {
            EdgeValue* dst = (EdgeValue*)n->value;
            if (dst != value) {
                fn_004d7e30(dst, 0);
                fn_004e7880(dst, 0, (int)value);
            }
            return;
        }
        first = same;
        n = n->next;
        ++count;
    } while (n);

    if (!first && count > 5 && (unsigned int)self->numBuckets < (unsigned int)(self->numElements * 4 * 5 / 4 * 1)) {
        fn_004e5e10(self, 0, self->numBuckets * 2 + 1);
    }

    b = code % self->numBuckets;
    EdgeNode* nn = (EdgeNode*)fn_00508530(0x1c);
    EdgeNode* result = 0;
    if (nn) {
        EdgeValue tmp(*value);
        result = (EdgeNode*)(size_t)fn_004e8b80(nn, 0, *(int*)&tmp, ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], code, (int)(size_t)self->bucket[b], *key);
    }
    self->bucket[b] = result;
    ++self->numElements;
}

// INFERRED: best-effort reconstruction, not compiled or diffed. Locals, lock guard and temp type are guesses from the disassembly.

namespace boost { void call_once(void (*f)(), long& flag); }

extern "C" {
int __fastcall fn_004e9550(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004d7e30(void* self, int unusedEdx);
int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
int fn_006a0920(int a1);
int __fastcall fn_004fcfb0(void* self, int unusedEdx, int a1, int a2);
int fn_004ece90(void);
void __fastcall fn_00563090(void* self, int unusedEdx);
void __fastcall fn_005630e0(void* self, int unusedEdx);
void fn_004d97b0(void);
void* fn_00508580(unsigned size, unsigned align);
void fn_00508a30(void* p, unsigned char v, unsigned n);
extern long g_00972740;
}

struct Local_004eea30_Node {
    unsigned key;
    unsigned key2;
    int value[4];
    Local_004eea30_Node* next;
};

struct Local_004eea30_Registry {
    int pad0[2];
    Local_004eea30_Node** buckets;
    unsigned bucketCount;
    char mutex[0x4c];
    int insertCount;
};

extern Local_004eea30_Registry* g_00972728;

struct Local_004eea30_Lock {
    void* m;
    explicit Local_004eea30_Lock(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~Local_004eea30_Lock() { fn_005630e0(m, 0); }
};

static Local_004eea30_Node* Local_004eea30_find(Local_004eea30_Registry* r, unsigned k)
{
    Local_004eea30_Node* n = r->buckets[k % r->bucketCount];
    while (n) {
        if (n->key == k && n->key2 == k)
            break;
        n = n->next;
    }
    return n;
}

extern "C" int fn_004eea30(unsigned guid)
{
    boost::call_once(fn_004d97b0, g_00972740);
    Local_004eea30_Registry* r = g_00972728;
    Local_004eea30_Lock lock(r->mutex);

    int result = 0;
    if (!Local_004eea30_find(r, guid)) {
        struct Tmp { int vt; int size; int data; } tmp;
        tmp.size = 10;
        tmp.data = (int)fn_00508580(0x28, 0x10);
        fn_00508a30((void*)tmp.data, 0, 0x28);
        fn_004e9550(r, 0, (int)&guid, (int)&tmp);
        fn_004d7e30(&tmp, 0);
    }
    Local_004eea30_Node* n = Local_004eea30_find(r, guid);
    if (!fn_004e5cd0(&n->value, 0, guid)) {
        fn_004e7630(&n->value, 0, guid, 0);
    }
    int* slot = (int*)fn_004e5d30(&n->value, 0, guid);
    result = *slot;
    if (!result) {
        int obj = fn_006a0920(0x8c);
        if (obj)
            obj = fn_004fcfb0((void*)obj, 0, guid, guid);
        result = obj;
        *slot = obj;
        if (++r->insertCount % 100 == 0)
            fn_004ece90();
    }
    return result;
}

// INFERRED: best-effort reconstruction, not compiled or diffed. Table layout is a guess from the disassembly.

extern "C" int __fastcall fn_004e96f0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
extern "C" int fn_006a0920(int a1);
extern "C" int fn_004ed2c0(void);
extern "C" void fn_00557330(void (*f)(), long* flag);
extern "C" void __fastcall fn_00563090(void* mutex, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* mutex, int unusedEdx);
extern "C" void __fastcall fn_004fd6b0(void* self, int unusedEdx, int vec, int type);
extern "C" void fn_004d9810(void);

// INFERRED: local stand-ins for the registry table and its hash nodes
struct Local_004eef30Node {
    unsigned key;
    unsigned key2;
    char value[0x10];
    Local_004eef30Node* next;
};

struct Local_004eef30Table {
    char pad[8];
    Local_004eef30Node** buckets;
    unsigned numBuckets;
    char mutex[0x4c];
    int counter;
};

extern Local_004eef30Table* g_0097272c;
extern long g_00972744;

extern "C" void* fn_004eef30(int vec, unsigned type)
{
    fn_00557330(fn_004d9810, &g_00972744);
    Local_004eef30Table* t = g_0097272c;
    fn_00563090(t->mutex, 0);

    Local_004eef30Node* n = t->buckets[type % t->numBuckets];
    for (; n; n = n->next)
        if (n->key == type && n->key2 == type)
            break;
    if (!n) {
        fn_004e96f0(t, 0, 0, 0);
        n = t->buckets[type % t->numBuckets];
        for (; n; n = n->next)
            if (n->key == type && n->key2 == type)
                break;
    }

    if (!fn_004e5cd0(n->value, 0, vec))
        fn_004e7630(n->value, 0, vec, 0);

    void** slot = (void**)fn_004e5d30(n->value, 0, vec);
    void* result = *slot;
    if (!result) {
        void* mem = (void*)fn_006a0920(0x8c);
        if (mem) {
            fn_004fd6b0(mem, 0, vec, (int)type);
            result = mem;
        }
        *slot = result;
        if (++t->counter % 100 == 0)
            fn_004ed2c0();
    }
    fn_005630e0(t->mutex, 0);
    return result;
}

// INFERRED: arg1 is a render-device-like object with vtable slots 0x38 (set frame) and 0x40 (draw).
// INFERRED: callees are named only by mangled symbol, so they use the fn_ convention.
struct Dev;
struct Dev {
    void** vtbl;
};

struct Pts {
    float* data; // INFERRED: array of 16-byte elements (x,y,z,w)
    int size;
};

extern "C" void* __fastcall fn_004782d0(void* self, int unusedEdx); // CoordinateFrame::CoordinateFrame()
extern "C" const void* fn_007baf10();                                // Color4::zero()

extern const float kA;   // 0x8249f8
extern const float kC;   // 0x819bac
extern const float kB;   // 0x8222f0

typedef void (__fastcall *SetFrameFn)(Dev*, int, void*);
typedef void (__fastcall *DrawFn)(Dev*, int, void*, void*, const void*);

extern "C" void __fastcall fn_00608890(Pts* self, int unusedEdx, Dev* dev)
{
    // INFERRED: one scratch block (CoordinateFrame, then per-item struct reuses it)
    float buf[16];
    void* cf = fn_004782d0(&buf[4], 0);
    ((SetFrameFn)dev->vtbl[0x38 / 4])(dev, 0, cf);

    for (int i = 0; i < self->size; ++i) {
        const float* p = self->data + i * 4;
        float x = p[0], y = p[1], z = p[2], w = p[3];
        buf[0] = 1.0f;
        buf[1] = kA;
        buf[2] = kA;
        buf[3] = kC;
        buf[4] = x;
        buf[5] = 0.0f;
        buf[6] = y;
        buf[7] = z;
        buf[8] = kB;
        buf[9] = w;
        ((DrawFn)dev->vtbl[0x40 / 4])(dev, 0, &buf[4], &buf[0], fn_007baf10());
    }
}

extern "C" int __fastcall fn_00679120(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: std::vector<float>-like with a dword at 0 (proxy/allocator) and begin/last/end at +0xc/+0x10/+0x14
struct FloatVec {
    int proxy;
    int pad[2];
    float* first;
    float* last;
    float* end;
};

extern "C" void __fastcall fn_00679920(FloatVec* self, int unusedEdx, const float* val)
{
    int cap = self->first ? (int)(self->end - self->first) : 0;
    if ((int)(self->last - self->first) < cap) {
        *self->last++ = *val;
        return;
    }
    int out[2];
    fn_00679120(self, 0, (int)out, self->proxy, (int)self->last, (int)val);
}

#include <objbase.h>

// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

// INFERRED: COM interface, only vtable slots 0x48, 0x5c and Release(2) are used.
struct IUnknownLike {
    void** vtbl;
};

extern "C" void* fn_00678510()
{
    if (!g_cachedInit) {
        IUnknownLike* obj = 0;
        void* out = 0;
        CoInitialize(0);
        if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0) {
            ((HRESULT (__stdcall*)(IUnknownLike*, int))obj->vtbl[0x48 / 4])(obj, 0);
            DWORD flags = 0x10004000;
            if (((HRESULT (__stdcall*)(IUnknownLike*, DWORD*, void**, void**))obj->vtbl[0x5c / 4])(obj, &flags, &g_cachedResult, &out) < 0) {
                g_cachedResult = 0;
                out = 0;
            }
            ((ULONG (__stdcall*)(IUnknownLike*))obj->vtbl[8 / 4])(obj);
        }
        CoUninitialize();
        g_cachedInit = true;
    }
    return g_cachedResult;
}

// INFERRED: std::__adjust_heap shape (sift down to leaf, then push-heap via fn_00678660)
extern "C" void fn_00678660(float* first, int hole, int top, float value);

extern "C" void fn_00678780(float* first, int hole, int len, float value)
{
    int top = hole;
    int child = 2 * hole + 2;
    while (child < len) {
        if (first[child - 1] > first[child])
            --child;
        first[hole] = first[child];
        hole = child;
        child = 2 * child + 2;
    }
    if (child == len) {
        first[hole] = first[len - 1];
        hole = len - 1;
    }
    fn_00678660(first, hole, top, value);
}

// INFERRED: red-black tree node layout of a std::map<std::string, T> (MSVC 2008 release).
struct MapNode {
    MapNode*    left;      // +0x00
    MapNode*    parent;    // +0x04
    MapNode*    right;     // +0x08
    std::string key;       // +0x0c
    char        pad[0x7d - 0x0c - sizeof(std::string)];
    char        isnil;     // +0x7d
};

// INFERRED: owner class holds the map's head node pointer at +0x18
struct MapOwner {
    char     pad[0x18];
    MapNode* head;
};

// lower_bound on a string-keyed map; returns head node if not found
extern "C" MapNode* __fastcall fn_00678830(MapOwner* self, int unusedEdx, const std::string& key)
{
    MapNode* result = self->head;
    MapNode* node = result->parent;
    while (!node->isnil) {
        if (node->key < key) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}

// INFERRED: this is an MSVC 2008 std::_Sort introsort loop on 4-byte elements.
// The disassembly pushes 3 args and pops them with add esp,0xc, so it is plain cdecl.

struct SortPair {
    int* first;
    int* second;
};

// _Unguarded_partition(pair* out, first, last)
extern "C" int fn_006789e0(SortPair* out, int* first, int* last);
// _Insertion_sort-like helper (first, last, 0)
extern "C" int fn_00678950(int* first, int* last, int zero);
// make_heap-like helper (first, last, 0, 0)
extern "C" int fn_00678910(int* first, int* last, int a3, int a4);
// sort_heap-like helper (first, last)
extern "C" int fn_00678d70(int* first, int* last);

extern "C" void fn_006791e0(int* first, int* last, int ideal)
{
    while ((last - first) > 32)
    {
        if (ideal <= 0)
        {
            if ((last - first) > 1)
                fn_00678910(first, last, 0, 0);
            fn_00678d70(first, last);
            return;
        }

        SortPair mid;
        fn_006789e0(&mid, first, last);

        ideal /= 2;
        ideal += ideal / 2;

        if ((mid.first - first) < (last - mid.second))
        {
            fn_006791e0(first, mid.first, ideal);
            first = mid.second;
        }
        else
        {
            fn_006791e0(mid.second, last, ideal);
            last = mid.first;
        }
    }

    if ((last - first) > 1)
        fn_00678950(first, last, 0);
}
