// =============================================================================
// UtilMiscAA.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscAA.cpp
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

// INFERRED: RBX::ContentProvider::sub_00562530 (placeholder name for 00562530 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/NativeContentProvider.h"

void RBX::ContentProvider::sub_00562530(const ContentId& id, boost::function<void(::RBX::RequestResult, std::istream&)> callback)
{
	CachedContent* content = loadContent(id, 1, &callback);
	if (content)
	{
		if (content->data)
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::istringstream(*content->data, std::ios_base::in)));
		}
		else
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::ifstream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary, _SH_DENYNO)));
		}
	}
}

#include <typeinfo>
#include <new>

// INFERRED: heap-stored functor of size 0x28 (boost::function-style manager)
struct ManagerVT {
    void (__cdecl *fn)(void* a, void* b, int op);
};

struct StoredFunctor {
    char pad0[8];
    ManagerVT* mgr;      // +8
    char pad1[8];
    char inner[0x18];    // +0x10 embedded sub-functor storage
};

extern "C" void* fn_006a0920(int size);
extern "C" int fn_0055f6a0(void* dst, void* src);

void __cdecl manage(void const* const* in, void** out, int op)
{
    if (op == 0) {
        void* src = (void*)*in;
        void* p = fn_006a0920(0x28);
        fn_0055f6a0(p, src);
        *out = p;
        return;
    }
    if (op == 1) {
        StoredFunctor* f = (StoredFunctor*)*out;
        if (f->mgr) {
            void (__cdecl *d)(void*, void*, int) = f->mgr->fn;
            void* inner = f->inner;
            if (d)
                d(inner, inner, 1);
            f->mgr = 0;
        }
        ::operator delete(f);
        *out = 0;
        return;
    }
    // INFERRED: type query; original compares against type_info at 0x944430
    if (*(const std::type_info*)*out == typeid(StoredFunctor)) {
        *out = (void*)*in;
    } else {
        *out = 0;
    }
}
