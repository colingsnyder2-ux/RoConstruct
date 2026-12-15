// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0041f2e0 ??0InsertObject@@QAE@PAVDataModel@RBX@@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "InsertObject.h"
#include "StandardVerbs.h"
#include <string>
 InsertObject::InsertObject(RBX::DataModel * p)
:RBX::RunStateVerb("Insert Object",p){}
