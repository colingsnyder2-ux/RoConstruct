// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
namespace RBX { const char* get_thread_name(); }
#include "MainLogManager.h"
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
