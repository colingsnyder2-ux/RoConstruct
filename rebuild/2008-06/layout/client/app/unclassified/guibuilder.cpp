// =============================================================================
// AutoRecover_00409dc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00409dc0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <exception>
#include <string>

namespace RBX
{
namespace RenderNew
{

// INFERRED: the layout comes from the disassembly. std::exception occupies
// offsets 0..0xb and a std::string sits at +0xc. The vector deleting
// destructor is compiler-generated from this class's virtual destructor.
class BadConversion : public std::exception
{
public:
    std::string message;

    explicit BadConversion(const std::string& m) : std::exception(), message(m) {}
    virtual ~BadConversion() {}
};

// INFERRED: a helper that instantiates the class so the vtable and the
// vector deleting destructor are emitted in this translation unit.
BadConversion* makeBadConversion(const std::string& m)
{
    return new BadConversion(m);
}

} // namespace RenderNew
} // namespace RBX
