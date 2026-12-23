// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Http.h"
#include <sstream>

namespace RBX
{
	extern int httpTransportMode;

	void Http::post(std::istream& input, bool compress, std::string& response)
	{
		if (additionalHeaders.empty()) {
			if (httpTransportMode == 0) httpRequest(true, input, compress, NULL, response);
			else if (httpTransportMode == 1) httpRequestAlternate(true, input, compress, NULL, response);
		} else {
			const char* headers = additionalHeaders.c_str();
			if (httpTransportMode == 0) httpRequest(true, input, compress, headers, response);
			else if (httpTransportMode == 1) httpRequestAlternate(true, input, compress, headers, response);
		}
	}
}
