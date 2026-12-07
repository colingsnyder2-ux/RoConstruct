// =============================================================================
// InstanceExplorer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/InstanceExplorer.cpp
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

#include "InsertDecal.h"
#include "StandardVerbs.h"

template<class T> struct char_traits;
    template<class T> class allocator;
    template<class T, class Traits, class Alloc>
    class __declspec(dllimport) basic_string {
        char storage[28];

        ~basic_string();
    };
    typedef basic_string<char, char_traits<char>, allocator<char> > string;
 InsertDecal::InsertDecal(RBX::DataModel * value, char const * text)
: RBX::EditSelectionVerb(std::string(text), value)
{
}

#include "InsertObject.h"
#include <string>

 InsertObject::InsertObject(RBX::DataModel * p)
:RBX::RunStateVerb("Insert Object",p){}

#include <afxwin.h>
#include <afxdlgs.h>
#include <fstream>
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

#include <stdexcept>
#include <G3D/format.h>
#include "CInsertObjectDialog.h"

Instance* InsertObject::target() const {
    Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    size_t count = selected->size();
    if (count == 1) return selected->front().get();
    if (count == 0) return dataModel->getWorkspace();
    return NULL;
}
// INFERRED: vtable slot 2 0041f9a0 = call target(); neg; sbb; neg (bool(target()))
bool InsertObject::isEnabled() const { return target() != NULL; }

void InsertObject::doIt(IDataState*) {
    if (!target()) throw std::runtime_error("InsertObject: Target Instance is NULL");
    boost::shared_ptr<Instance> parent = shared_from(target());
    CInsertObjectDialog dialog(parent, NULL);
    dialog.className = AfxGetApp()->GetProfileString("InsertObject", "ClassName", NULL).GetBuffer();
    if (dialog.DoModal() == IDOK) {
        const char* (CString::*convert)() const = &CString::operator const char*;
        AfxGetApp()->WriteProfileString("InsertObject", "ClassName", (dialog.className.*convert)());
        boost::shared_ptr<Instance> instance = dialog.selected;
        if (!instance) {
            CString error; error.Format(133, dialog.className);
            std::string message((error.*convert)());
            throw std::runtime_error(message);
        }
        if (parent && !parent->canAddChild(instance.get()))
            throw std::runtime_error(G3D::format("%s cannot be a child of %s", instance->getClassNameStr().c_str(), parent->getName().c_str()));
        instance->setParent(parent.get());
        ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel))->setSelection(instance.get());
        recordCameraHistory(getName().c_str(), dataModel);
    }
}
