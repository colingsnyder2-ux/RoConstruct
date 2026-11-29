// =============================================================================
// texture__AutoRecover_00473350.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/texture__AutoRecover_00473350.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include "G3D/GImage.h"

// INFERRED: vendor G3D::Texture::splitFilenameAtWildCard (static), emitted under the fixed name.
extern "C" void fn_00473350(
    const std::string&  filename,
    std::string&        filenameBeforeWildCard,
    std::string&        filenameAfterWildCard) {

    const std::string DELIMITER = "*";

    int i = (int)filename.rfind(DELIMITER);
    if (i != -1) {
        filenameBeforeWildCard = filename.substr(0, i);
        filenameAfterWildCard  = filename.substr(i + 1, filename.size() - i - DELIMITER.size());
    } else {
        throw G3D::GImage::Error("Cube map filenames must contain \"*\" as a placeholder for up/lf/rt/bk/ft/dn", filename);
    }
}
