#pragma once
#include "afxwin.h"
class CHtmlView : public CView { public: void OnDraw(CDC*) override {} void Navigate2(LPCTSTR, DWORD=0, LPCTSTR=nullptr){} };
