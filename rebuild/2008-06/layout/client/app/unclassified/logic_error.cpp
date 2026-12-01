// =============================================================================
// AutoRecover_00409db0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00409db0.cpp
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

#include <exception>

// INFERRED: the original calls the imported MSVCP90 basic_string::c_str rather than inlining it.
// <string> would inline it, so a minimal basic_string with a dllimport c_str is declared here.
// The names and template shape produce the exact mangled import name.
namespace std
{

template<class T> struct char_traits;
template<> struct char_traits<char> {};
template<class T> class allocator;
template<> class allocator<char> {};

template<class C, class T = char_traits<C>, class A = allocator<C> >
class basic_string
{
public:
    __declspec(dllimport) const C* c_str() const;
private:
    // INFERRED: VC9 string layout is 28 bytes (alloc, union buf/ptr, size, reserve).
    char _pad[28];
};

// INFERRED: exception base is 12 bytes (vptr, what pointer, dofree flag), so _Str is at 0xc.
class logic_error : public exception
{
public:
    virtual const char* what() const throw();
private:
    basic_string<char> _Str;
};

const char* logic_error::what() const throw()
{
    return _Str.c_str();
}

}
