// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "util/Name.h"
#include "reflection/reflection.h"

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C"
{
ClassDescriptor& fn_0040ad20();
ClassDescriptor& fn_0040ad80();
ClassDescriptor& fn_0045dc70();
ClassDescriptor& fn_00556430();
ClassDescriptor& fn_00585090();
ClassDescriptor& fn_00585100();
ClassDescriptor& fn_005ad200();
ClassDescriptor& fn_005c95e0();
ClassDescriptor& fn_005cd590();

ClassDescriptor& fn_0040ad80()
{
	static ClassDescriptor d(fn_0040ad20(), "Instance");
	return d;
}

ClassDescriptor& fn_0045dc70()
{
	static ClassDescriptor d(fn_0040ad80(), "StatsItem");
	return d;
}

ClassDescriptor& fn_00556430()
{
	static ClassDescriptor d(fn_0040ad80(), "RunService");
	return d;
}

ClassDescriptor& fn_00585090()
{
	static ClassDescriptor d(fn_0040ad80(), "PVInstance");
	return d;
}

ClassDescriptor& fn_00585100()
{
	static ClassDescriptor d(fn_00585090(), "Model");
	return d;
}

ClassDescriptor& fn_005ad200()
{
	static ClassDescriptor d(fn_0040ad80(), "ScriptContext");
	return d;
}

ClassDescriptor& fn_005c95e0()
{
	static ClassDescriptor d(fn_0045dc70(), "ProfilingItem");
	return d;
}

ClassDescriptor& fn_005cd590()
{
	static ClassDescriptor d(fn_0040ad80(), "Camera");
	return d;
}
}
