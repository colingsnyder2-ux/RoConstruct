// =============================================================================
// LDraw2RobloxMapRoot__LDrawMapOperations.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/LDrawMapOperations.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/LDrawMapRoot.h"
#include <algorithm>
#include <cctype>

int stringCompareNoCase(const std::string&, const std::string&);

namespace RBX { namespace LDraw2Lua {
LDraw2RobloxColorMap::~LDraw2RobloxColorMap() {}
LDraw2RobloxPartMap::~LDraw2RobloxPartMap() {}

LDraw2RobloxColorMap::LDraw2RobloxColorMap(int ldraw, int roblox)
    : ldrawCode(ldraw), robloxCode(roblox) {}

NativeRobloxPart::NativeRobloxPart(int shape, int formFactor, std::string size, std::string offset)
    : shape(shape), formFactor(formFactor), size(size), offset(offset) {}

LDraw2RobloxPartMap::LDraw2RobloxPartMap(std::string name, std::string description, std::string filename, int fidelity)
    : name(name), description(description), filename(filename), fidelity(fidelity) {}

void LDraw2RobloxPartMap::addPart(const NativeRobloxPart& part)
{
    parts.push_back(part);
}

LDraw2RobloxColorMap* LDraw2RobloxMapRoot::findColor(int color)
{
    std::map<int, LDraw2RobloxColorMap*>::iterator it = colors.find(color);
    return it != colors.end() ? it->second : NULL;
}

// dedup: RBX::LDraw2Lua::LDraw2RobloxMapRoot::mapColor defined in client_win_LDraw2RobloxMapRoot.cpp.obj





std::string LDraw2RobloxPartMap::getFilename() const
{
    return filename;
}

LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPart(const std::string& name)
{
    std::map<std::string, LDraw2RobloxPartMap*>::iterator it = parts.find(name);
    return it != parts.end() ? it->second : NULL;
}

LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPartCaseInsensitive(const std::string& name)
{
    std::string lower(name);
    std::transform(lower.begin(), lower.end(), lower.begin(), tolower);
    return findPart(lower);
}

NativeRobloxPart* LDraw2RobloxPartMap::getPart()
{
    return parts.size() > 0 ? &parts.at(0) : NULL;
}

void LDraw2RobloxMapRoot::addPartMap(LDraw2RobloxPartMap* part)
{
    std::string filename = part->getFilename();
    std::transform(filename.begin(), filename.end(), filename.begin(), tolower);
    LDraw2RobloxPartMap* previous = findPart(filename);
    if (previous) delete previous;
    parts[filename] = part;
}
int LDraw2RobloxMapRoot::readFidelity(std::string value)
{
    { bool match; { std::string text("exact"); match = stringCompareNoCase(value, text) == 0; } if (match) return 0; }
    { bool match; { std::string text("close"); match = stringCompareNoCase(value, text) == 0; } if (match) return 1; }
    return 2;
}

int LDraw2RobloxMapRoot::readShape(std::string value)
{
    { bool match; { std::string text("ball"); match = stringCompareNoCase(value, text) == 0; } if (match) return 0; }
    { bool match; { std::string text("block"); match = stringCompareNoCase(value, text) == 0; } if (match) return 1; }
    { bool match; { std::string text("cylinder"); match = stringCompareNoCase(value, text) == 0; } if (match) return 2; }
    return 999;
}

int LDraw2RobloxMapRoot::readFormFactor(std::string value)
{
    { bool match; { std::string text("symmetric"); match = stringCompareNoCase(value, text) == 0; } if (match) return 0; }
    { bool match; { std::string text("brick"); match = stringCompareNoCase(value, text) == 0; } if (match) return 1; }
    return 2;
}
} }

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::LDraw2Lua::NativeRobloxPart> >;
template class std::_String_iterator<char,std::char_traits<char>,std::allocator<char> >;
template class std::_Vector_const_iterator<RBX::LDraw2Lua::NativeRobloxPart,std::allocator<RBX::LDraw2Lua::NativeRobloxPart> >;
template class std::_Vector_iterator<RBX::LDraw2Lua::NativeRobloxPart,std::allocator<RBX::LDraw2Lua::NativeRobloxPart> >;
