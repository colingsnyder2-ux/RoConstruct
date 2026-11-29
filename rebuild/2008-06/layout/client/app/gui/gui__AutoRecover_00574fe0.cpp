// =============================================================================
// gui__AutoRecover_00574fe0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/gui/gui__AutoRecover_00574fe0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace RBX
{
class Instance;
namespace Network
{
class Player;
class Client { public: static bool clientIsPresent(const Instance* context, bool testInDatamodel); };
class Server { public: static bool serverIsPresent(const Instance* context, bool testInDatamodel); };
class Players { public: static Player* findLocalPlayer(const Instance* context); };
}
}

using namespace RBX;
using namespace RBX::Network;

// INFERRED: ABI is cdecl with one Instance* arg (arg read at [esp+0x10] after 3 pushes, plain ret)
extern "C" int fn_00574fe0(const Instance* context)
{
    bool client = Client::clientIsPresent(context, true);
    bool server = Server::serverIsPresent(context, true);
    bool hasPlayer = Players::findLocalPlayer(context) != 0;
    if (server)
        return 0;
    if (client)
        return hasPlayer ? 1 : 2;
    return hasPlayer ? 3 : 4;
}
