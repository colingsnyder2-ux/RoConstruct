// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include <shlwapi.h>
#include <atlpath.h>
#include <direct.h>
#include <string>

std::string archiveFile(const char* file, std::string folder)
{
    ATL::CPath destination(file);
    destination.RemoveFileSpec();
    destination.Append(folder.c_str());
    if (!destination.FileExists())
        _mkdir(destination);
    ATL::CPath filename(file);
    filename.StripPath();
    destination.Append(filename);
    if (!MoveFileA(file, destination))
        DeleteFileA(file);
    return std::string(destination);
}
