// =============================================================================
// AutoRecover_007ffb50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffb50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: standalone stand-in types. The static's atexit destructor deletes the
// INFERRED: operator delete is throw() as in the MSVC 2008 <new> header, so no EH frame is emitted.
void __cdecl operator delete(void*) throw();

namespace RBX
{
namespace Reflection
{

class PropBase {
public:
    int fields[5]; // INFERRED: pads the layout so the owned pointer lands at +0x18
    PropBase() {}
    virtual ~PropBase() {}
    virtual void anchor();
};

template <class T, int B>
class BoundProp : public PropBase {
public:
    T* owned; // INFERRED: heap-owned member freed in the destructor (operator delete)
    BoundProp() : owned(new T) {}
    virtual ~BoundProp() { delete owned; }
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<int, 1> prop_StarCount;
};

Reflection::BoundProp<int, 1> Sky::prop_StarCount;

} // namespace RBX
