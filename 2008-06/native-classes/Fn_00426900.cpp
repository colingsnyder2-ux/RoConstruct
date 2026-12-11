// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// 00426900 CSelectionTreeCtrl::processSelectionQueue hand-written (body from CSelectionTreeCtrl.cpp; MFC needs /D_AFXDLL)
// PARKED: 57.44 (shared_ptr copy/compare gap, variants tried in CSelectionTreeCtrl.cpp)
#include "CSelectionTreeCtrl.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include <algorithm>
#include <boost/bind.hpp>

void CSelectionTreeCtrl::processSelectionQueue()
{
    for (int i = 0; i < 10; ++i) {
        boost::shared_ptr<RBX::Instance> instance;
        {
            boost::recursive_mutex::scoped_lock lock(mutex);
            std::set<boost::shared_ptr<RBX::Instance> >::iterator it = selectionQueue.begin();
            if (it == selectionQueue.end())
                return;
            instance = *it;
            selectionQueue.erase(it);
        }
        findNode(instance);
    }
}

