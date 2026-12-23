// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: 0049eba0 NetworkServer / 0049ec10 GlobalSettings / 0059c7f0 Part / 005c3a40 Seat / 005d2760 SpawnLocation are
#include "v8datamodel/Workspace.h"
#include "util/Name.h"
#include "reflection/reflection.h"

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C"
{
ClassDescriptor& fn_0049ea10();
ClassDescriptor& fn_0049e9a0();
ClassDescriptor& fn_00585090();

ClassDescriptor& fn_0059c7f0()
{
	static ClassDescriptor d(fn_00585090(), "Part");
	return d;
}

ClassDescriptor& fn_0049eba0()
{
	static ClassDescriptor d(fn_0049ea10(), "NetworkServer");
	return d;
}

ClassDescriptor& fn_0049ec10()
{
	static ClassDescriptor d(fn_0049e9a0(), "GlobalSettings");
	return d;
}

ClassDescriptor& fn_005c3a40()
{
	static ClassDescriptor d(fn_0059c7f0(), "Seat");
	return d;
}

ClassDescriptor& fn_005d2760()
{
	static ClassDescriptor d(fn_0059c7f0(), "SpawnLocation");
	return d;
}

const Name* fn_00406770()
{
	static const Name& n = Name::declare("RenderSettings", -1);
	return &n;
}
}

// The toy object spells this one as a C++ function.
void* func_0042ced0()
{
	static const Name& n = Name::declare("ScriptContext", -1);
	return (void*)&n;
}

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace, void(), 0> desc_zoomToExtents(
	    &Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);
}
