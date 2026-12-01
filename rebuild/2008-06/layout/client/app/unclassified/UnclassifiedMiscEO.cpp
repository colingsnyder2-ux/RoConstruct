// =============================================================================
// AutoRecover_0041ad40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0041ad40.cpp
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

#include <new>

// INFERRED: func_006a0920 is called with one argument (push 4 / add esp,4) and behaves like operator new.
extern "C" void* fn_006a0920(unsigned int size);

namespace boost { namespace signals { namespace detail {

struct slot_base {
    struct data_t {
        // INFERRED: heap block of 4 bytes holding a back-pointer to the owning data_t.
        struct Holder {
            void* owner;
            Holder(void* o) : owner(o) {}
            static void* operator new(unsigned int sz) {
                return fn_006a0920(sz);
            }
            static void operator delete(void* p) {
                ::operator delete(p);
            }
        };

        // INFERRED: stand-in for std::vector<const trackable*> bound_objects (0xc..0x14).
        struct Vec {
            void* first;
            void* last;
            void* end;
            Vec() : first(0), last(0), end(0) {}
        };

        Holder* holder;      // 0x00
        int     pad4;        // 0x04
        int     pad8;        // 0x08
        Vec     bound;       // 0x0c
        int     pad18;       // 0x18
        int     f1c;         // 0x1c
        int     f20;         // 0x20
        bool    f24;         // 0x24

        data_t();
    };
};

// INFERRED: the new-expression is evaluated first (member 0), then the remaining members are cleared.
slot_base::data_t::data_t()
    : holder(new Holder(this)), bound(), f1c(0), f20(0), f24(false)
{
}

}}} // namespace boost::signals::detail
