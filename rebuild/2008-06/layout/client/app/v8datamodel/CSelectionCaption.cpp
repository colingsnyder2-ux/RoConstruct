// =============================================================================
// CSelectionCaption.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CSelectionCaption.cpp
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

#include "CSelectionCaption.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"

void CSelectionCaption::updateCaption()
{
    if (!m_hWnd)
        return;
    CString caption;
    std::string name;
    if (selection) {
        RBX::DataModel::Lock request(dataModel);
        std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = selection->selection->begin();
        if (it != selection->selection->end()) {
            name = (*it)->getName();
            const RBX::Name* commonClass = &(*it)->getClassName();
            while (++it != selection->selection->end()) {
                if ((*it)->getName() != name) {
                    name = "";
                    if (!commonClass)
                        break;
                }
                if (&(*it)->getClassName() != commonClass) {
                    commonClass = 0;
                    if (name == "")
                        break;
                }
            }
            if (commonClass) {
                if (name != "") {
                    if (selection->selection->size() > 1) {
                        const char* className = commonClass->name.c_str();
                        caption.Format(0xb5, className, name.c_str(), (int)selection->selection->size());
                    } else {
                        const char* className = commonClass->name.c_str();
                        caption.Format(0xb4, className, name.c_str());
                    }
                } else
                    caption.Format(0xb6, commonClass->name.c_str(), (int)selection->selection->size());
            } else
                caption.Format(0xb7, (int)selection->selection->size());
        }
    }
    UpdateCaption(caption, NULL);
}
