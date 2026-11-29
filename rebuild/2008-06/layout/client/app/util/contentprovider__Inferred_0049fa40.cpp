// =============================================================================
// contentprovider__Inferred_0049fa40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/contentprovider__Inferred_0049fa40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_0049fa40 (placeholder name for 0049fa40 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <boost/any.hpp>
#include "util/Name.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"

namespace RBX
{
	struct SignalArgsReceiver
	{
		virtual ~SignalArgsReceiver();
		virtual void raise(const std::vector<boost::any>& arguments);
	};

	struct SignalArgsOwner
	{
		SignalArgsReceiver* receiver;
	};

	void __fastcall sub_0049fa40(SignalArgsOwner* self, int /*edx*/, std::string a, int b, std::string c)
	{
		std::vector<boost::any> arguments(3);
		arguments[0] = a;
		arguments[1] = b;
		arguments[2] = c;
		self->receiver->raise(arguments);
	}
}
