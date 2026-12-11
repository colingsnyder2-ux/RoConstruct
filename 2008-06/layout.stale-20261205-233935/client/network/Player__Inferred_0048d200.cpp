// =============================================================================
// Player__Inferred_0048d200.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__Inferred_0048d200.cpp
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

#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"

typedef boost::shared_ptr<RBX::RunService> SA;
typedef boost::shared_ptr<RBX::DataModel> SB;
typedef void (*Fn)(SA, SB, int, int);

template boost::_bi::bind_t<void, Fn, boost::_bi::list_av_4<SA, SB, boost::arg<1>, boost::arg<2> >::type>
boost::bind<void, SA, SB, int, int, SA, SB, boost::arg<1>, boost::arg<2> >(Fn, SA, SB, boost::arg<1>, boost::arg<2>);
