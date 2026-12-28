// LDrawEntities.h
// Declares LuaObjectWriter, LDrawCommand, LuaWriter.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/LDrawMapRoot.h"
#include <ostream>
#include <string>
#include <vector>

// Class names from the binary's RTTI: .?AVLuaObjectWriter@LDraw2Lua@RBX@@ (vtable 0081ca00),
// .?AVLDrawCommand@LDraw2Lua@RBX@@ : LuaObjectWriter (0081ca0c), .?AVLuaWriter@LDraw2Lua@RBX@@ (0081cbd4).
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
