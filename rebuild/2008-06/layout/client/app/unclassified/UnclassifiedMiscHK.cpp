// =============================================================================
// AutoRecover_00554ed0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00554ed0.cpp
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

// INFERRED: no headers were provided, so the boost/RBX types are declared locally.
// They are minimal and only match the mangled names and offsets seen in the disassembly.
namespace RBX
{
    double getRealTime();
}

namespace boost
{
    struct xtime {
        long long sec;
        int nsec;
    };
    int xtime_get(xtime* t, int base);

    namespace detail { namespace thread {
        template <class M> class scoped_lock;
    } }

    class mutex {
    public:
        char data[12];
    private:
        template <class M> friend class detail::thread::scoped_lock;
        void do_lock();
        void do_unlock();
    };

    namespace detail { namespace thread {
        template <class M>
        class scoped_lock {
        public:
            explicit scoped_lock(M& m) : m_mutex(m), m_locked(false) {
                m_mutex.do_lock();
                m_locked = true;
            }
            ~scoped_lock() {
                if (m_locked)
                    m_mutex.do_unlock();
            }
        private:
            M& m_mutex;
            bool m_locked;
        };
    } }

    class condition {
    public:
        template <class L>
        bool timed_wait(L& lock, const xtime& xt);
        char data[92];
    };
}

// INFERRED: layout reconstructed from offsets only; the real class is unknown.
struct WaitOwner {
    char pad0[0x1d0];
    double lastWaitTime;                 // +0x1d0
    char pad1[0x240 - 0x1d8];
    boost::mutex mtx;                    // +0x240
    boost::condition cond;               // +0x24c
    int pendingFlag;                     // +0x2a8
};

extern "C" bool __fastcall fn_00554ed0(WaitOwner* self, int unusedEdx)
{
    double start = RBX::getRealTime();

    boost::xtime xt;
    boost::xtime_get(&xt, 1);
    xt.sec += 1;

    bool result = false;
    {
        boost::detail::thread::scoped_lock<boost::mutex> lock(self->mtx);

        if (self->pendingFlag == 0) {
            result = true;
        } else {
            if (self->cond.timed_wait(lock, xt))
                result = true;
        }

        self->lastWaitTime = RBX::getRealTime() - start;
    }
    return result;
}
