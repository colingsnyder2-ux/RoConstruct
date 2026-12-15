// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00413530 ??0CopyVerb@@QAE@PAVDataModel@RBX@@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "ClipboardVerbs.h"
#include "StandardVerbs.h"
#include <string>



__declspec(noinline) void use(){CutVerb x(0);}
 CopyVerb::CopyVerb(RBX::DataModel * p)
:RBX::EditSelectionVerb("Copy",p){}
