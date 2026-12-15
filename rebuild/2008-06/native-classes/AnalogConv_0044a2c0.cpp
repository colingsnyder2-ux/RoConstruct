// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0044a2c0 ?initializeEmptyDocument@CRobloxApp@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "CRobloxApp.h"
void CRobloxApp::initializeEmptyDocument()
{
    void* p = m_pDocManager;
    void* q = *(void**)((char*)p + 0x20);
    void** vtbl = *(void***)q;
    void (__stdcall *fn)(int, int) = (void (__stdcall *)(int, int))vtbl[0x88 / 4];
    fn(0, 1);
}
