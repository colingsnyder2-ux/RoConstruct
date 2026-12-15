// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// Live3: url declared in the same scope as result (stack layout closer to 004097c0), /Oy for the biased frame (lea ebp,[esp-0x40]).
// Remaining diff (82%): original keeps url at [ebp+0x1c] and the 4-byte flag at [ebp+0x38]; ours puts the flag at +0x1c and url at +0x20,
// and stores setae through a register. INFERRED: class/method names for exe 004097c0 (identity registry: placeholder func_004097c0, no owner class).
// this=ecx is the negotiation token string; callers reach it as @fn_004097c0@20 (fastcall, edx unused).
#include "util/Http.h"
#include <string>
#include <string.h>
#include <windows.h>

static __forceinline bool isVistaOrLater()
{
    OSVERSIONINFOA v;
    memset(&v.dwMajorVersion, 0, 0x90);
    v.dwOSVersionInfoSize = sizeof(v);
    GetVersionExA(&v);
    return v.dwMajorVersion >= 6;
}

struct HttpNegotiation {
    std::string token;
    std::string negotiate(const char* address, const char* suggestion);
};

std::string HttpNegotiation::negotiate(const char* address, const char* suggestion)
{
    try {
        static bool vista = isVistaOrLater();
        if (!vista)
            return std::string("");
        std::string result;
        std::string url(address);
        {
            if (suggestion) {
                url += "?suggest=";
                url += suggestion;
            }
            RBX::Http http(url.c_str());
            http.additionalHeaders = "RBXAuthenticationNegotiation:";
            http.additionalHeaders += token;
            http.additionalHeaders += "\r\n";
            http.get(result);
        }
        return result;
    } catch (...) {
        return std::string("");
    }
}
