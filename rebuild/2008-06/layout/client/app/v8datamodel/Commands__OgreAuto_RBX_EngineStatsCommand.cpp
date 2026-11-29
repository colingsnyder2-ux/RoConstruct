// =============================================================================
// Commands__OgreAuto_RBX_EngineStatsCommand.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__OgreAuto_RBX_EngineStatsCommand.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "StandardVerbs.h"

namespace RBX
{
EngineStatsCommand::EngineStatsCommand(RBX::DataModel* dm)
    : Verb(dm ? reinterpret_cast<RBX::VerbContainer*>(reinterpret_cast<char*>(dm) + 0x1c8) : 0,
           std::string("EngineStats")),
      dataModel(dm)
{
}
}
