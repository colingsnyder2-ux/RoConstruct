#include <afxwin.h>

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

#include <exception>
#include <string>

// INFERRED: the third stack argument is an object whose first vtable slot is a
// __thiscall function taking (adjusted this, arg1, arg2).
struct VisitorIface {
    virtual void Visit(void* adjustedThis, int arg1, int arg2) = 0;
};

struct Derived150;

namespace RBX {
    // INFERRED: exe ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ (005693a0): RBX-scope enum; arg 2 is MESSAGE_WARNING.
    enum MessageType { MESSAGE_OUTPUT, MESSAGE_INFO, MESSAGE_WARNING, MESSAGE_ERROR };
    class StandardOut;

    // INFERRED: smart pointer returned by value (8 bytes) with out-of-line dtor
    struct StandardOutPtr {
        StandardOut* p;
        void* cnt;
        ~StandardOutPtr();
        StandardOut* operator->() const { return p; }
    };

    // INFERRED: logging singleton with a variadic (cdecl) print member
    class StandardOut {
    public:
        static StandardOutPtr singleton();
        void print(MessageType type, const char* fmt, ...);
    };
}

extern "C" void __fastcall fn_005545d0(Derived150* self, int unusedEdx, int arg1, int arg2, VisitorIface* visitor)
{
    try {
        void* adjusted = 0;
        if (self)
            adjusted = reinterpret_cast<char*>(self) - 0x150;
        visitor->Visit(adjusted, arg1, arg2);
    }
    catch (std::exception& e) {
        std::string s(e.what());
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "Exception caught in onEvent. %s", s.c_str()); // format string read from exe 0x80b9c4
    }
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

#include <set>

// Boost mutex lock helpers (private members called directly in the original).
extern "C" void __fastcall fn_00594ce0(void* mtx, int unusedEdx); // boost::mutex::do_lock
extern "C" void __fastcall fn_00594d00(void* mtx, int unusedEdx); // boost::mutex::do_unlock

// INFERRED: listener objects with a vtable; slot 1 takes a double.
struct StepListener
{
    virtual void slot0();
    virtual void step(double t);
};

// INFERRED: layout of the owning object; only the touched members are modelled.
struct StepOwner
{
    char pad0[0x280];
    char mutex[8];                       // boost::mutex at +0x280
    std::set<StepListener*> listeners;   // container at +0x288
};

namespace {
struct ScopedLock
{
    void* m;
    explicit ScopedLock(void* mtx) : m(mtx) { fn_00594ce0(m, 0); }
    ~ScopedLock() { fn_00594d00(m, 0); }
};
}

extern "C" void __fastcall fn_005550a0(StepOwner* self, int unusedEdx, double t)
{
    ScopedLock lock(self->mutex);
    for (std::set<StepListener*>::const_iterator it = self->listeners.begin();
         it != self->listeners.end(); ++it)
    {
        (*it)->step(t);
    }
}

// INFERRED: the target is the stock boost 1.34 signal2<void,float,float>::operator().
// Explicit instantiation emits it. The disassembly shows the usual call_notification,
// slot_call_iterator begin/end construction and combiner (last_value<void>) call.
#include <functional>
#include <memory>
#include <boost/function.hpp>
#include <boost/signal.hpp>

typedef boost::function<void (float, float), std::allocator<void> > RbxFloat2Slot;

template class boost::signal2<void, float, float, boost::last_value<void>, int,
                              std::less<int>, RbxFloat2Slot>;
