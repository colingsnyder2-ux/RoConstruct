// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00569ae0 hand-written: Http::get alone from HttpTransport.cpp
#include "util/Http.h"
#include <sstream>

namespace RBX {
extern int httpTransportMode;
void Http::get(std::string& response)
{
    const char* headers = NULL;
    if (!additionalHeaders.empty()) headers = additionalHeaders.c_str();
    std::istringstream input;
    try {
        if (httpTransportMode == 0) httpRequest(false, input, false, headers, response);
        else if (httpTransportMode == 1) httpRequestAlternate(false, input, false, headers, response);
    } catch (...) {
        if (httpTransportMode == 0) httpRequest(false, input, false, headers, response);
        else if (httpTransportMode == 1) httpRequestAlternate(false, input, false, headers, response);
    }
}
}
