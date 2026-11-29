// =============================================================================
// Sound__AutoRecover_005bd250.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/Sound__AutoRecover_005bd250.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Sound.h"

// INFERRED: the vtable stores come from the compiler. The trailing call through the
// global at 0x973e8c (vtable slot 3, args this+0x14 and &bool) is read here as
// propArchivable.setValue(this, false), following the 2007 analog.
StockSound::StockSound()
{
	propArchivable.setValue(this, false);
}
