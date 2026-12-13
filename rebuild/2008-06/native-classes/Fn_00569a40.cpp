// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00569a40 Http::post hand-written (body from HttpTransport.cpp)
#include "util/Http.h"
#include <sstream>

namespace RBX {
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
