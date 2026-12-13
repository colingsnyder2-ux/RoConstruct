// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// q2 batch (inactive): Workspace::idle 005a0e30 (thiscall tail thunk onto World member 0x2e4, 0x5e9520) and the
// DataModel run-mode classifier 00574fe0 (mangled ?getRunMode@@YAIPAUDataModel@@@Z).
// INFERRED: Workspace::idle forwards this->member(+0x2e4) as `this` of 0x5e9520 (same evidence as DataModelRecovery_005a0e30.cpp).
struct World5E9520 { void run(); };
struct Workspace { char pad[0x2e4]; World5E9520* member; void idle(); };
void Workspace::idle() { member->run(); }

// 00495e60 / 00495e70 are the NetworkClient / NetworkServer predicates, 0049ac80 Players::findLocalPlayer (CRobloxDoc.cpp note).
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

// PluginInterface::PluginInterface 0049ed30: stores the vtable (0x822d00) and returns this.
// INFERRED: abstract base with one pure virtual; the binary only shows the vptr store.
// class, not struct: the original type descriptor at 009378a8 is .?AVPluginInterface@@ (RakNet PluginInterface.h
// declares `class PluginInterface`); a struct emitted a second .?AU descriptor (datascan conflicting-mapping, 12-13).
class PluginInterface { public: PluginInterface(); virtual void q2_slot0() = 0; };
PluginInterface::PluginInterface() {}

// fn_00471060: cdecl wrapper forwarding its argument to a member function (0x470600) of the global at 0x9336b0.
struct Q2Global9336b0 { void forward(int); };
extern Q2Global9336b0 g_q2_9336b0;
extern "C" void fn_00471060(int a) { g_q2_9336b0.forward(a); }
