// =============================================================================
// PluginInterface_ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/raknet30/source/PluginInterface_ctor.cpp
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

// INFERRED: Workspace::idle forwards this->member(+0x2e4) as `this` of 0x5e9520 (same evidence as DataModelRecovery_005a0e30.cpp).
struct World5E9520 { void run(); };
struct Workspace { char pad[0x2e4]; World5E9520* member; void idle(); };
void Workspace::idle() { member->run(); }

struct DataModel;
bool __cdecl q2_isNetworkClient(DataModel*, int);
bool __cdecl q2_isNetworkServer(DataModel*, int);
void* __cdecl q2_findLocalPlayer(DataModel*);
unsigned int getRunMode(DataModel* dm)
{
	bool v1 = q2_isNetworkClient(dm, 1);
	bool v2 = q2_isNetworkServer(dm, 1);
	bool v4 = q2_findLocalPlayer(dm) != 0;
	if (v2)
		return 0;
	if (v1)
		return v4 ? 1 : 2;
	return v4 ? 3 : 4;
}

// INFERRED: abstract base with one pure virtual; the binary only shows the vptr store.
class PluginInterface { public: PluginInterface(); virtual void q2_slot0() = 0; };
PluginInterface::PluginInterface() {}

// fn_00471060: cdecl wrapper forwarding its argument to a member function (0x470600) of the global at 0x9336b0.
struct Q2Global9336b0 { void forward(int); };
extern Q2Global9336b0 g_q2_9336b0;
extern "C" void fn_00471060(int a) { g_q2_9336b0.forward(a); }
