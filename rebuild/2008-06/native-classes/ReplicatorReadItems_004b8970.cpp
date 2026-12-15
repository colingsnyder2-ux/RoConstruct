// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Replicator::readItems 004b8970 (inactive; INFERRED name). Shape from the mined analog of the
// donor Replicator receive loop: impersonate the Replicator identity (6), then read a 2-bit item type (an out-of-range value
// 0 or >3 reads a full 32-bit type), dispatch (1 readInstanceDelete, 2 readInstanceNew, 3 readChangedProperty, 4 readMarker,
// 0 ends the loop) and remember the last type in counter0 (+0x2d5c).
#include "Network/Replicator2008.h"
#include "security/SecurityContext.h"
#include "BitStream.h"

namespace RBX
{
	namespace Network
	{
		void Replicator::readItems(RakNet::BitStream& stream)
		{
			Security::Impersonator impersonate(Security::Replicator);

			bool done = false;
			do
			{
				int value = 0;
				stream.ReadBits((unsigned char*)&value, 2, true);
				if (value < 1 || value > 3)
					stream.ReadBits((unsigned char*)&value, 32, true);

				switch (value)
				{
				case 1: readInstanceDelete(stream); break;
				case 2: readInstanceNew(stream); break;
				case 3: readChangedProperty(stream); break;
				case 4: readMarker(stream); break;
				case 0: done = true; break;
				}
				counter0 = value;
			} while (!done);
		}
	}
}
