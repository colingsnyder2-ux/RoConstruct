// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

extern const RBX::Name* g_00973cd4;

extern "C" void fn_007f2bf0()
{
    g_00973cd4 = &RBX::Name::declare("Parent", 3001);
}

#include <windows.h>
#include <math.h>
#include <afxwin.h>
#include <boost/thread/mutex.hpp>
#include <boost/thread/condition.hpp>
#include <boost/thread/xtime.hpp>

// INFERRED: opaque layouts; only offsets used by the disassembly are modelled.
struct RenderSettingsLike {
    char pad0[0x144];
    float minA;   // 0x144
    float maxA;   // 0x148
    float minB;   // 0x14c
    float maxB;   // 0x150
};

struct ViewIface {   // object at self+0xb0 (vtable only)
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual float getA() = 0;                          // +8
    virtual float getB() = 0;                          // +0xc
    virtual void set(float a, float b, bool f, float c) = 0; // +0x10
};

struct CameraHolder {
    char pad[0x288];
    void* camProvider;    // 0x288 (vtable pointer of embedded iface)
};

struct WorkspaceLike {
    char pad[0x204];
    CameraHolder* holder; // 0x204
};

struct ViewSelf {
    char pad0[0x5c];
    int mode;              // 0x5c
    char pad1[0x70 - 0x60];
    WorkspaceLike* ws;     // 0x70
    void* wsCount;         // 0x74
    char pad2[0x90 - 0x78];
    double pending;        // 0x90
    char pad3[0xb0 - 0x98];
    ViewIface* view;       // 0xb0
};

struct DMLock { char data[8]; };
struct Vec3 { float x, y, z; };

extern CRITICAL_SECTION g_viewCs;       // 0x96df6c
extern const double kPendingIdle;       // 0x8199d0
extern bool g_flag;                     // 0x96de64
extern void* g_ogreRoot;                // 0x97db48

extern "C" void __fastcall fn_00411b40(DMLock* lock, int unusedEdx, void* sp0, void* sp1);
extern "C" RenderSettingsLike& fn_00412d50();
extern "C" void __fastcall fn_005773c0(DMLock* lock, int unusedEdx);

extern "C" void __fastcall fn_0045c890(ViewSelf* self, int unusedEdx)
{
    EnterCriticalSection(&g_viewCs);
    if (self->pending == kPendingIdle) {
        LeaveCriticalSection(&g_viewCs);
        return;
    }
    double dt = self->pending;
    self->pending = kPendingIdle;
    LeaveCriticalSection(&g_viewCs);

    if (self->view && self->ws) {
        DMLock lock;
        fn_00411b40(&lock, 0, self->ws, self->wsCount);

        float a = self->view->getA();
        float b = self->view->getB();
        // INFERRED: scale a/b by dt-dependent factors (constants at 0x819b38..0x819b50)
        if (dt > 0.0) {
            a *= 1.0f; b *= 1.0f;
        }

        RenderSettingsLike& rs = fn_00412d50();
        a = rs.maxA < a ? rs.maxA : a;
        a = rs.minA > a ? rs.minA : a;
        b = rs.maxB < b ? rs.maxB : b;
        b = rs.minB > b ? rs.minB : b;

        if (self->ws->holder) {
            Vec3 d = { 0, 0, 0 };
            float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if ((self->mode == 4 || self->mode == 3) && g_ogreRoot) {
                g_flag = false;
            }
            self->view->set(a, b, g_flag, len);
        }
        fn_005773c0(&lock, 0);
    }
}

// INFERRED: CRobloxWnd's real header was not provided; treat it as an opaque CWnd-derived object.
struct CRobloxWnd;

// INFERRED: the object at this+0xb8 holds a pointer (at +0xc) to an object whose
// vtable slots 3 and 4 return the surface width and height.
struct RbxSurfaceInner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int getWidth();
    virtual int getHeight();
};
struct RbxSurfaceHolder {
    char pad[0xc];
    RbxSurfaceInner* inner;
};

extern "C" void __fastcall fn_0045e6c0(CRobloxWnd* self, int unusedEdx, void* arg); // CRobloxWnd::draw(void*)

static bool g_skipPaintCheck; // 0x96df64

extern "C" bool __fastcall fn_0045e7a0(CRobloxWnd* self, int unusedEdx)
{
    CWnd* wnd = reinterpret_cast<CWnd*>(self);
    RbxSurfaceHolder* holder = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);

    if (!g_skipPaintCheck) {
        bool needInvalidate = false;
        {
            CPaintDC dc(wnd);
            int left = dc.m_ps.rcPaint.left;
            int top = dc.m_ps.rcPaint.top;
            int right = dc.m_ps.rcPaint.right;
            int bottom = dc.m_ps.rcPaint.bottom;

            if (right != 0 || left != 0 || top != 0 || bottom != 0) {
                RbxSurfaceHolder* h = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);
                if ((right - left + 1) < h->inner->getWidth() ||
                    (bottom - top + 1) < h->inner->getHeight())
                {
                    h = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);
                    h->inner->getWidth();
                    h = *reinterpret_cast<RbxSurfaceHolder**>(reinterpret_cast<char*>(self) + 0xb8);
                    h->inner->getHeight();
                    needInvalidate = true;
                }
            }
        }

        if (needInvalidate) {
            CWnd* top = wnd;
            CWnd* p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            while (p) {
                top = p;
                p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            }
            ::InvalidateRgn(top->m_hWnd, NULL, FALSE);
            g_skipPaintCheck = true;
            return false;
        }
    } else {
        g_skipPaintCheck = false;
    }

    fn_0045e6c0(self, 0, (void*)1);
    return true;
}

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

// INFERRED: global holding the declared Name's address at 0x00973ec4
extern const RBX::Name* g_00973ec4;

extern "C" void fn_007f2bd0()
{
    g_00973ec4 = &RBX::Name::declare("Name", 3000);
}

// INFERRED: the target is a bare thunk (single jmp to 0x00455ea0). Its signature is
// unknown, so both functions are declared with no parameters and the call compiles to a tail jump.
extern "C" void fn_00455ea0();

extern "C" void fn_00456400()
{
    fn_00455ea0();
}

// INFERRED: field layout comes from the disassembly offsets; the types are guesses.
// INFERRED: the by-value 8-byte argument has a user-defined copy constructor
// (this forces the sub esp,8 / saved-esp pattern seen in the original).
// INFERRED: the code after the virtual call is a catch(...) funclet, and the listener
// pointer at +0xc is cleared after the try/catch.

struct EightBytes {
    unsigned int a;
    unsigned int b;
    EightBytes() : a(0), b(0) {}
    EightBytes(const EightBytes& o) : a(o.a), b(o.b) {}
};

struct EventDataLike;

struct ListenerTarget {
    // INFERRED: virtual slot 2 (vtable + 8) is thiscall, takes (int, EightBytes by value).
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int arg, EightBytes pair);
};

struct EventDataLike {
    int             field0;
    int             field4;
    int             field8;
    ListenerTarget* listener;   // +0x0c
    EightBytes      pair;       // +0x10, +0x14
};

// MarshaledListener<Instance, DescendantAdded, ...>::remove(EventData*)
extern "C" void __fastcall fn_004574b0(ListenerTarget* self, int unusedEdx, EventDataLike* arg);

extern "C" void __fastcall fn_00464c60(EventDataLike* self, int unusedEdx)
{
    if (self->listener) {
        try {
            fn_004574b0(self->listener, 0, self);
            self->listener->slot2(self->field4, self->pair);
        } catch (...) {
        }
        self->listener = 0;
    }
}
