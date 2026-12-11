// =============================================================================
// InstanceExplorer__InsertDecalAction.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/InstanceExplorer__InsertDecalAction.cpp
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
#include <afxdlgs.h>
#include <fstream>
#include "InsertDecal.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Decal.h"
#include "util/ContentProvider.h"
#include "util/ImageContent.h"
#include "v8datamodel/Workspace.h"

using namespace RBX;
namespace RBX
{
inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);
}

static __declspec(noinline) ContentId registerImageFile(const char* path)
{
    std::ifstream file(path, std::ios::in | std::ios::binary);
    return registerImageContent(file, getMimeType(path));
}

__forceinline const CString& InsertDecal::prepareImage(const CString& path)
{
    if (dataModel) ServiceProvider::create<ContentProvider>(static_cast<const ServiceProvider*>(dataModel));
    return path;
}

void InsertDecal::doIt(IDataState*)
{
    CString filter;
    filter.LoadString(132);
    CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
    if (dialog.DoModal() == IDOK) {
        ContentId content = registerImageFile(prepareImage(dialog.GetPathName()));
        boost::shared_ptr<Decal> instance = createInstance();
        instance->setTexture(content);
        instance->setName(std::string(dialog.GetFileTitle()));
        instance->setParent(getTarget());
        (dataModel ? dataModel->create<Selection>() : 0)->setSelection(instance.get());
        recordCameraHistory(getName().c_str(), workspace.get());
    }
}
