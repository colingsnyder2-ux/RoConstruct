// =============================================================================
// AutoRecover_00568ed0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00568ed0.cpp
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

// INFERRED: no native headers were shown, so the minimal class layout below is

namespace RBX
{

extern const char* const sGlobalSettings;
extern const char* const sInstance;

namespace Reflection
{
    class DescribedBase;
    class ClassDescriptor;
}

class Instance;
class GlobalSettings;

// INFERRED: Instance-level base that holds the class descriptor pointer at +0x1c.
class ServiceProvider {
public:
    virtual ~ServiceProvider() {}
    int pad04[3];
    void* iface10;
    void* iface14;
    int pad18;
    const Reflection::ClassDescriptor* descriptor; // +0x1c
};

template<class T, const char* const* Name>
class NonFactoryProduct : public T {
public:
    NonFactoryProduct();
};

template<class T, const char* const* Name>
class Described {
public:
    static const Reflection::ClassDescriptor& classDescriptor();
};

template<class T, class Base, const char* const* Name>
class DescribedNonCreatable : public NonFactoryProduct<Base, Name> {
public:
    DescribedNonCreatable();
};

// INFERRED: the descriptor stored is Described<Instance,&sInstance>::classDescriptor()
template<class T, class Base, const char* const* Name>
DescribedNonCreatable<T, Base, Name>::DescribedNonCreatable()
    : NonFactoryProduct<Base, Name>()
{
    this->descriptor = &Described<Instance, &sInstance>::classDescriptor();
}

// explicit instantiation of the target constructor
template class DescribedNonCreatable<GlobalSettings, ServiceProvider, &sGlobalSettings>;

} // namespace RBX
