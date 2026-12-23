// =============================================================================
// RotateAxisCommand.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/RotateAxisCommand.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
#include "tool/MegaDragger.h"
#include <stdexcept>

namespace RBX {
inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);
namespace Network {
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

void RotateAxisCommand::rotateAboutAxis(const G3D::Matrix3& axis, const std::vector<PVInstance*>& items)
{
    if (!items.empty()) {
        MegaDragger dragger(NULL, items, workspace.get());
        dragger.startDragging();
        dragger.safeRotate(axis);
        dragger.finishDragging();
        workspace->raiseDrawChanged();
    }
}

}

namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);
	namespace Network
	{
	}
	void RotateAxisCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected = ServiceProvider::create<FilteredSelection<PVInstance> >(
			static_cast<const ServiceProvider*>(dataModel));
		rotateAboutAxis(getRotationAxis(), selected->items());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))->playSound(CLICK_SOUND);
		workspace->raiseDrawChanged();
		recordCameraHistory(getName().c_str(), dataModel);
		state->setDirty(true);
	}
}
