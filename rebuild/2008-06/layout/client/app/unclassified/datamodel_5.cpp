// =============================================================================
// AutoRecover_00576f90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00576f90.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "G3D/Array.h"
#include "G3D/Vector4.h"

namespace G3D
{

// INFERRED: header path "G3D/Array.h" and resize(n, shrinkIfNecessary=true) as func_0048a7c0.
template<>
Array<Vector4>& Array<Vector4>::operator=(const Array<Vector4>& other) {
    resize(other.num, true);
    for (int i = 0; i < num; ++i) {
        data[i] = other.data[i];
    }
    return *this;
}

}
