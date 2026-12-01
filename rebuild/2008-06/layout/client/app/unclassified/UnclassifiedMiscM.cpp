// INFERRED: this is a this-adjustor thunk (this -= 0x20, then tail-jump to the real method).
// INFERRED: the callee's parameter list and return type are unknown, so a minimal signature is used.
// INFERRED: the target must be declared __cdecl to satisfy the ABI check, although the original
// INFERRED: receives the object pointer in ecx.
extern "C" void __fastcall fn_006a0be4(void* self, int unusedEdx);

extern "C" void fn_0075d4f0(char* self)
{
    fn_006a0be4(self - 0x20, 0);
}

#include <afxwin.h>
#include <afxole.h>
#include <new>

// INFERRED: The target is a scalar deleting destructor for a COleDropTarget-derived object.
extern "C" COleDropTarget* __fastcall fn_0075df20(
    COleDropTarget* self, int unusedEdx, unsigned int flags)
{
    self->COleDropTarget::~COleDropTarget();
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

// INFERRED: The class declaration exposes the named destructor.
class CXTPPropertyGridPaintManager
{
public:
    virtual ~CXTPPropertyGridPaintManager();
};

extern "C" CXTPPropertyGridPaintManager* __fastcall fn_0077a3c0(
    CXTPPropertyGridPaintManager* self, int unusedEdx, unsigned int flags)
{
    self->CXTPPropertyGridPaintManager::~CXTPPropertyGridPaintManager();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: 0x6f6b90 is called cdecl (caller pops with "pop ecx"), so it is
// really the statically linked CRT free(), not StripMnemonics as the comment says.
extern "C" void fn_006f6b90(void* p);

namespace G3D {

// INFERRED: minimal local declaration; the real class has more virtual members.
class MemoryManager {
public:
    virtual void free(void* ptr);
};

// Vendor implementation: ::free(ptr).
void MemoryManager::free(void* ptr)
{
    fn_006f6b90(ptr);
}

} // namespace G3D

// INFERRED: the target is unnamed, so it is also exported under the fixed
// fn_<address> convention. It is a thiscall that ignores ecx and pops one
// stack argument, which has the same bytes as a __stdcall with one argument.
extern "C" void __stdcall fn_0077d650(void* ptr)
{
    fn_006f6b90(ptr);
}

// INFERRED: base ctor is CCmdTarget::CCmdTarget (0x7bbfaa); declared as fn_ extern to avoid MFC header dependency.
// Callees take only ecx (original never sets edx before them), so declare them with one fastcall arg.
extern "C" int __fastcall fn_007bbfaa(void* self);
extern "C" int __fastcall fn_00795700(void* self);

struct Fn00795760Obj {
    void* vtable;                 // 0x00
    char pad0[0x1C];              // 0x04..0x1F (CCmdTarget base)
    char sub[0x14];               // 0x20..0x33 (constructed by fn_00795700)
    int field34;                  // 0x34
    int field38;                  // 0x38
};

extern "C" Fn00795760Obj* __fastcall fn_00795760(Fn00795760Obj* self, int unusedEdx)
{
    fn_007bbfaa(self);
    self->vtable = (void*)0x86b7fc;
    fn_00795700(self->sub);
    self->field34 = 0;
    self->field38 = 0;
    return self;
}

// INFERRED: Only the destructor declaration is needed for this call.
class CXTPControls
{
public:
    virtual ~CXTPControls();
};

extern "C" CXTPControls* __fastcall fn_00798f70(CXTPControls* self, int unusedEdx, unsigned int flags)
{
    self->CXTPControls::~CXTPControls();
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: 12-byte theme colour (vtbl/pad, colour, override index); -1 = use colour
struct XTColor {
    DWORD pad;
    COLORREF m_clr;
    COLORREF m_idx;
    operator COLORREF() const { return m_idx == (COLORREF)-1 ? m_clr : m_idx; }
};

// INFERRED: minimal layouts from member offsets in the disassembly
class CXTButton : public CButton {
public:
    BYTE pad1[0x7c - sizeof(CButton)];
    int m_bHover;
    BYTE pad2[0xa0 - 0x80];
    int m_bPressed;
    BYTE GetButtonStyle() const;
};

void __stdcall XTFuncDrawShadedRect(CDC* pDC, CRect& rect);
extern "C" int __fastcall fn_006f7a70(void* self, int unusedEdx, int a1);

class CXTButtonTheme {
public:
    virtual ~CXTButtonTheme();
    BYTE pad0[0x20 - sizeof(void*)];
    XTColor m_crBack;      // 0x20
    XTColor m_c2c, m_c38;  // 0x2c, 0x38
    XTColor m_c44, m_c50, m_c5c, m_c68;
protected:
    virtual int DrawButtonThemeBackground(LPDRAWITEMSTRUCT lpDIS, CXTButton* pButton);
};

typedef DWORD (__thiscall *StateFn)(CXTButton*);

int CXTButtonTheme::DrawButtonThemeBackground(LPDRAWITEMSTRUCT lpDIS, CXTButton* pButton)
{
    CDC* pDC = CDC::FromHandle(lpDIS->hDC);
    CRect rc;
    ::CopyRect(&rc, &lpDIS->rcItem);

    BOOL bFlat = pButton->m_bHover || (lpDIS->itemState & ODS_SELECTED);

    POINT pt;
    // INFERRED: callee is a true thiscall (edx unused); leave edx uninitialised so no xor is emitted
    int unusedEdx;
    fn_006f7a70(&pt, unusedEdx, (int)pButton);

    pDC->FillSolidRect(&rc, m_crBack);

    // INFERRED: the callee at vtable+0x168 returns a state bitmask (bits 1, 2, 0x20)
    DWORD dwState = ((StateFn*)(*(void***)pButton))[0x168 / 4](pButton);

    if (dwState & 0x20) {
        if ((pButton->m_bHover && !::PtInRect(&rc, pt)) || bFlat)
            XTFuncDrawShadedRect(pDC, rc);
    }

    if (dwState & 1) {
        if (pButton->m_bPressed || ::GetCapture() == pButton->m_hWnd || bFlat) {
            XTColor& br = bFlat ? m_c5c : m_c50;
            XTColor& tl = bFlat ? m_c50 : m_c5c;
            pDC->Draw3dRect(&rc, tl, br);
        }
        return 1;
    }

    if (dwState & 2) {
        XTColor& br = bFlat ? m_c5c : m_c50;
        XTColor& tl = bFlat ? m_c50 : m_c5c;
        pDC->Draw3dRect(&rc, tl, br);
        return 1;
    }

    if (pButton->GetButtonStyle() == 1) {
        pDC->Draw3dRect(&rc, m_c68.m_idx == (COLORREF)-1 ? m_c68.m_clr : m_c68.m_idx,
                        m_c68.m_idx == (COLORREF)-1 ? m_c68.m_clr : m_c68.m_idx);
        ::InflateRect(&rc, -1, -1);
    }

    {
        XTColor& br = bFlat ? m_c5c : m_c68;
        XTColor& tl = bFlat ? m_c68 : m_c5c;
        pDC->Draw3dRect(&rc, tl, br);
    }
    ::InflateRect(&rc, -1, -1);

    {
        XTColor& br = bFlat ? m_c44 : m_c50;
        XTColor& tl = bFlat ? m_c50 : m_c44;
        pDC->Draw3dRect(&rc, tl, br);
    }
    return 1;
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
