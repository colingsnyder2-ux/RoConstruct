// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Workspace.h"
#include "util/Object.h"
#include "v8tree/Service.inl"

namespace RBX
{
	template FlagStandService* ServiceProvider::create<FlagStandService>() const;
	template Lighting* ServiceProvider::create<Lighting>() const;

	// INFERRED: Workspace has no default constructor (Workspace(IDataState*)); create<Workspace>() can only find the existing one.
	template<>
	Workspace* ServiceProvider::create<Workspace>() const
	{
		return find<Workspace>();
	}

	template GeometryService* ServiceProvider::find<GeometryService>() const;
	template Lighting* ServiceProvider::find<Lighting>() const;
}
