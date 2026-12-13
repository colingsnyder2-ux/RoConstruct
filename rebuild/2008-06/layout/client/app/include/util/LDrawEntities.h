// =============================================================================
// LDrawEntities.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/LDrawEntities.h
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

#pragma once
#include "util/LDrawMapRoot.h"
#include <ostream>
#include <string>
#include <vector>

namespace RBX { namespace LDraw2Lua {
class LuaObjectWriter {
public:
    virtual ~LuaObjectWriter();
    virtual bool writeLua(std::ostream&, std::string) const = 0;
};
class LDrawCommand : public LuaObjectWriter {
public:
    LDraw2RobloxMapRoot* output;
    int type, color;
    double values[12];
    std::string name;
    explicit LDrawCommand(LDraw2RobloxMapRoot*);
    virtual ~LDrawCommand() {}
    virtual bool writeLua(std::ostream&, std::string) const;
    void setName(std::string value) { name = value; }
    bool writeShape(std::ostream&, const NativeRobloxPart*) const;
    bool writeColor(std::ostream&) const;
    bool writeTransform(std::ostream&, std::string) const;
    bool writeParent(std::ostream&, std::string) const;
};
class LuaWriter {
public:
    virtual ~LuaWriter();
    std::string name;
    std::vector<LuaObjectWriter*> items;
    explicit LuaWriter(const char*);
    void add(LuaObjectWriter*);
    void writeLua(std::ostream&) const;
};
} }
