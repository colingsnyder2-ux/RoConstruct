// MyXTPCommandBars.h
// Declares MyXTPCommandBars.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
#include <XTToolkitPro.h>
// Original runtime class 008107c4; remaining virtual overrides unverified.
class MyXTPCommandBars : public CXTPCommandBars {
    DECLARE_DYNCREATE(MyXTPCommandBars)
protected:
    virtual CXTPToolBar* AddCustomBar(LPCTSTR, UINT, BOOL);
};
