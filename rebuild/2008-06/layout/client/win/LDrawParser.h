// LDrawParser.h
// Declares LDrawParser.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <string>
#include <ostream>

namespace RBX { namespace LDraw2Lua {
class LDrawParser {
public:
    virtual ~LDrawParser();
    std::string fileName;
    explicit LDrawParser(const char*);
    void parse(std::ostream&);
};
} }
