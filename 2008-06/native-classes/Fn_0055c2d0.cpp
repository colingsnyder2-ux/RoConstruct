// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /GS-
// 0055c2d0 public: static unsigned short __cdecl boost::date_time::gregorian_calendar_base<struct boost::date_time::year_month_day_base<class boost::gregorian::greg_year,class boost::gregorian::greg_month,class boost::gregorian::greg_day>,unsigned long>::end_of_month_day(class boost::gregorian::greg_year,class boost::gregorian::greg_month) as its own unit (template mode, extract_fn.py; includes from ScriptContextLifetime.cpp), no afx prelude.
#include "script/ScriptContext.h"
#include <boost/date_time/posix_time/posix_time.hpp>

template unsigned short boost::date_time::gregorian_calendar_base<boost::date_time::year_month_day_base<boost::gregorian::greg_year,boost::gregorian::greg_month,boost::gregorian::greg_day>,unsigned long>::end_of_month_day(boost::gregorian::greg_year,boost::gregorian::greg_month);
