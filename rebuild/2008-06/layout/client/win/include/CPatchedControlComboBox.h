// CPatchedControlComboBox.h
// Declares CPatchedControlComboBox.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
#include <XTToolkitPro.h>

// Inactive layout recovery. CRuntimeClass 0092ecc8 (writable: IMPLEMENT_SERIAL) gives size 0x1e0,
// schema 0x80000020, CreateObject 0042fd50 and base getter 0042eb20 (jmp 006a6ab0, the
// CXTPControlComboBox class getter). CreateObject calls operator new(0x1e0), then
// CXTPControlComboBox::CXTPControlComboBox(NULL) (006a7960) and stores vptrs 00810914 (+0) and
// 008108b4 (+0x20, CXTPAccessible per RTTI); the deleting destructor 0042fdb0 calls only
// CXTPControlComboBox::~CXTPControlComboBox (006a6ac0). sizeof(CXTPControlComboBox) is 0x1e0,
// so the class adds no data members and only overrides Compare (vtable slot 34).
class CPatchedControlComboBox : public CXTPControlComboBox {
    DECLARE_XTP_CONTROL(CPatchedControlComboBox)
protected:
    virtual BOOL Compare(CXTPControl* pOther);
public:
	CPatchedControlComboBox(void);   // INFERRED: ??0CPatchedControlComboBox@@QAE@XZ (header gap, header_gap_fill.py)
};
