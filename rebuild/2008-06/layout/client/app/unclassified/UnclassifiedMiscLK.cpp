// =============================================================================
// AutoRecover_007f90e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f90e0.cpp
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

#include <new>
#include <cstdlib>

// INFERRED: Minimal declarations for the imported string constructor.
namespace std
{
    template<class T> struct char_traits;
    template<class T> class allocator;

    template<class T, class Traits, class Allocator>
    class basic_string {
    public:
        __declspec(dllimport) basic_string(const T*);
    };
}

extern char g_0097dba8;
extern "C" void __cdecl fn_00801570();

extern "C" void __cdecl fn_007f90e0()
{
    new (&g_0097dba8) std::basic_string<char, std::char_traits<char>, std::allocator<char> >("Entity");
    atexit(fn_00801570);
}
