// Opaque per-peer id for script-visible network events (Server IncommingConnection, Replicator Disconnection, Client
// ConnectionAccepted/Failed/Rejected). The 2008 units pass SystemAddress::ToString() ("ip:port") to Lua; a web game must not
// let scripts read a connected player's IP address, so probe_datamodel.py stages those fire() calls through this instead.
// The id is stable per address within the process ("peer-1", "peer-2", ...) so a script can still match a connection to its
// later disconnection.
#include <map>
#include <string>
#include <cstdio>

std::string rbxPeerId(const char* address)
{
	static std::map<std::string, int> ids;
	std::string key(address ? address : "");
	std::map<std::string, int>::iterator it = ids.find(key);
	if (it == ids.end())
		it = ids.insert(std::make_pair(key, (int)ids.size() + 1)).first;
	char buffer[32];
	std::sprintf(buffer, "peer-%d", it->second);
	return buffer;
}
