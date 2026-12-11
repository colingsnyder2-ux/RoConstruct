// Browser networking/HTTP replacement for raw WinSock/RakNet SocketLayer and WinInet Http.
#include "SocketLayer.h"
#include "RakPeer.h"
#include "ReliabilityLayer.h"
#include "BitStream.h"
#include "G3D/Color3.h"
#include "util/Http.h"
#include "v8datamodel/DataModel.h"
#include <cstring>

// SocketLayer: WebAssembly has no UDP. Each bound socket is one WebSocket to the datagram relay (mp_server.cjs);
// every RakNet datagram travels unchanged as one binary message framed [u16 port][payload]: outbound the destination
// port, inbound the source port. All peers share the relay's single host address 127.0.0.1, so a peer is its port.
// RakPeer, ReliabilityLayer and ProcessNetworkPacket are the real 2008 code; only the socket syscalls live here.
// The relay URL comes from the host page / Node script (Module.rbxMpUrl); without it no socket opens (single player).
#include <emscripten.h>
#include <arpa/inet.h>
#include <algorithm>
#include <vector>

void ProcessNetworkPacket(const unsigned int binaryAddress, const unsigned short port, const char* data, const int length,
                          RakPeer* rakPeer, unsigned connectionSocketIndex);

EM_JS(int, rbx_mp_js_open, (int port), {
	const url = Module.rbxMpUrl;
	if (!url || typeof WebSocket === 'undefined') return -1;
	const mp = Module.rbxMp || (Module.rbxMp = { sockets: [null] });
	if (!port) port = 20000 + Math.floor(Math.random() * 40000);
	const s = { port, queue: [], pending: [], open: false };
	s.ws = new WebSocket(url + (url.includes('?') ? '&' : '?') + 'port=' + port);
	s.ws.binaryType = 'arraybuffer';
	s.ws.onopen = () => { s.open = true; for (const m of s.pending) s.ws.send(m); s.pending = []; };
	// The 2008 network thread (RakPeer.cpp UpdateNetworkLoop) slept in WSAWaitForMultipleEvents on recvEvent
	// (USE_WAIT_FOR_MULTIPLE_EVENTS, RakNetDefines.h), so an arriving datagram ran RunUpdateCycle (and its ack) at once
	// instead of at the next 30 Hz step: wake the pump the same way.
	s.ws.onmessage = (e) => {
		if (!(e.data instanceof ArrayBuffer)) return;
		s.queue.push(new Uint8Array(e.data));
		if (!mp.wake) { mp.wake = true; queueMicrotask(() => { mp.wake = false; Module['_rbx_mp_pump'](); }); }
	};
	s.ws.onclose = () => { s.open = false; };
	mp.sockets.push(s);
	return mp.sockets.length - 1;
});

EM_JS(int, rbx_mp_js_port, (int handle), {
	const s = Module.rbxMp && Module.rbxMp.sockets[handle];
	return s ? s.port : 0;
});

EM_JS(void, rbx_mp_js_send, (int handle, int port, const char* data, int length), {
	const s = Module.rbxMp && Module.rbxMp.sockets[handle];
	if (!s) return;
	const m = new Uint8Array(length + 2);
	m[0] = port & 255; m[1] = (port >> 8) & 255;
	m.set(HEAPU8.subarray(data, data + length), 2);
	if (s.open) s.ws.send(m); else s.pending.push(m);
});

// Pops one datagram into buffer; returns its length (source port in *port), or -1 when none is queued.
EM_JS(int, rbx_mp_js_recv, (int handle, char* buffer, int capacity, int* port), {
	const s = Module.rbxMp && Module.rbxMp.sockets[handle];
	if (!s || !s.queue.length) return -1;
	const m = s.queue.shift();
	const n = Math.min(m.length - 2, capacity);
	HEAP32[port >> 2] = m[0] | (m[1] << 8);
	HEAPU8.set(m.subarray(2, 2 + n), buffer);
	return n;
});

bool SocketLayer::socketLayerStarted = false;
SocketLayer SocketLayer::I;

SocketLayer::SocketLayer() {}
SocketLayer::~SocketLayer() {}

SOCKET SocketLayer::CreateBoundSocket(unsigned short port, bool, const char*) {
	int handle = rbx_mp_js_open(port);
	return handle < 0 ? INVALID_SOCKET : handle;
}
// ponytail: the relay namespace has one host; every name resolves to it. Real DNS only if peers ever leave the relay.
const char* SocketLayer::DomainNameToIP(const char*) { return "127.0.0.1"; }
unsigned short SocketLayer::GetLocalPort(SOCKET s) { return (unsigned short)rbx_mp_js_port(s); }
void SocketLayer::GetMyIP(char ipList[10][16]) {
	if (!ipList) return;
	for (int i = 0; i < 10; ++i) ipList[i][0] = '\0';
	strcpy(ipList[0], "127.0.0.1");
}
// As the native non-blocking RecvFrom: one datagram -> ProcessNetworkPacket, return 1; nothing queued -> SOCKET_ERROR
// with errorCode 0 (EWOULDBLOCK), which ends RunUpdateCycle's read loop.
int SocketLayer::RecvFrom(const SOCKET s, RakPeer* rakPeer, int* errorCode, unsigned connectionSocketIndex) {
	char data[MAXIMUM_MTU_SIZE];
	int port = 0;
	int length = rbx_mp_js_recv(s, data, sizeof(data), &port);
	if (length < 0) {
		*errorCode = 0;
		return SOCKET_ERROR;
	}
	ProcessNetworkPacket(inet_addr("127.0.0.1"), (unsigned short)port, data, length, rakPeer, connectionSocketIndex);
	return 1;
}
int SocketLayer::SendTo(SOCKET s, const char* data, int length, char ip[16], unsigned short port) {
	return SendTo(s, data, length, inet_addr(ip), port);
}
int SocketLayer::SendTo(SOCKET s, const char* data, int length, unsigned int, unsigned short port) {
	if (s == INVALID_SOCKET) return SOCKET_ERROR;
	rbx_mp_js_send(s, port, data, length);
	return 0;
}
int SocketLayer::SendToTTL1(SOCKET s, const char* data, int length, char ip[16], unsigned short port) {
	return SendTo(s, data, length, ip, port);
}

// RakPeer::Startup registers instead of starting UpdateNetworkLoop's thread (probe_datamodel.py staging patch of
// RakPeerLifecycle2008.cpp); the frame loop then runs each peer's RunUpdateCycle here.
struct RbxMpPeer { RakPeer* peer; void (*update)(RakPeer*); };
static std::vector<RbxMpPeer> rbxMpPeers;
void rbx_mp_register_peer(RakPeer* peer, void (*update)(RakPeer*)) { rbxMpPeers.push_back(RbxMpPeer{peer, update}); }
void rbx_mp_unregister_peer(RakPeer* peer) {
	rbxMpPeers.erase(std::remove_if(rbxMpPeers.begin(), rbxMpPeers.end(),
	                                [peer](const RbxMpPeer& p) { return p.peer == peer; }), rbxMpPeers.end());
}
extern "C" EMSCRIPTEN_KEEPALIVE void rbx_mp_pump() {
	std::vector<RbxMpPeer> peers = rbxMpPeers;   // RunUpdateCycle may Shutdown (unregister) a peer
	for (size_t i = 0; i < peers.size(); ++i)
		peers[i].update(peers[i].peer);
}

int SystemAddressAndIndexComp(const SystemAddress& key, const SystemAddressAndIndex& data) {
	if (key < data.systemAddress) return -1;
	if (key > data.systemAddress) return 1;
	return 0;
}

// Vendor RakNet 3.0 bodies (RakPeer.cpp 1506; ReliabilityLayer.cpp 1488 = 2008 007a18d0 `mov [ecx+0x28], arg / ret 4`).
int RakPeer::GetIndexFromSystemAddress(const SystemAddress systemAddress) { return GetIndexFromSystemAddress(systemAddress, false); }
void ReliabilityLayer::SetSplitMessageProgressInterval(int interval) { splitMessageProgressInterval = interval; }

namespace RBX {
void Http::httpRequest(bool, std::istream&, bool, const char*, std::string& response) {
	// shortcut: offline browser HTTP stub; upgrade to Emscripten fetch/bridge when web asset loading is wired.
	response.clear();
}

void Http::httpRequestAlternate(bool, std::istream&, bool, const char*, std::string& response) {
	response.clear();
}

std::string DataModel::doHttpGet(std::string) {
	return std::string();
}

namespace Network {
RakNet::BitStream& operator<<(RakNet::BitStream& bs, const G3D::Color3& c) {
	bs.Write(c.r);
	bs.Write(c.g);
	bs.Write(c.b);
	return bs;
}
// Read half of the operator<< above (deserialize<Color3>, NetworkSerializeTemplates2008.cpp). No named 2008 symbol
// exists for either (inlined); r, g, b floats in write order.
RakNet::BitStream& operator>>(RakNet::BitStream& bs, G3D::Color3& c) {
	bs.Read(c.r);
	bs.Read(c.g);
	bs.Read(c.b);
	return bs;
}
} // namespace Network
} // namespace RBX
