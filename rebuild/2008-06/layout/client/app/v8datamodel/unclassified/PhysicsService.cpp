// =============================================================================
// PhysicsService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/PhysicsService.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/World.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
void PhysicsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
    if (Workspace* workspace = ServiceProvider::find<Workspace>(oldProvider)) {
        World* world = workspace->getWorld();
        Notifier<World, AssemblyPhysicsOn>::disconnect(world, this);
        Notifier<World, AssemblyPhysicsOff>::disconnect(world, this);
    }
    if (Workspace* workspace = ServiceProvider::find<Workspace>(newProvider)) {
        World* world = workspace->getWorld();
        Notifier<World, AssemblyPhysicsOn>::connect(world, this);
        Notifier<World, AssemblyPhysicsOff>::connect(world, this);
    }
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Notifier<RBX::World,RBX::AssemblyPhysicsOff>;
template class RBX::Notifier<RBX::World,RBX::AssemblyPhysicsOn>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *> >;
template class std::vector<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *> >;
template class std::vector<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *> >;
