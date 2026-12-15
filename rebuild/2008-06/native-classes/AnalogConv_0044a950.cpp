// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0044a950 ?openFileFailed@CRobloxApp@@QAEHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "CRobloxApp.h"
#include <string>
int CRobloxApp::openFileFailed(std::basic_string<char,std::char_traits<char>,std::allocator<char> > value)
{
    return !openFile(value);
}
