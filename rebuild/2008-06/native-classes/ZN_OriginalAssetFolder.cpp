// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP/native: LDraw2Lua::originalAssetFolder 0055c4c0 (cdecl, sret std::string) = call_once(initializeAssetFolder) + copy of the
// 009740f0 string (state lives in LDrawAssetState.cpp). The exe's ContentProvider::assetFolder() callers (Sky::getG3DSky) end up here.
#include <string>
#include <boost/thread/once.hpp>
namespace RBX { namespace LDraw2Lua {
extern boost::once_flag assetFolderOnce;   // 00973fe4
extern std::string assetFolder;            // 009740f0
void initializeAssetFolder();              // 0055c3e0
} }
namespace LDraw2Lua {
std::string originalAssetFolder()
{
    boost::call_once(RBX::LDraw2Lua::initializeAssetFolder, RBX::LDraw2Lua::assetFolderOnce);
    return RBX::LDraw2Lua::assetFolder;
}
}
