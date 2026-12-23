// =============================================================================
// bad_any_cast.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/bad_any_cast.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <typeinfo>
#include <exception>

// INFERRED: this is boost::any_cast<T&>(any*) for some held type T (unknown
// from the disassembly; typeid at 0x935398). It throws boost::bad_any_cast.

namespace boost
{

class bad_any_cast : public std::bad_cast {
public:
    bad_any_cast() {}
};

template <class E>
__declspec(noreturn) void throw_exception(const E& e);

class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
        virtual const std::type_info& type() const = 0;
    };

    placeholder* content;
};

}

// INFERRED: held value type (BrickColor-like); layout: vptr then value at +4.
struct HeldType {
    int value;
};

struct HolderT : public boost::any::placeholder {
    const std::type_info& type() const { return typeid(HeldType); }
    HeldType held;
};

extern "C" HeldType* fn_0048b690(boost::any* operand)
{
    HeldType* result = 0;
    if (operand) {
        const std::type_info& t = operand->content
            ? operand->content->type()
            : typeid(void);
        if (t == typeid(HeldType))
            result = &static_cast<HolderT*>(operand->content)->held;
    }

    if (!result) {
        boost::throw_exception(boost::bad_any_cast());
    }

    return result;
}
