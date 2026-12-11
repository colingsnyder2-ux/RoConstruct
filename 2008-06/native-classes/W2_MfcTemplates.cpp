// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_AFXDLL /D_MBCS
// STOPGAP W2: MFC template instances (explicit instantiation of the whole class).
// 006a30a0 CArray<CXTPToolBar*,CXTPToolBar*>::~CArray, 00708080 CMap<int,int,UINT,UINT>::GetAssocAt,
// 00768e50 CMap<int,int,CXTPCalendarViewPartBrushValue*,CXTPCalendarViewPartBrushValue*>::GetNextAssoc.
#include <afxwin.h>
#include <afxtempl.h>
class CXTPToolBar;
class CXTPCalendarViewPartBrushValue;
template class CArray<CXTPToolBar*, CXTPToolBar*>;
template class CMap<int, int, UINT, UINT>;
template class CMap<int, int, CXTPCalendarViewPartBrushValue*, CXTPCalendarViewPartBrushValue*>;
