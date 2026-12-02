// =============================================================================
// ChatMessage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ChatMessage.cpp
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

