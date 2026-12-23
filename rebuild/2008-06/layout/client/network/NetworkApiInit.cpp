// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: call order and the duplicated Instance descriptor calls follow the disassembly; no original source.
#include "Network/API.h"
#include "Network/NetworkSettings.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8tree/Instance.h"

namespace RBX
{
	namespace Network
	{
		void API::init(const char* v)
		{
			version = v;
			Instance::classDescriptor();
			Instance::classDescriptor();
			Player::classDescriptor();
			Players::classDescriptor();
			Instance::classDescriptor();
			NetworkSettings::classDescriptor();
			NetworkSettings::singleton();
		}
	}
}
