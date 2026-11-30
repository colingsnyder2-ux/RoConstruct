// =============================================================================
// WF_range_0049f500_0049f500_0049f500.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/WF_range_0049f500_0049f500_0049f500.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" void* (__cdecl *malloc)(unsigned int);
void __cdecl operator delete(void*);

namespace RBX
{
class Script;
template<class T> class Creatable;
namespace Network
{
class RakPeerInterface;
struct SystemAddress {
    unsigned int address;
    unsigned short port;
};
class Replicator {
    char storage[0x2d68];
public:
    Replicator(SystemAddress, RakPeerInterface*);
    static void* operator new(unsigned int size) { return malloc(size); }
    static void operator delete(void* p) { ::operator delete(p); }
};
}
}

namespace boost
{
template<class T> class shared_ptr {
    T* pointer;
    void* count;
public:
    template<class Y, class D> shared_ptr(Y*, D);
};
}

// NEEDS-DECL: boost::shared_ptr<RBX::Script> sub_0049f500(RBX::Network::SystemAddress, RBX::Network::RakPeerInterface*)
boost::shared_ptr<RBX::Script> sub_0049f500(RBX::Network::SystemAddress addr, RBX::Network::RakPeerInterface* peer)
{
    int tag = 0;
    *reinterpret_cast<volatile char*>(&tag) = 0;
    return boost::shared_ptr<RBX::Script>(
        reinterpret_cast<RBX::Script*>(new RBX::Network::Replicator(addr, peer)), tag);
}
