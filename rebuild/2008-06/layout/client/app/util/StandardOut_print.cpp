// =============================================================================
// StandardOut_print.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/StandardOut_print.cpp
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

#include "leaves2008/StandardOut2008.h"
#include "leaves2008/Log2008.h"
#include <G3D/format.h>
#include <new>

namespace RBX
{
	void StandardOut::print(MessageType type, const char* format, ...)
	{
		va_list argsList;
		va_start(argsList, format);
		std::string message = G3D::vformat(format, argsList);
		va_end(argsList);

		if (Log::current())
		{
			if (type == MESSAGE_ERROR)
				Log::current()->writeEntry(Log::Error, message.c_str());
			else if (type == MESSAGE_WARNING)
				Log::current()->writeEntry(Log::Warning, message.c_str());
			else if (type == MESSAGE_INFO)
				Log::current()->writeEntry(Log::Information, message.c_str());
		}

		if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
		{
			boost::mutex::scoped_lock lock(sync);
			if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
				Notifier<StandardOut, StandardOutMessage>::raise(StandardOutMessage(type, message.c_str()));
		}
	}

}
