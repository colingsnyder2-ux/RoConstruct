// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native RBX::ContentProvider::readContent(const char*, std::istream&, unsigned long) 00562a30 (410 B). Body after the donor
// tools/openrbx App/util/ContentProvider.cpp (0x00581... readContent): a ContentId from the id; when hasContent (005624b0) the stream
// skips dataLength bytes, else the bytes are copied into a new file under the local cache (getLocalCachePath(true), file-static
// copy as in ImageContentRegistration.cpp: the call at 00562aeb is the ContentProvider unit's own copy folded by ICF).
#include <windows.h>
#include <atlbase.h>
#include <atlstr.h>
#include <atlpath.h>
#include <atlutil.h>
#include <fstream>
#include <boost/scoped_ptr.hpp>
#include "util/FileSystem.h"
#include "util/ContentProvider.h"

namespace RBX {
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
