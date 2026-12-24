// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CScriptEditor.h"
#include "script/Script.h"
#include "v8datamodel/DataModel.h"
#include "util/ContentProvider.h"
#include <boost/iostreams/copy.hpp>
#include <algorithm>
#include <memory>
#include <sstream>
#define WM_SCRIPT_RELOAD (WM_USER + 0x65)

namespace RBX
{
	// INFERRED: original copies PropertyChanged inline (see Fn_004649f0.cpp); RBXASSERT in ConstProperty(desc, inst) is empty in release flags.
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}

	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
	    : property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance()))
	{
	}
}

template void RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged, RBX::Instance, RBX::PropertyChanged>::marshal(
    RBX::Instance const*, RBX::PropertyChanged);
