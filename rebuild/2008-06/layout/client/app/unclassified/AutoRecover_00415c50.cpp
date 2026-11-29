// =============================================================================
// AutoRecover_00415c50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00415c50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <typeinfo>

// INFERRED: minimal boost::any layout (boost 1.34 style); vtable slot 1 = type(), held value at +8 (double alignment)
namespace boost
{
class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
        virtual const std::type_info& type() const = 0;
    };
    template <typename T>
    class holder : public placeholder {
    public:
        virtual const std::type_info& type() const { return typeid(T); }
        T held;
    };

    const std::type_info& type() const { return content ? content->type() : typeid(void); }

    placeholder* content;
};

template <typename T>
T* any_cast(any* operand)
{
    return operand && operand->type() == typeid(T)
        ? &static_cast<any::holder<T>*>(operand->content)->held
        : 0;
}

template double* any_cast<double>(any*);
}
