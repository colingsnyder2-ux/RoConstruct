// =============================================================================
// InstanceExplorer__AnalogConv_0041dd60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/InstanceExplorer__AnalogConv_0041dd60.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "InsertDecal.h"
#include "StandardVerbs.h"
template<class T> struct char_traits;
    template<class T> class allocator;
    template<class T, class Traits, class Alloc>
    class __declspec(dllimport) basic_string {
        char storage[28];

        ~basic_string();
    };
    typedef basic_string<char, char_traits<char>, allocator<char> > string;
 InsertDecal::InsertDecal(RBX::DataModel * value, char const * text)
: RBX::EditSelectionVerb(std::string(text), value)
{
}
