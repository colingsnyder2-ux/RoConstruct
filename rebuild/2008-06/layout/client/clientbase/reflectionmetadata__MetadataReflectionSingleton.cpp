// =============================================================================
// reflectionmetadata__MetadataReflectionSingleton.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/clientbase/reflectionmetadata__MetadataReflectionSingleton.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include <afxpriv.h>
#include <shlwapi.h>
#include "reflection/Metadata.h"
namespace RBX { namespace Metadata {
boost::shared_ptr<Reflection> Reflection::singleton()
{
    static boost::shared_ptr<Reflection> cached;
    if (!cached) {
        cached = Creatable<Instance>::create<Reflection>();
        CString filename;
        AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
        CString directory((const char*)filename);
        PathRemoveFileSpecA(directory.GetBuffer(directory.GetLength()));
        directory.ReleaseBuffer();
        cached->load((const char*)(directory + "\\ReflectionMetadata.xml"));
    }
    return cached;
}
}}
