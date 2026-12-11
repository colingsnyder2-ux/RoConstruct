// =============================================================================
// datamodel__Q1Easy_A.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/datamodel__Q1Easy_A.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/Players.h"

using namespace RBX;
template boost::shared_ptr<Network::Players> Creatable<Instance>::create<Network::Players>();

// INFERRED: layout from the asm at 00577690 (+0 +4 +8 pointers zeroed, +0xc active=0, +0xd enabled=1); the self-destroy
struct DefaultSettingsRecord
{
	void* first;
	void* second;
	void* third;
	bool active;
	bool enabled;
	DefaultSettingsRecord();
	~DefaultSettingsRecord();
};

__forceinline DefaultSettingsRecord::DefaultSettingsRecord()
{
	second = 0;
	third = 0;
	first = 0;
	active = false;
	enabled = true;
	if (second)
		this->~DefaultSettingsRecord();
}

const DefaultSettingsRecord& defaultSettingsRecord()
{
	static DefaultSettingsRecord instance;
	return instance;
}
