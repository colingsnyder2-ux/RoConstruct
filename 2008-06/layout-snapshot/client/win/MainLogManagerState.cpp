// =============================================================================
// logmanager__MainLogManagerState.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/logmanager__MainLogManagerState.cpp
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

#include <afxwin.h>
namespace RBX { const char* get_thread_name(); }
#include "../../../native-donor-2007/LogManager.h"
#include <atltime.h>
#include <algorithm>
#include <list>

// Set by MainLogManager construction and cleared during its destruction.
MainLogManager* mainLogManager = 0;

namespace {
struct DateCompare
{
    ATL::CFileTime fileTime;

    DateCompare(const WIN32_FIND_DATA& data) : fileTime(data.ftCreationTime) {}

    bool operator()(WIN32_FIND_DATA data) const { return fileTime < ATL::CFileTime(data.ftCreationTime); }
};
}

void MainLogManager::CullLogs(const char* folder, int maxLogs)
{
    ATL::CPath path = GetLogPath();
    path.Append(folder);
    path.AddBackslash();

    std::list<WIN32_FIND_DATA> files;

    WIN32_FIND_DATA FindFileData;
    HANDLE hFind = FindFirstFile(path + "*.*", &FindFileData);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                files.insert(std::find_if(files.begin(), files.end(), DateCompare(FindFileData)), FindFileData);
            }
        } while (FindNextFile(hFind, &FindFileData));
    }

    std::list<WIN32_FIND_DATA>::iterator iter = files.begin();
    for (size_t i = maxLogs; i < files.size(); ++i) {
        DeleteFile(path + iter->cFileName);
        ++iter;
    }
}
