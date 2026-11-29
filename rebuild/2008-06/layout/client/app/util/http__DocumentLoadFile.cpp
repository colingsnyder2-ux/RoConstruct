// =============================================================================
// http__DocumentLoadFile.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/http__DocumentLoadFile.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include "CRobloxDoc.h"
#include "v8datamodel/DataModel.h"
#include "util/ContentProvider.h"

static RBX::ContentProvider* contentProvider(RBX::DataModel* model)
{
    return model ? model->create<RBX::ContentProvider>() : NULL;
}

int CRobloxDoc::loadFile(std::string path)
{
    if (RBX::ContentProvider::isUrl(path.c_str()))
        path = contentProvider(getDataModel().get())->getFile(RBX::ContentId(path.c_str()));
    CString contents;
    {
        CFile file(path.c_str(), CFile::modeRead);
        char buffer[0x1000];
        unsigned count;
        do {
            count = file.Read(buffer, 0xfff);
            buffer[count] = 0;
            contents += buffer;
        } while (count);
    }
    return loadFromString(std::string((const char*)contents));
}
