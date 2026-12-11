// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <windows.h>
#include <string>
#include <boost/lexical_cast.hpp>

namespace RBX {
namespace Render {

std::string getMaxRes()
{
	int width = GetSystemMetrics(SM_CXSCREEN);
	int height = GetSystemMetrics(SM_CYSCREEN);
	std::string w = boost::lexical_cast<std::string>(width);
	std::string h = boost::lexical_cast<std::string>(height);
	// INFERRED: the separator literal at 0x80f0cc is "x"; named result (NRVO)
	std::string result = w + "x" + h;
	return result;
}

}
}
