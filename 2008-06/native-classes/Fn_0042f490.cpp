// native-flags: /Gy /O2 /GS- /EHsc /MD /arch:SSE2 /D_AFXDLL /D_XTP_STATICLINK /D_DLL /D_LIB /I{headers}/../native-classes/vendor/_patched/xtp-11.2.2-lib-imports /I{libs}/xtp-11.2.2 /I{libs}/xtp-11.2.2/Source /I{libs}/mfc-9.0/atlmfc/include
// 0042f490 void __cdecl InitializeAllIcons(class CXTPImageManager *) as its own unit (hand-written, from from CMainFrameIcons.cpp), no afx prelude; body identical to the source unit. // PARKED: 20.00; original calls static SetIcon via custom regs (esi=size, edi=name), needs SetIcon defined in same TU (extra non-COMDAT def fails thr5)
#include "Common/XTPDLLExports.h"
#include <afxwin.h>
#include "AppLeaves2008/RBXImage2008.h"
#include <XTToolkitPro.h>
#include <cstring>
#include <algorithm>
#undef FreeResource

void SetIcon(CXTPImageManager* imageManager, UINT id, LPCSTR name, int size);  // 0042f290, file-local helper defined in CMainFrameIcons.cpp (extern here: callee only)
void InitializeIcons(CXTPImageManager* imageManager);  // 0042f380

void __cdecl InitializeAllIcons(CXTPImageManager* manager)
{
    InitializeIcons(manager);

    manager->RemoveIcon(0xE100);
    SetIcon(manager, 0xE100, "new_document", 16);
    SetIcon(manager, 0xE100, "new_document", 32);

    manager->RemoveIcon(0xE101);
    SetIcon(manager, 0xE101, "open_document", 16);
    SetIcon(manager, 0xE101, "open_document", 32);

    manager->RemoveIcon(0xE103);
    SetIcon(manager, 0xE103, "save", 16);
    SetIcon(manager, 0xE103, "save", 32);

    manager->RemoveIcon(0xE12B);
    SetIcon(manager, 0xE12B, "undo", 16);
    SetIcon(manager, 0xE12B, "undo", 32);

    manager->RemoveIcon(0xE12C);
    SetIcon(manager, 0xE12C, "redo", 16);
    SetIcon(manager, 0xE12C, "redo", 32);

    manager->RemoveIcon(0xE120);
    SetIcon(manager, 0xE120, "delete_x", 16);
    SetIcon(manager, 0xE120, "delete_x", 32);

    manager->RemoveIcon(0xE122);
    SetIcon(manager, 0xE122, "copy_clipboard", 16);
    SetIcon(manager, 0xE122, "copy_clipboard", 32);

    manager->RemoveIcon(0xE123);
    SetIcon(manager, 0xE123, "cut_clipboard", 16);
    SetIcon(manager, 0xE123, "cut_clipboard", 32);

    manager->RemoveIcon(0xE125);
    SetIcon(manager, 0xE125, "paste_clipboard", 16);
    SetIcon(manager, 0xE125, "paste_clipboard", 32);

    manager->RemoveIcon(0x8040);
    SetIcon(manager, 0x8040, "paintcan", 16);
    SetIcon(manager, 0x8040, "paintcan", 32);

    manager->RemoveIcon(0x8073);
    SetIcon(manager, 0x8073, "lock", 16);
    SetIcon(manager, 0x8073, "lock", 32);

    manager->RemoveIcon(0x8010);
    SetIcon(manager, 0x8010, "lock", 16);
    SetIcon(manager, 0x8010, "lock", 32);

    manager->RemoveIcon(0x8011);
    SetIcon(manager, 0x8011, "lock_open", 16);
    SetIcon(manager, 0x8011, "lock_open", 32);

    manager->RemoveIcon(0x80DA);
    SetIcon(manager, 0x80DA, "recycle", 16);
    SetIcon(manager, 0x80DA, "recycle", 32);

    manager->RemoveIcon(0x80F1);
    SetIcon(manager, 0x80F1, "script_go", 16);
    SetIcon(manager, 0x80F1, "script_go", 32);

    manager->RemoveIcon(0x80F3);
    SetIcon(manager, 0x80F3, "report", 16);
    SetIcon(manager, 0x80F3, "report", 32);

    manager->RemoveIcon(0x800F);
    SetIcon(manager, 0x800F, "table", 16);
    SetIcon(manager, 0x800F, "table", 32);

    manager->RemoveIcon(0x80E2);
    SetIcon(manager, 0x80E2, "text_list_numbers", 16);
    SetIcon(manager, 0x80E2, "text_list_numbers", 32);

    manager->RemoveIcon(0x80BF);
    SetIcon(manager, 0x80BF, "world", 16);
    SetIcon(manager, 0x80BF, "world", 32);

    manager->RemoveIcon(0x8101);
    SetIcon(manager, 0x8101, "bug_error", 16);
    SetIcon(manager, 0x8101, "bug_error", 32);

    manager->RemoveIcon(0x8100);
    SetIcon(manager, 0x8100, "shield", 16);
    SetIcon(manager, 0x8100, "shield", 32);

    manager->RemoveIcon(0x803A);
    SetIcon(manager, 0x803A, "ungroup", 16);
    SetIcon(manager, 0x803A, "ungroup", 32);

    manager->RemoveIcon(0x8039);
    SetIcon(manager, 0x8039, "group", 16);
    SetIcon(manager, 0x8039, "group", 32);
}

