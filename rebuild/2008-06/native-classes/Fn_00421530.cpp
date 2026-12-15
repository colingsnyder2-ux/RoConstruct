// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00421530 public: virtual void __thiscall RBX::MarshaledListener<class RBX::Instance,struct RBX::DescendantAdded,class RBX::Instance,struct RBX::DescendantAdded>::EventData::execute(void) as its own unit (template mode, extract_fn.py; includes from SelectionCaption.cpp), no afx prelude.
#include "CSelectionCaption.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/SelectionChanged.h"
#include "v8datamodel/DataModel.h"

template void RBX::MarshaledListener<RBX::Instance,RBX::DescendantAdded,RBX::Instance,RBX::DescendantAdded>::EventData::execute(void);
