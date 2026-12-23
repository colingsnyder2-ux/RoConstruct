// =============================================================================
// ServiceProviderStaticFind.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/ServiceProviderStaticFind.cpp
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

#include "v8tree/Service.h"
#include "v8datamodel/Teams.h"
#include "script/ScriptContext.h"
#include "v8datamodel/UserController.h"
#include "util/ContentProvider.h"
#include "v8datamodel/GeometryService.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/PhysicsService.h"

namespace RBX
{
	template<class Class>
	Class* ServiceProvider::find(const Instance* context)
	{
		for (const Instance* instance = context; instance != NULL; instance = instance->getParent())
		{
			const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance);
			if (provider != NULL)
				return provider->find<Class>();
		}
		return NULL;
	}

	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance != NULL; instance = instance->getParent())
		{
			const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance);
			if (provider != NULL)
				return provider->create<Class>();
		}
		return NULL;
	}

	template Teams* ServiceProvider::find<Teams>(const Instance*);                       // 0049ab50
	template ScriptContext* ServiceProvider::find<ScriptContext>(const Instance*);        // 00586910
	template ControllerService* ServiceProvider::find<ControllerService>(const Instance*); // 005a32e0
	template ContentProvider* ServiceProvider::find<ContentProvider>(const Instance*);
	template GeometryService* ServiceProvider::find<GeometryService>(const Instance*);
	template RunService* ServiceProvider::find<RunService>(const Instance*);
	template Visit* ServiceProvider::find<Visit>(const Instance*);

	template ContentProvider* ServiceProvider::create<ContentProvider>(const Instance*);       // 00465210
	template ControllerService* ServiceProvider::create<ControllerService>(const Instance*);
	template FlagStandService* ServiceProvider::create<FlagStandService>(const Instance*);
	template PhysicsService* ServiceProvider::create<PhysicsService>(const Instance*);
}
