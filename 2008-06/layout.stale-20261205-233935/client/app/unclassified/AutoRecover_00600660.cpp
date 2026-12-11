// =============================================================================
// AutoRecover_00600660.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00600660.cpp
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

// INFERRED: self-contained minimal boost 1.3x sp_counted_base layout (vtbl dtor/dispose/destroy, use_count +4, weak_count +8) taken from the disassembly.
#include <intrin.h>

class ChatEnter;

namespace boost
{

namespace detail
{
class sp_counted_base {
public:
    virtual ~sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy() { delete this; }

    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (_InterlockedDecrement(&weak_count_) == 0) {
            destroy();
        }
    }

    long use_count_;
    long weak_count_;
};
}

template<class T>
class shared_ptr {
public:
    ~shared_ptr();
    T* px;
    detail::sp_counted_base* pn;
};

template<class T>
shared_ptr<T>::~shared_ptr() {
    if (pn) {
        pn->release();
    }
}

template class shared_ptr<ChatEnter>;

}
