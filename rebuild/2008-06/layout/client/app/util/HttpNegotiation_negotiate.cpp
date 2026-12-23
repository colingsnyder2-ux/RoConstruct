// =============================================================================
// HttpNegotiation_negotiate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/HttpNegotiation_negotiate.cpp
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

struct HttpNegotiation {
	std::string token;
	std::string negotiate(const char* address, const char* suggestion);
};

std::string HttpNegotiation::negotiate(const char* address, const char* suggestion)
{
	try {
		static bool vista = isVistaOrLater();
		if (!vista)
			return std::string("");
		std::string result;
		std::string url(address);
		{
			if (suggestion) {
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
	} catch (...) {
		return std::string("");
	}
}
