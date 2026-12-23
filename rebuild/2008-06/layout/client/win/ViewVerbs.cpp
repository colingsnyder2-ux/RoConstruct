// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "ViewVerbs.h"
#include "CRobloxView.h"
#include <G3D/System.h>

#define VIEWVERBS_MAINFRAME_HEADER_COMPILES
#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
static CMainFrame* mainFrame() { return static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd); }
#endif

#ifdef VIEWVERBS_OWNS_SHARD_BODIES
void HelpCommand::doIt(RBX::IDataState*)
{
    view->PostMessage(WM_COMMAND, 0x80fd);
}

#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
bool ToggleFullscreenVerb::isChecked() const
{
    return mainFrame()->stateF8;
}
#endif

void ToggleFullscreenVerb::doIt(RBX::IDataState*)
{
    AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80f4);
}
#endif

void LockPlayModeVerb::doIt(RBX::IDataState*)
{
    AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80ff);
}

ToggleIDEModeVerb::ToggleIDEModeVerb(RBX::VerbContainer* c)
    : RBX::Verb(c, std::string("TogglePlayMode")), createdAt(G3D::System::getTick()) {}

#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
bool ToggleIDEModeVerb::isEnabled() const
{
    double now = G3D::System::getTick();
    if (createdAt + 10.0 > now)
        return false;
    return !mainFrame()->state105;
}

bool ToggleIDEModeVerb::isChecked() const
{
    return !mainFrame()->state104;
}
#endif

void ToggleIDEModeVerb::doIt(RBX::IDataState*)
{
    if (isEnabled())
        AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80f5);
}
