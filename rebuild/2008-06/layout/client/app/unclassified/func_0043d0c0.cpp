// =============================================================================
// AutoRecover_0043d0c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_0043c000-0043dfff.cpp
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
    __declspec(dllimport) ~basic_string();
};
}

// INFERRED: A cdecl argument requires a stack load; the target instead uses ECX directly.
extern "C" void __fastcall fn_0043d0c0(char* self, int)
{
    reinterpret_cast<std::basic_string<char>*>(self + 12)->~basic_string();
}
