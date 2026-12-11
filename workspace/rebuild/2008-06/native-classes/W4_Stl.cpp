// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_AFXDLL /D_MBCS
// Recovered: W4: std/MFC template instances. 004969c0 list<HistoryRecord*>::const_iterator::operator!=, 00774640 CArray<ptr,ptr> ctor.
#include <afxwin.h>
#include <afxtempl.h>
#include <list>
namespace RBX { struct HistoryRecord; }
typedef std::list<RBX::HistoryRecord*>::const_iterator HIt;
template class std::list<RBX::HistoryRecord*>::_Const_iterator<true>;
class CXTPPropertyGridInplaceControl;
template class CArray<CXTPPropertyGridInplaceControl*, CXTPPropertyGridInplaceControl*>;
