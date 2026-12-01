// =============================================================================
// AutoRecover_00509cc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00509cc0.cpp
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

#include <string>
#include <stdio.h>
#include <time.h>

// INFERRED: class layout from the constructor: vptr, FILE* at +4,
// std::string at +8, int at +0x24.
struct LogFile
{
    FILE*       file;
    std::string name;
    int         level;

    LogFile(const std::string& fileName, int lvl)
        : file(0), name(), level(0)
    {
        level = lvl;
        name = fileName;
        file = fopen(name.c_str(), "w"); // INFERRED: mode string
        if (file)
        {
            setvbuf(file, 0, _IONBF, 0);
            fprintf(file, "Roblox Log\n"); // INFERRED: header text
            __time64_t t;
            _time64(&t);
            fprintf(file, "%s", _ctime64(&t)); // INFERRED: format
            fflush(file);
        }
    }
    virtual ~LogFile() {}
};

// INFERRED: global singleton pointer at 0x9735d4
static LogFile* g_logFile;

extern "C" LogFile* __fastcall fn_00509cc0(LogFile* self, int unusedEdx, const std::string& fileName, int level)
{
    new (self) LogFile(fileName, level);
    if (!g_logFile)
        g_logFile = self;
    return self;
}
