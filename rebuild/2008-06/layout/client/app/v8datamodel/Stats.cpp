// =============================================================================
// Stats.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Stats.cpp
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

#include "stats/Stats.h"
#include "util/Log.h"
#include "util/Profiling.h"
#include <G3D/format.h>
#include <stdarg.h>
#include <stdio.h>
#include "script/Script.h"

namespace RBX
{
	namespace Stats
	{
		Item* Item::createChildItem(const char* name)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<Item>();
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

	}
}

// INFERRED: ctor of DescribedCreatable<Script> derived class with one int member at 0x158; vtable pointers per disassembly.
struct ScriptDerived {
	int pad;
};

extern "C" char g_00839f0c[];
extern "C" char g_00839efc[];
extern "C" char g_00839ef4[];
extern "C" char g_00839eec[];
extern "C" char g_00839edc[];
extern "C" char g_00839ecc[];
extern "C" char g_00839ebc[];
extern "C" char g_00839eac[];
extern "C" char g_00839e9c[];
extern "C" char g_00839e8c[];

// INFERRED: base ctor takes only ecx (original does not set edx), so declare a one-arg __fastcall.
extern "C" void __fastcall fn_005c9ed0(ScriptDerived* self);

extern "C" ScriptDerived* __fastcall fn_005c9f70(ScriptDerived* self, int unusedEdx, int value)
{
	fn_005c9ed0(self);
	*(int*)((char*)self + 0x158) = value;
	*(void**)((char*)self + 0x00) = g_00839f0c;
	*(void**)((char*)self + 0x10) = g_00839efc;
	*(void**)((char*)self + 0x14) = g_00839ef4;
	*(void**)((char*)self + 0x20) = g_00839eec;
	*(void**)((char*)self + 0x24) = g_00839edc;
	*(void**)((char*)self + 0x44) = g_00839ecc;
	*(void**)((char*)self + 0x64) = g_00839ebc;
	*(void**)((char*)self + 0x84) = g_00839eac;
	*(void**)((char*)self + 0xa4) = g_00839e9c;
	*(void**)((char*)self + 0xc4) = g_00839e8c;
	return self;
}

// INFERRED: the header path is a guess, since no class header excerpt was provided.
// INFERRED: the compiler error shows sScript is declared as an array in the header,
// so the template argument is passed as the decayed pointer (sScript), not &sScript.
// INFERRED: the body is empty. The vtable stores, the Described<Instance> classDescriptor call and the
// FactoryProduct base constructor all come from the implicit constructor expansion.
template<>
RBX::DescribedCreatable<RBX::Script, RBX::Instance, RBX::sScript>::DescribedCreatable()
{
}
