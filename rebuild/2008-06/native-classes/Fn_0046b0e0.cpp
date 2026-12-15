// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS-
// hand-written 0046b0e0 CWorkspace::cleanup() (MFC header: keeps /D_AFXDLL); body from CWorkspace.cpp
#include <afxwin.h>
#include "../native-headers/CWorkspace.h"
#include "../native-headers/v8datamodel/DataModel.h"
#include "../native-headers/v8datamodel/Selection.h"
#include "../native-headers/v8datamodel/Workspace.h"
#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "security/SecurityContext.h"

// 0046b0e0: detach typed notifier listeners before releasing owners.
void CWorkspace::cleanup() {
    if (dataModel) {
        {
            RBX::DataModel::Lock lock(dataModel);
            RBX::Listener<RBX::Selection, RBX::SelectionChanged>* first = this;
            RBX::Selection* selection = dataModel->find<RBX::Selection>();
            if (selection) selection->RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::removeListener(first);
            RBX::Listener<RBX::Workspace, RBX::DrawChanged>* second = this;
            RBX::Workspace* workspace = dataModel->getWorkspace();
            if (workspace)
                workspace->RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::removeListener(second);
        }
        runService.reset();
        RBX::DataModel::closeDataModel(dataModel, true);
        dataModel.reset();
    }
}

