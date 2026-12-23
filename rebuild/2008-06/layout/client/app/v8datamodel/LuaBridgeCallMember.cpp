// =============================================================================
// LuaBridgeCallMember.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/LuaBridgeCallMember.cpp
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

#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "script/ThreadRef.h"
#include "util/standardout.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include "gui/Gui.h"
#include "v8datamodel/Stats.h"
#include "security/SecurityContext.h"
#include "G3D/format.h"

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

static void checkWriteAccess(Instance* instance)
{
    if (Security::Context::current().hasPermission(Security::Administrator))
        return;

    if (dynamic_cast<Stats::StatsService*>(instance))
        Security::Context::current().requirePermission(Security::Administrator, "modify a StatsService");

    Instance* root = instance->getParent() ? instance->getParent()->getRootAncestor() : instance;
    DataModel* dataModel = dynamic_cast<DataModel*>(root);
    if (dataModel)
    {
        Instance* guiRoot = dataModel->guiRoot.get();
        if (guiRoot == instance || guiRoot->isAncestorOf(instance))
            Security::Context::current().requirePermission(Security::Administrator, "GuiRoot");

        Instance* guiHooks = dataModel->guiHooks.get();
        if (guiHooks == instance || guiHooks->isAncestorOf(instance))
            Security::Context::current().requirePermission(Security::Administrator, "GuiHooks");
    }
}

int ObjectBridge::callMemberFunction(lua_State* L)
{
    const Reflection::FunctionDescriptor* fd =
        static_cast<const Reflection::FunctionDescriptor*>(lua_touserdata(L, lua_upvalueindex(1)));

    // INFERRED: the 2008 security value is used directly as a Security::Permissions (cmp [fd+0x10], 0 then pushed
    if (fd->security)
        Security::Context::current().requirePermission(static_cast<Security::Permissions>(fd->security), fd->name.c_str());

    boost::shared_ptr<Reflection::DescribedBase> instance;

    if (!getPtr(L, 1, instance) || !instance)
        throw std::runtime_error(G3D::format(
            "Did you forget a semicolon?  The first argument of member function %s must be an Object",
            fd->name.c_str()));

    checkWriteAccess(dynamic_cast<Instance*>(instance.get()));

    if (!fd->isMemberOf(instance.get()))
        throw std::runtime_error(G3D::format(
            "The function %s is not a member of \"%s\"",
            fd->name.c_str(),
            instance->classDescriptor().name.c_str()));

    LuaArguments2008 args(L, 1);
    fd->execute(instance.get(), args);
    return args.pushReturnValue();
}
