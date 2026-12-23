// =============================================================================
// CWorkspaceInsert.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/CWorkspaceInsert.cpp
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

#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "util/RunStateOwner.h"
#include <algorithm>
#include <boost/bind.hpp>

void CWorkspace::insert(std::istream& stream, bool tree)
{
    if (dataModel->findFirstChildByClassName("NetworkClient")) return;
    RBX::DataModel::Lock lock(dataModel);
    RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(
        dataModel ? dataModel->getWorkspace() : NULL);
    RBX::Instance* parent = tree && selection->size() == 1
        ? selection->front().get() : (dataModel ? dataModel->getWorkspace() : NULL);
    RBX::InsertMode mode = tree ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW;
    RBX::PromptMode prompts = tree ? RBX::SUPPRESS_PROMPTS : RBX::ALLOW_PROMPTS;
    std::vector<boost::shared_ptr<RBX::Instance> > instances;
    try {
        {
            TextXmlParser parser(stream.rdbuf());
            std::auto_ptr<XmlElement> root(parser.parse());
            SerializerV2 serializer;
            serializer.loadInstances(root.get(), instances);
        }
        (dataModel ? dataModel->getWorkspace() : NULL)->insertInstances(instances, parent, mode, prompts);
        if (runService->getRunState() == RBX::RS_NORMAL)
            selection->setSelection(instances.begin(), instances.end());
    } catch (std::exception&) {
        std::for_each(instances.begin(), instances.end(),
            boost::bind(&RBX::Instance::setParent, _1, static_cast<RBX::Instance*>(NULL)));
        throw;
    }
}
