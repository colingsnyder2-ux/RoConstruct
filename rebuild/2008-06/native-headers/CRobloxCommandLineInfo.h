#pragma once
#include <afxwin.h>
#include <string>
#include <vector>

// Fields initialized by 0044c1b0; vector destroyed by 0044c360.
class CRobloxCommandLineInfo : public CCommandLineInfo {
public:
    bool expectBaseUrl, expectScript, flag2a, flag2b, flag2c, flag2d, embeddedIde, noStartPage;    // INFERRED name
    std::vector<std::string> files;
    CRobloxCommandLineInfo();
    virtual void ParseParam(const char*, BOOL, BOOL);
};
