// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <windows.h>
#include <atlbase.h>
#include <atlstr.h>
#include <atlpath.h>
#include <atlutil.h>
#include <fstream>
#include <boost/scoped_ptr.hpp>
#include "util/FileSystem.h"
#include "util/ContentProvider.h"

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

ContentId ContentProvider::readContent(const char* id, std::istream& stream, unsigned long dataLength)
{
    ContentId result(id);

    if (hasContent(result)) {
        stream.clear();
        stream.seekg(dataLength, std::ios_base::cur);
    } else {
        ATL::CPath filePath = getLocalCachePath(true);
        filePath.Append(result.c_str());

        std::ofstream content;
        content.open(filePath, std::ios_base::out | std::ios_base::binary);

        for (; dataLength > 0; --dataLength) {
            char data;
            stream.get(data);
            content << data;
        }
    }

    return result;
}
}
