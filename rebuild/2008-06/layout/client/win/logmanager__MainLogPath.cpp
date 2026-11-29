// =============================================================================
// logmanager__MainLogPath.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/logmanager__MainLogPath.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxApp.h"
#include "util/FileSystem.h"
#include <shlwapi.h>

static CString __stdcall logDirectory()
{
    std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
    return directory.c_str();
}

std::string MainLogManager::getLogPath()
{
    CString directory = logDirectory();
    std::string filename("log_");
    filename += logIdentity;
    filename.erase(12, std::string::npos);
    filename.erase(4, 3);
    filename += ".txt";
    const char* text = filename.c_str();
    char* buffer = directory.GetBuffer(CString::StringLength(text) + directory.GetLength() + 1);
    PathAppendA(buffer, text);
    directory.ReleaseBuffer();
    return std::string(static_cast<const char*>(directory));
}
