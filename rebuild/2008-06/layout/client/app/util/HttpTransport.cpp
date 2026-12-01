// =============================================================================
// Http__HttpTransport.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Http__HttpTransport.cpp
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
