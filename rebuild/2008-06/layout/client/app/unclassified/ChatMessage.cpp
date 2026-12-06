// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include <RakPeer.h>
#include <PluginInterface.h>
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8tree/PropertyChanged.h"
#include "security/SecurityContext.h"
#include "v8datamodel/Teams.h"
using namespace RBX;
using namespace RBX::Network;

template<class Class>
class PluginInterfaceAdapter : public PluginInterface
{
private:
	Class* c;
protected:
	PluginInterfaceAdapter(Class* c)
		: PluginInterface(),
		  c(c)
	{
	}
public:
	virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet);
};

namespace RBX
{
namespace Network
{
		// Players ctor 0049bdc0 allocates 8 bytes; owner pointer is at +4 and adapter OnReceive is vtable slot 5.
		class Players::Plugin : public PluginInterfaceAdapter<Players>
		{
		public:
			Plugin(Players* players)
				: PluginInterfaceAdapter<Players>(players)
			{
			}
		};

}
void makeGuidString(std::string& result);

namespace Network
{
ChatMessage::ChatMessage(const char* message, boost::shared_ptr<Player> source)
			: message(message),
			  source(source)
		{
			makeGuidString(time);
		}

}
}
// 00496ff0 (registry placeholder func_00496ff0): std::list<ChatMessage>::_Incsize (max_size 0x38e38e3 = ~0u / 0x48,
// "list<T> too long"); its only caller is the chatHistory push 0049d630 (Players::addChatMessage, not built here).
template void std::list<RBX::Network::ChatMessage>::_Incsize(std::list<RBX::Network::ChatMessage>::size_type);

