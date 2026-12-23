// =============================================================================
// ClearStarterpack.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ClearStarterpack.cpp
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

#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Hopper.h"
#include <stdexcept>

namespace RBX
{

namespace Network
{
class Client { public: static bool clientIsPresent(const Instance*, bool); };
class Server { public: static bool serverIsPresent(const Instance*, bool); };
}

static __declspec(noinline) void checkRunPermissions(Instance* instance)
{
    if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true)) {
        std::string message("Insufficinet permissions");
        throw std::runtime_error(message);
    }
}

bool ClearStarterpack::isEnabled() const
{
    if (dataModel) {
        StarterPackService* starter = ServiceProvider::create<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
        if (starter) return starter->numChildren() > 0;
    }
    return false;
}

void ClearStarterpack::doIt(IDataState*)
{
    checkRunPermissions(dataModel);
    StarterPackService* starter = ServiceProvider::create<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
    if (starter) starter->removeAllChildren();
}

}

namespace RBX
{
ClearStarterpack::ClearStarterpack(RBX::DataModel* dm)
    : Verb(dm, std::string("ClearStarterpack")),
      dataModel(dm)
{
}
}
