// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL /I{headers}/variants/mfc-noinline-pcxstr-len /I{headers}/variants/std-noinline-dialog
// =============================================================================
// MachineConfiguration2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/MachineConfiguration.cpp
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

// INFERRED: the exe symbol names (nativeInitializeCallbacks stands in for the real one).
#undef _RELEASEASSERT // 0044bff0 builds each Property without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
#include <afxwin.h>
#include <algorithm>
#include <sstream>
#include <boost/bind.hpp>
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "util/Http.h"
#include "reflection/reflection.h"

CString applicationBaseUrl();

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator&
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

namespace
{
	void writeCategory(const char* category, std::stringstream* stream, const RBX::Reflection::ConstProperty& property)
	{
		if (property.getDescriptor().category == category)
		{
			*stream << property.getDescriptor().name.c_str();
			*stream << ':';
			*stream << property.getStringValue();
			*stream << ';';
		}
	}
}

// INFERRED: in this unit the Http temporary's destructor is inline (0044cda2: additionalHeaders then url destroyed in place,
struct HttpInlineTwin
{
	const std::string url;
	std::string additionalHeaders;
	explicit HttpInlineTwin(const std::string& u) : url(u) {}
};

void nativeInitializeCallbacks()
{
	std::string urlText(applicationBaseUrl() + "/Game/MachineConfiguration.ashx");
	std::string response;
	try
	{
		std::stringstream stream;
		RBX::DebugSettings& debugSettings = RBX::DebugSettings::singleton();
		std::for_each(debugSettings.properties_begin(), debugSettings.properties_end(), boost::bind(writeCategory, "Profile", &stream, _1));
		CRenderSettings& renderSettings = CRenderSettings::singleton();
		std::for_each(
			renderSettings.properties_begin(),
			renderSettings.properties_end(),
			boost::bind(writeCategory, "General", &stream, _1));
		stream.flush();
		HttpInlineTwin http(urlText);
		reinterpret_cast<RBX::Http*>(&http)->post(stream, false, response);
	}
	catch (std::exception&)
	{
	}
}
