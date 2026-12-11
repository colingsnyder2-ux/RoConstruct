// =============================================================================
// BinaryOutput__G3DBinaryOutputLength2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/BinaryOutput__G3DBinaryOutputLength2008.cpp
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

#include "G3D/BinaryOutput.h"
#include <exception>

namespace G3D
{
void BinaryOutput::setLength(int n) {
    n = n - (int)alreadyWritten;
    // INFERRED: original 0050ab9d constructs std::exception with this message.
    if (n < 0)
        throw std::exception("Cannot resize huge files to be shorter.");
    if (n < bufferLen)
        pos = n;
    if (n > bufferLen)
        reserveBytes(n - bufferLen);
}
}
