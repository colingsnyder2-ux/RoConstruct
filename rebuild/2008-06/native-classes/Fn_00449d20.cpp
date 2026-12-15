// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00449d20 hand-written: CRobloxApp::OnAppAbout (ID_APP_ABOUT handler; original map entry at 00816c58)
// roc-sym: ?OnAppAbout@CRobloxApp@@QAEXXZ
#include "CRobloxApp.h"
#include "CAboutRobloxDialog.h"

void CRobloxApp::OnAppAbout()
{
    CAboutRobloxDialog dlg(NULL);
    dlg.DoModal();
}
