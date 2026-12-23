// =============================================================================
// Network_ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Network_ctor.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/TimerService.h"
#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "security/SecurityContext.h"
#include "reflection/signal.h"
#include <G3D/System.h>
#include <G3D/Vector2.h>
using namespace RBX;
using namespace RBX::Network;

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,RBX::Network::Player>,boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Network::Player> > > > FnBind;
template boost::function0<void, std::allocator<boost::function_base> >::function0(
	FnBind,
	boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<FnBind>::value)>::value), int>::type);
