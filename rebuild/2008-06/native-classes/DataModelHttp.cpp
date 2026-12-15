// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native DataModel::httpGet 0057bc00 and httpPost 0057be10. Bodies from donor tools/rbxgs
// Client/App/v8datamodel/DataModel.cpp:140 / :160 (doHttpGet 00575060 / doHttpPost 00575120 are the sync workers).
#include "v8datamodel/DataModel.h"
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/thread/thread.hpp>

namespace RBX
{
	// 00597110 (cdecl, __declspec-free): wraps a function0 into a named background task; default priority -1 (pushed by 0057bd0b).
	boost::function0<void> background_function(const boost::function0<void>& f, const char* name, int priority = -1);

	std::string DataModel::httpGet(std::string url, bool synchronous)
	{
		if (synchronous)
		{
			return doHttpGet(url);
		}
		else
		{
			if (url.size() > 0)
			{
				boost::function0<void> f = boost::bind(&DataModel::doHttpGet, url);
				boost::function0<void> g = boost::bind(&StandardOut::print_exception, f, MESSAGE_ERROR, false);

				boost::thread(background_function(g, "rbx_httpGet"));
			}

			return "";
		}
	}

	std::string DataModel::httpPost(std::string url, std::string data, bool synchronous)
	{
		if (synchronous)
		{
			return doHttpPost(url, data);
		}
		else
		{
			boost::function0<void> f = boost::bind(&DataModel::doHttpPost, url, data);
			boost::function0<void> g = boost::bind(&StandardOut::print_exception, f, MESSAGE_ERROR, false);

			boost::thread(background_function(g, "rbx_httpPost"));

			return "";
		}
	}
}
