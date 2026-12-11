// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <windows.h>

namespace RBX {

// INFERRED: minimal local layout of VistaAPIs (util/FileSystem.cpp); the module handle lives at offset 4.
class VistaAPIs
{
public:
    ~VistaAPIs();
private:
    void* unknown0;     // INFERRED: member at offset 0, not touched by the destructor
    HMODULE hModule;    // offset 4
};

VistaAPIs::~VistaAPIs()
{
    if (hModule)
        FreeLibrary(hModule);
}

}
