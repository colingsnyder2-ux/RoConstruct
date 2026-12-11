// =============================================================================
// AutoRecover_0049e9a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0049e9a0.cpp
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

// INFERRED: no native headers shown; minimal local declarations below.
namespace RBX
{
class Instance;
extern const char* const sInstance;
namespace Reflection
{
class DescribedBase;
class ClassDescriptor {
public:
    ClassDescriptor(ClassDescriptor& base, const char* name);
    virtual ~ClassDescriptor(); // exe ??1ClassDescriptor@Reflection@RBX@@UAE@XZ is virtual; INFERRED: atexit dtor stub at 0x7fba80
    char data[1];       // INFERRED: real size unknown
};
template <class T, const char* const* Name, class B>
struct Described {
    static ClassDescriptor& classDescriptor();
};
} // namespace Reflection
} // namespace RBX

// INFERRED: 0x40ad80 is the parent Described<> classDescriptor (base class descriptor)
extern "C" RBX::Reflection::ClassDescriptor& fn_0040ad80();

namespace RBX
{
namespace Reflection
{
template <>
ClassDescriptor& Described<Instance, &sInstance, DescribedBase>::classDescriptor()
{
    static ClassDescriptor descriptor(fn_0040ad80(), "ServiceProvider");
    return descriptor;
}
} // namespace Reflection
} // namespace RBX
