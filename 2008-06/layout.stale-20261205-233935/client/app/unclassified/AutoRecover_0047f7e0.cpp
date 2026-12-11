// =============================================================================
// AutoRecover_0047f7e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0047f7e0.cpp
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

// INFERRED: no native header for RakNet's DataStructures::List was provided,
// so a minimal layout-compatible definition is declared here.
class CommandParserInterface;

namespace DataStructures
{
    template <class list_type>
    class List
    {
    public:
        list_type& operator[](unsigned int position) const;

    private:
        list_type* listArray;
        unsigned int list_size;
        unsigned int allocation_size;
    };

    template <class list_type>
    list_type& List<list_type>::operator[](unsigned int position) const
    {
        return listArray[position];
    }
}

// Explicit instantiation of just this member to emit the symbol.
template CommandParserInterface*& DataStructures::List<CommandParserInterface*>::operator[](unsigned int) const;
