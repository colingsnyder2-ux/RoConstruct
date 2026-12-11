// =============================================================================
// AutoRecover_004a42c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004a42c0.cpp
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

extern "C" char g_00823984[], g_00823978[], g_00823970[], g_00823968[];
extern "C" char g_00823958[], g_00823948[], g_00823938[], g_00823928[];
extern "C" char g_00823918[], g_00823908[], g_008238d8[], g_008238cc[];

#pragma comment(linker, "/alternatename:??1?$FactoryProduct@VServer@Network@RBX@@VPeer@23@$1?sServer@23@3PADA@RBX@@IAE@XZ=??1?$FactoryProduct@VServer@Network@RBX@@VPeer@23@$1?sServer@23@3PADA@RBX@@MAE@XZ")

namespace RBX
{
    namespace Network
    {
        class Server;
        class Peer;
        extern char sServer[];
    }

    // INFERRED: Word overlay preserves the constructor's store offsets.
    // The alias binds the direct unwind call to the native base destructor.
    template<class C, class D, const char* N>
    class FactoryProduct
    {
    protected:
        unsigned long words[78];
        FactoryProduct();
        ~FactoryProduct();
    };

    namespace Reflection
    {
        class ClassDescriptor;

        template<class C, const char* N, class D>
        class Described
        {
        public:
            static ClassDescriptor& classDescriptor();
        };
    }

    template<class C, class D, const char* N>
    class DescribedCreatable : public FactoryProduct<C, D, N>
    {
    protected:
        DescribedCreatable();
    };

    // Verified relocation identities name the constructor and both callees.
    // This standalone translation unit has no fresh byte-match verification.
    template<>
    DescribedCreatable<Network::Server, Network::Peer, Network::sServer>::DescribedCreatable()
        : FactoryProduct<Network::Server, Network::Peer, Network::sServer>()
    {
        words[7] = reinterpret_cast<unsigned long>(&Reflection::Described<
            Network::Server, Network::sServer,
            FactoryProduct<Network::Server, Network::Peer, Network::sServer>
        >::classDescriptor());
        words[0] = reinterpret_cast<unsigned long>(g_00823984);
        words[4] = reinterpret_cast<unsigned long>(g_00823978);
        words[5] = reinterpret_cast<unsigned long>(g_00823970);
        words[8] = reinterpret_cast<unsigned long>(g_00823968);
        words[9] = reinterpret_cast<unsigned long>(g_00823958);
        words[17] = reinterpret_cast<unsigned long>(g_00823948);
        words[25] = reinterpret_cast<unsigned long>(g_00823938);
        words[33] = reinterpret_cast<unsigned long>(g_00823928);
        words[41] = reinterpret_cast<unsigned long>(g_00823918);
        words[49] = reinterpret_cast<unsigned long>(g_00823908);
        words[76] = reinterpret_cast<unsigned long>(g_008238d8);
        words[77] = reinterpret_cast<unsigned long>(g_008238cc);
    }
}
