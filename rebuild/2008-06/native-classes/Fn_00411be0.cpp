// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 00411be0 hand-written class unit: the CChatPrompt pieces canonical lacks (IMPLEMENT_DYNCREATE data/RTTI/vtable, ctor, dtor, scalar deleting dtor).
// The message map, handlers and chatPromptText stay in CChatPromptWindow.cpp (already linked). bind 00412800 lives here (original CChatPrompt.cpp TU); Fn_00412800.cpp is the same body as a standalone unit.
#include "../native-headers/CChatPrompt.h"
#include "../native-headers/ChatEnter.h"
#include "../native-headers/v8datamodel/DataModel.h"

IMPLEMENT_DYNCREATE(CChatPrompt, CEditView)

// dedup: CChatPrompt::bind defined in Fn_00412800.obj
CChatPrompt::CChatPrompt() : hostWindow(0), players(0) {}

CChatPrompt::~CChatPrompt()
{
    bind(NULL, NULL);
}
