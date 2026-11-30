// =============================================================================
// DHTMLWindow__AutoRecover_004a4830.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__AutoRecover_004a4830.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/Server2008.h"
#include "reflection/reflection.h"
#include <typeinfo>

// INFERRED: mirrors BoundFuncDesc<RBX::Network::Server, void(int), 1>::execute (004a0780 analog);
extern "C" void __fastcall fn_004a4830(
    const char* self,
    int unusedEdx,
    RBX::Reflection::DescribedBase* instance,
    RBX::Reflection::FunctionDescriptor::Arguments& arguments)
{
    typedef void (RBX::Network::Server::*FnSig)(int);
    RBX::Reflection::Value arg1 = *reinterpret_cast<const RBX::Reflection::Value*>(self + 0x40);
    arguments.get(1, arg1);

    RBX::Network::Server* o = dynamic_cast<RBX::Network::Server*>(instance);
    if (!o)
        throw std::bad_cast();

    (o->*(*reinterpret_cast<const FnSig*>(self + 0x38)))(arg1.convert<int>());
}
