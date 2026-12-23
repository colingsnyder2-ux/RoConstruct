// =============================================================================
// SignalDescImpl_fire_StringBool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/SignalDescImpl_fire_StringBool.cpp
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

//    004a0c90). INFERRED: shape = findSig(source) then (*instance)(a, b, c), mirroring SignalDescImpl<2>::fire.
#include "reflection/signal.h"
#include "reflection/property.h"
#include "v8tree/Instance.h"
#include <string>

using namespace RBX;
using namespace RBX::Reflection;

namespace
{
	typedef void Sig3(std::string, int, std::string);
	struct Fire3Access : public TSignalDesc<Sig3>
	{
		void fire3(SignalSource* source, std::string a, int b, std::string c) const
		{
			TSignalInstance* instance = findSig(source);
			if (instance)
				(*instance)(a, b, c);
		}
	};
}

extern "C" void __fastcall fire3_004a0f00(TSignalDesc<Sig3>* self, int unusedEdx, SignalSource* source, std::string a, int b, std::string c)
{
	static_cast<Fire3Access*>(self)->fire3(source, a, b, c);
}

template void SignalDescImpl<2, void(std::string, bool)>::fire(SignalSource*, std::string, bool);
