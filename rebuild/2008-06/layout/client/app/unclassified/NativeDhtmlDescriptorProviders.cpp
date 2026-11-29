// =============================================================================
// NativeDhtmlDescriptorProviders.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NativeDhtmlDescriptorProviders.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Isolated descriptor providers used by CRobloxApp startup aliases.
#include "AppLeaves2008/DHTMLWindow2008.h"

template class RBX::Reflection::Described<DHTMLWindow, sDHTMLWindow,
	RBX::NonFactoryProduct<RBX::Instance, sDHTMLWindow> >;
template class RBX::Reflection::Described<DHTMLWindowService, sDHTMLWindowService,
	RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService> >;
