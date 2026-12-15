// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// Q1 batch A (inactive): Creatable<Instance>::create<Network::Players> 00411fd0 (malloc 0x1b0, ctor 0049bdc0),
// and the DataModel default-settings function-local static 00577690 (analog: 0x14-byte struct, atexit dtor 007fd3c0).
#include "Network/Players.h"

using namespace RBX;
template boost::shared_ptr<Network::Players> Creatable<Instance>::create<Network::Players>();

// INFERRED: layout from the asm at 00577690 (+0 +4 +8 pointers zeroed, +0xc active=0, +0xd enabled=1); the self-destroy
// test in the constructor mirrors the server-exact analog src/2008-06/00577690.cpp (it is what yields the EH frame).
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
