// =============================================================================
// Log__LogLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Log__LogLifetime.cpp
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

#include "util/Log.h"
#include <windows.h>
#include <cstdio>

static void logTimeStamp(std::ofstream& stream, bool includeDate)
{
    char buffer[256];
    SYSTEMTIME now;
    GetLocalTime(&now);
    if (includeDate) {
        sprintf(buffer, "%02u.%02u.%u ", now.wDay, now.wMonth, now.wYear);
        stream << buffer;
    }
    sprintf(buffer, "%02u:%02u:%02u.%03u ", now.wHour, now.wMinute, now.wSecond, now.wMilliseconds);
    stream << buffer;
    stream.flush();
}

RBX::Log::Log(const char* file, const char* label)
    : name(label), worstSeverity(Information), logFile(file), stream(file, 2, 64)
{
    std::ofstream& output = stream;
    logTimeStamp(output, true);
    output << "Log \"" << label << "\"\n";
    output.flush();
}

RBX::Log::~Log()
{
    std::ofstream& output = stream;
    logTimeStamp(output, true);
    output << "End Log\n";
}
