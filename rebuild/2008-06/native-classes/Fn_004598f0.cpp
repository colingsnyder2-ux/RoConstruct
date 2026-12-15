// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004598f0 public: virtual int __thiscall VerbBinder<class CRobloxView,class CView>::OnCmdMsg(unsigned int,int,void *,struct AFX_CMDHANDLERINFO *) as its own unit (template mode, extract_fn.py; includes from ViewCommandRouting.cpp), no afx prelude.
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"
#include <exception>

template int VerbBinder<CRobloxView,CView>::OnCmdMsg(unsigned int,int,void *,AFX_CMDHANDLERINFO *);
