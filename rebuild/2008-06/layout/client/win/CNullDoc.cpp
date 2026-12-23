// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CBrowserDoc.h"

void CNullDoc::OnUpdateDisabledCommand(CCmdUI* command)
{
    command->Enable(FALSE);
}

BEGIN_MESSAGE_MAP(CNullDoc, CDocument)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateDisabledCommand)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateDisabledCommand)
    ON_UPDATE_COMMAND_UI(32950, OnUpdateDisabledCommand)
END_MESSAGE_MAP()
