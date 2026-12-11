// =============================================================================
// ContentProvider__ImageContentRegistration.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ImageContentRegistration.cpp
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

#include <windows.h>
#include <atlbase.h>
#include <atlstr.h>
#include <atlpath.h>
#include <atlutil.h>
#include <fstream>
#include <boost/scoped_ptr.hpp>
#include "util/FileSystem.h"
#include "util/ContentProvider.h"
#include "util/ImageContent.h"

namespace RBX
{
static ATL::CPath getLocalCachePath(bool createPath)
{
    ATL::CPath path;
    if (createPath) {
        static std::string cached = FileSystem::getCacheDirectory(true);
        path.m_strPath = cached.c_str();
    } else {
        static std::string cached = FileSystem::getCacheDirectory(false);
        path.m_strPath = cached.c_str();
    }
    return path;
}

// AFX_MANAGE_STATE). INFERRED name after the 2007 OpenRBX ContentProvider::clearFileCache (a free function here, like
void clearFileCache()
{
    ATL::CPath path = getLocalCachePath(false);
    if (path.m_strPath != "") {
        WIN32_FIND_DATA FindFileData;
        HANDLE hFind = FindFirstFile(path.m_strPath + "*.*", &FindFileData);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                    DeleteFile(path.m_strPath + FindFileData.cFileName);
            } while (FindNextFile(hFind, &FindFileData));
        }
    }
}

ContentId registerImageContent(std::istream& content, const Name& mimeType)
{
    ContentId id;
    {
        boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
        hasher->addData(content);
        id = ContentId(hasher->toString(), mimeType);
    }
    ATL::CPath filePath = getLocalCachePath(true);
    filePath.Append(id.c_str());
    if (!filePath.FileExists()) {
        std::ofstream output(filePath, std::ios::binary | std::ios::out);
        content.clear();
        content.seekg(0, std::ios::beg);
        do {
            char buffer[1024];
            content.read(buffer, sizeof(buffer));
            output.write(buffer, content.gcount());
        } while (content.gcount() > 0);
    }
    return id;
}
std::string findHashFile(ContentId contentId)
{
    ATL::CPath cachePath = getLocalCachePath(true);
    ATL::CPath filePath = cachePath;
    filePath.Append(contentId.c_str());
    if (!filePath.FileExists()) return "";
    return std::string(filePath);
}
namespace LDraw2Lua { std::string originalAssetFolder(); }

std::string findAsset(ContentId contentId)
{
    const char* suffix = contentId.c_str();
    suffix += 11;
    typedef std::string (__cdecl *Append)(const std::string&, const char*);
    Append append = &std::operator+<char, std::char_traits<char>, std::allocator<char> >;
    ATL::CPath path(append(LDraw2Lua::originalAssetFolder(), suffix).c_str());
    if (!path.FileExists()) return "";
    return std::string(path);
}
}

template class boost::scoped_ptr<RBX::MD5Hasher>;
