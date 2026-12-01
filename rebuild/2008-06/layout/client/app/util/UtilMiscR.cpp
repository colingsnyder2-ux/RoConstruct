// =============================================================================
// ContentProvider__ContentProviderReadContent.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderReadContent.cpp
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
