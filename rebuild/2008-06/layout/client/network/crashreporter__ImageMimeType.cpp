// =============================================================================
// crashreporter__ImageMimeType.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/crashreporter__ImageMimeType.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <G3D/GImage.h>
#include "util/ImageContent.h"

namespace RBX
{
const Name& getMimeType(const char* filename)
{
    switch (G3D::GImage::resolveFormat(filename)) {
    case G3D::GImage::JPEG: return Name::declare("image/jpeg", -1);
    case G3D::GImage::BMP: return Name::declare("image/bmp", -1);
    case G3D::GImage::ICO: return Name::declare("image/vnd.microsoft.icon", -1);
    case G3D::GImage::PNG: return Name::declare("image/png", -1);
    default: return Name::getNullName();
    }
}
}
