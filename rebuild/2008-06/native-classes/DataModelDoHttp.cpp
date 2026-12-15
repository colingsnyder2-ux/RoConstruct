// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_http
// 2008-06 native DataModel::doHttpGet 00575060 and doHttpPost 00575120 (static workers behind httpGet/httpPost). Bodies from
// donor tools/rbxgs Client/App/v8datamodel/DataModel.cpp:115 / :123.
#include "v8datamodel/DataModel.h"
#include "util/Http.h"
#include <sstream>

namespace RBX
{
	std::string DataModel::doHttpGet(std::string url)
	{
		std::string result;
		Http(url.c_str()).get(result);

		return result;
	}

	std::string DataModel::doHttpPost(std::string url, std::string data)
	{
		std::string result;
		Http(url).post(std::istringstream(data), true, result);

		return result;
	}
}
