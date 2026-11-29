// =============================================================================
// AutoRecover_007ff340.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff340.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: layout modeled locally; the real classes live in Reflection headers.
namespace RBX
{
class TextureId {};
namespace Reflection
{
struct DescriptorBase {
    int a;
    int b;
    int c;
    int d;
    int e;
    DescriptorBase() : a(0), b(0), c(0), d(0), e(0) {}
    virtual ~DescriptorBase() {}
};

template<class T, int N>
struct BoundProp : DescriptorBase {
    char* owned;
    BoundProp() : owned(0) {}
    ~BoundProp() { delete owned; }
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
