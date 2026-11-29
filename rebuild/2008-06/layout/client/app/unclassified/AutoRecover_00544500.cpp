// =============================================================================
// AutoRecover_00544500.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00544500.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

namespace std
{
struct _Iterator_base_aux {
    bool _Same_container(const _Iterator_base_aux&) const;
};
}

// INFERRED: callee takes no stack args (none pushed); returns bool in al (iterator has-container check)
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: checked vector iterator operator-: layout { proxy, ptr }
struct VecIter {
    int proxy;
    int* ptr;
};

extern "C" int __fastcall fn_00544500(VecIter* self, int unusedEdx, VecIter* other)
{
    if (!fn_00402410(self, 0) ||
        !reinterpret_cast<std::_Iterator_base_aux*>(self)->_Same_container(
            *reinterpret_cast<std::_Iterator_base_aux*>(other))) {
        _invalid_parameter_noinfo();
    }
    do {
    } while (0);
    return (int)(self->ptr - other->ptr);
}
