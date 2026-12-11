// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0046ac90 public: static long __stdcall ATL::CComObject<class CContent>::CreateInstance(class ATL::CComObject<class CContent> * *) as its own unit (template mode, extract_fn.py; includes from DHTMLWindow.cpp), no afx prelude.
#include <stddef.h>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/Marshaller2008.h"
#include "util/standardout.h"
#include <afxwin.h>
#include "CContent.h"
#include "Network/IdSerializer.h"
#include "stats/Stats.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include "util/RunStateOwner.h"
#include "Network/Client2008.h"
#include "reflection/reflection.h"
#include "reflection/BoundFuncDesc.h"
#include <map>
#include <set>
#include <list>
#include <vector>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/HistoryRecord.h"
#include "util/Object.h"
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include <new>
#pragma comment(linker, "/alternatename:??0HolderClone@@QAE@PBX@Z=@fn_0042b010@12")
#include <afx.h>

template long ATL::CComObject<CContent>::CreateInstance(ATL::CComObject<CContent> * *);
