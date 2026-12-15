#pragma once
#include "afxwin.h"
class COleDateTimeSpan {
public:
    double m_span = 0.0;
    COleDateTimeSpan(double d = 0.0) : m_span(d) {}
    operator double() const { return m_span; }
};
class COleDateTime {
public:
    double m_dt = 0.0;
    COleDateTime(double d = 0.0) : m_dt(d) {}
    operator double() const { return m_dt; }
};
