// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// and stores setae through a register. INFERRED: class/method names for exe 004097c0 (identity registry: placeholder func_004097c0, no owner class).
#include "util/Http.h"
#include <string>
#include <string.h>
#include <windows.h>

static __forceinline bool isVistaOrLater()
{
	OSVERSIONINFOA v;
	memset(&v.dwMajorVersion, 0, 0x90);
	v.dwOSVersionInfoSize = sizeof(v);
	GetVersionExA(&v);
	return v.dwMajorVersion >= 6;
}

struct HttpNegotiation
{
	std::string token;
	std::string negotiate(const char* address, const char* suggestion);
};

std::string HttpNegotiation::negotiate(const char* address, const char* suggestion)
{
	try
	{
		static bool vista = isVistaOrLater();
		if (!vista)
			return std::string("");
		std::string result;
		std::string url(address);
		{
			if (suggestion)
			{
				url += "?suggest=";
				url += suggestion;
			}
			RBX::Http http(url.c_str());
			http.additionalHeaders = "RBXAuthenticationNegotiation:";
			http.additionalHeaders += token;
			http.additionalHeaders += "\r\n";
			http.get(result);
		}
		return result;
	}
	catch (...)
	{
		return std::string("");
	}
}
