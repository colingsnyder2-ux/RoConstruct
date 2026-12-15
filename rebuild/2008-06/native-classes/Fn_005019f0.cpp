// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005019f0 RBX::Render::getMaxRes as its own unit (hand-written; body from AppUnit500Profiler.cpp, external linkage)
// PARKED: 75.56; only regalloc/frame offsets differ (original hoists retval ptr into esi, GetSystemMetrics ptr in edi); tried flags /fp:fast /D_AFXDLL, merged decls
#include <string>
#include <boost/lexical_cast.hpp>
#include <windows.h>

namespace RBX
{
	namespace Render
	{
		std::string getMaxRes()
		{
			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			std::string w = boost::lexical_cast<std::string>(width), h = boost::lexical_cast<std::string>(height);

			return w + "x" + h;
		}
	}
}
