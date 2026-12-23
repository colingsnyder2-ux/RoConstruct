// =============================================================================
// CInsertObjectDialogAction.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/CInsertObjectDialogAction.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CInsertObjectDialog.h"
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "v8datamodel/DataModel.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"
#include <boost/bind.hpp>

#include <algorithm>

void CInsertObjectDialog::addClasses(const RBX::Reflection::ClassDescriptor* descriptor)
{
    if (descriptor->name != RBX::Name::declare<RBX::sDataModel>()) {
        RBX::Reflection::Metadata::Class* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor, false);
        AuthoringSettings& settings = AuthoringSettings::singleton();
        bool show = metadata && (!metadata->unknown_131 || settings.showDepricatedObjects)
            && (!metadata->unknown_132 || settings.showPreliminaryObjects) && metadata->unknown_130;
        if (show) {
            boost::shared_ptr<RBX::Instance> instance;
            try {
                instance = RBX::AbstractFactoryProduct<RBX::Instance>::create(descriptor->name);
            } catch (std::exception&) {
            }
            if (instance) {
                bool allowed;
                if (parent)
                    allowed = instance->canSetParent(parent.get());
                else
                    allowed = dynamic_cast<RBX::Service*>(instance.get()) != NULL;
                if (allowed) {
                    instances.push_back(instance);
                    int image = metadata->getImageIndex();
                    const char* label = descriptor->name.c_str();
                    int item = list.InsertItem(LVIF_TEXT | LVIF_IMAGE, 0, label, 0, 0, image, 0);
                    list.SetItem(item, 0, LVIF_PARAM, NULL, 0, 0, 0, reinterpret_cast<LPARAM>(instance.get()));
                    if (descriptor->name.name.compare(className) == 0)
                        list.SetItemState(item, LVIS_SELECTED, LVIS_SELECTED);
                }
            }
        }
    }
    std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
                  boost::bind(&CInsertObjectDialog::addClasses, this, _1));
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::_bi::value<CInsertObjectDialog *>;
template class boost::_mfi::mf1<void,CInsertObjectDialog,RBX::Reflection::ClassDescriptor const *>;
template class boost::shared_ptr<RBX::Metadata::Reflection>;
template class std::_Vector_const_iterator<RBX::Reflection::ClassDescriptor *,std::allocator<RBX::Reflection::ClassDescriptor *> >;
template class std::map<RBX::Name const *,RBX::ICreator const *,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,RBX::ICreator const *> > >;
