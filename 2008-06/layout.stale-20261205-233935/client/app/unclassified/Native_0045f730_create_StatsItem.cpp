// =============================================================================
// Native_0045f730_create_StatsItem.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Native_0045f730_create_StatsItem.cpp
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

#define Empty Empty_0045f730
#define Item Item_0045f730
#define Result Result_0045f730
#define f create_StatsItem_0045f730
extern "C" __declspec(dllimport) void* __cdecl newimp(unsigned int);
#pragma comment(linker, "/alternatename:__imp__newimp=__imp_??2@YAPAXI@Z")

struct Empty
{
    unsigned int value;
};

struct Item
{
    unsigned char storage[0x178];
    Item(const char* name);
    static void* operator new(unsigned int size) { return newimp(size); }
    static void operator delete(void*) {}
};

struct Result
{
    Item* object;
    void* control;

    Result(Item* p, Empty tag);
};

Result f(const char* name)
{
    Empty tag = {0};
    *(volatile unsigned char*)&tag = 0;
    return Result(new Item(name), tag);
}
