// =============================================================================
// AutoRecover_00416870.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_00416000-00417fff.cpp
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

// INFERRED: Virtual inheritance selects the imported vbase destructor.
class Local_00416870_base {};

template<class C, class T = char_traits<C>, class A = allocator<C> >
class basic_stringstream : virtual public Local_00416870_base {
public:
    __declspec(dllimport) ~basic_stringstream();
};
}

// INFERRED: A cdecl argument supplies the object whose stream starts at offset 0xc.
// The disassembly instead receives this pointer in ECX; this definition is not byte-exact.
extern "C" void __fastcall fn_00416870(void* self, int)
{
    reinterpret_cast<std::basic_stringstream<char>*>(
        static_cast<char*>(self) + 0xc)->~basic_stringstream();
}
