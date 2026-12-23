// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL /I{headers}/variants/mfc-noinline-pcxstr-len /I{headers}/variants/std-noinline-dialog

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
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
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
		std::for_each(debugSettings.properties_begin(), debugSettings.properties_end(),
		    boost::bind(writeCategory, "Profile", &stream, _1));
		CRenderSettings& renderSettings = CRenderSettings::singleton();
		std::for_each(renderSettings.properties_begin(), renderSettings.properties_end(),
		    boost::bind(writeCategory, "General", &stream, _1));
		stream.flush();
		HttpInlineTwin http(urlText);
		reinterpret_cast<RBX::Http*>(&http)->post(stream, false, response);
	}
	catch (std::exception&)
	{
	}
}
