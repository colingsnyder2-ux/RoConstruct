// =============================================================================
// ContentProvider__ContentProviderCacheSupport.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentProvider__ContentProviderCacheSupport.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/NativeContentProvider.h"

namespace RBX
{
ContentProvider::FailedUrl::FailedUrl(const char* value)
    : url(value), expiration(boost::posix_time::second_clock::local_time() + boost::posix_time::minutes(5))
{
}

bool ContentProvider::isUrlBad(const char* url)
{
    boost::mutex::scoped_lock lock(requestSync);
    std::list<FailedUrl>::iterator end = failedUrls.end();
    std::list<FailedUrl>::iterator iter = failedUrls.begin();
    for (; iter != end; iter++) {
        if (boost::posix_time::second_clock::local_time() >= iter->expiration) {
            failedUrls.erase(iter, end);
            return false;
        } else if (iter->url == url) {
            return true;
        }
    }
    return false;
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::date_time::base_time<boost::posix_time::ptime,boost::date_time::counted_time_system<boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config> > >;
template class boost::date_time::counted_time_system<boost::date_time::counted_time_rep<boost::posix_time::millisec_posix_time_system_config> >;
template class boost::date_time::date<boost::gregorian::date,boost::gregorian::gregorian_calendar,boost::date_time::date_duration<boost::date_time::duration_traits_adapted> >;
template class boost::date_time::gregorian_calendar_base<boost::date_time::year_month_day_base<boost::gregorian::greg_year,boost::gregorian::greg_month,boost::gregorian::greg_day>,unsigned long>;
template class boost::date_time::int_adapter<__int64>;
