// native-flags: /Gy /O2 /GS- /EHsc /MD /arch:SSE2 /D_AFXDLL /D_XTP_STATICLINK /D_DLL /D_LIB /I{headers}/../native-classes/vendor/_patched/xtp-11.2.2-lib-imports /I{libs}/xtp-11.2.2 /I{libs}/xtp-11.2.2/Source /I{libs}/mfc-9.0/atlmfc/include
// 0042f380 InitializeIcons hand-written (body + file-local helpers loadIcon/SetIcon from CMainFrameIcons.cpp)
// PARKED: exact only via a non-original keep variable / linkage change / header-call swap (not 1:1, owner audit 12-06). Needs the original referrer (address-taking unit) instead.

#include "Common/XTPDLLExports.h"
#include <afxwin.h>
#include "AppLeaves2008/RBXImage2008.h"
#include <XTToolkitPro.h>
#include <cstring>
// Interface subset of native G3D/GImage.h and Color4uint8.h (as the mined unit roc_espeon_nativepngrowsource). Layout and ctor verified by 005105b0.
namespace G3D {
struct Color4uint8 { unsigned char r,g,b,a; };
class GImage {
public: unsigned char* _byte;
public:
 enum Format {JPEG,BMP,TGA,PCX,ICO,PNG,PPM_ASCII,PPM,AUTODETECT,UNKNOWN};
 int width,height,channels;
 GImage(const unsigned char*,int,Format=AUTODETECT);
 virtual ~GImage();

};
}
#include <algorithm>

#undef FreeResource
extern "C" __declspec(dllimport) BOOL WINAPI FreeResource(HGLOBAL);
static __declspec(noinline) bool loadIcon(CXTPImageManager* imageManager, UINT id, const char* name, XTPImageState state);
static __declspec(noinline) void SetIcon(CXTPImageManager* imageManager, UINT id, LPCSTR name, int size);
void InitializeIcons(CXTPImageManager* imageManager);
static __declspec(noinline) bool loadIcon(CXTPImageManager* imageManager, UINT id, const char* name, XTPImageState state);
static __declspec(noinline) void SetIcon(CXTPImageManager* imageManager, UINT id, LPCSTR name, int size);
void InitializeIcons(CXTPImageManager* imageManager);

// 0042f0a0 (body shape as the server-exact mined unit roc_espeon_nativepngrowsource, with RBXImage in place of ATL::CImage)
static __declspec(noinline) bool loadIcon(CXTPImageManager* manager, UINT id, const char* name, XTPImageState state)
{
	HINSTANCE module = AfxFindResourceHandle(name, "PNG"); if (!module) return false;
	HRSRC resource = FindResource(module, name, "PNG"); if (!resource) return false;
	HGLOBAL data = LoadResource(module, resource); if (!data) return false;
	const unsigned char* bytes = static_cast<const unsigned char*>(LockResource(data)); if (!bytes) return false;
	G3D::GImage decoded(bytes, SizeofResource(module, resource), G3D::GImage::PNG);
	for (int x = 0; x < decoded.width; ++x) for (int y = 0; y < decoded.height; ++y) std::swap(reinterpret_cast<G3D::Color4uint8*>(decoded._byte)[y * decoded.width + x].r, reinterpret_cast<G3D::Color4uint8*>(decoded._byte)[y * decoded.width + x].b);
	RBXImage bitmap;
	if (!bitmap.Create(decoded.width, decoded.height, decoded.channels * 8, decoded.channels == 4)) return false;
	bitmap.GetWidth();
	G3D::Color4uint8* pixels = reinterpret_cast<G3D::Color4uint8*>(decoded._byte);
	for (int y = 0; y < decoded.height; ++y) { void* destination = bitmap.GetPixelAddress(0, y); const G3D::Color4uint8* row = pixels + y * decoded.width; memcpy(destination, row, decoded.width * sizeof(G3D::Color4uint8)); }
	bool ok = manager->SetIcon(CXTPImageManagerIconHandle((HBITMAP)bitmap), id, CSize(0), state) != FALSE;
	FreeResource(data); return ok;
}

// 0042f290 SetIcon, 0042f380 InitializeIcons, 0042f490 InitializeAllIcons: bodies as the server-exact mined unit roc_claudeM_55bb15a72a4fb4db
static __declspec(noinline) void SetIcon(CXTPImageManager* manager,UINT id,const char* name,int size){
 CString text;text.Format("\"%s_%d\"",name,size);
 if(loadIcon(manager,id,text.MakeUpper(),xtpImageNormal)){
 text.Format("\"%s_%d_D\"",name,size);loadIcon(manager,id,text.MakeUpper(),xtpImageDisabled);
 text.Format("\"%s_%d_H\"",name,size);loadIcon(manager,id,text.MakeUpper(),xtpImageHot);
 }
}
__declspec(noinline) void __cdecl InitializeIcons(CXTPImageManager* manager)
{
    manager->RemoveIcon(0x80BB);
    SetIcon(manager, 0x80BB, "stop", 16);
    SetIcon(manager, 0x80BB, "stop", 32);

    manager->RemoveIcon(0x80BD);
    SetIcon(manager, 0x80BD, "home_brown", 16);
    SetIcon(manager, 0x80BD, "home_brown", 32);

    manager->RemoveIcon(0x80BC);
    SetIcon(manager, 0x80BC, "refresh_doc", 16);
    SetIcon(manager, 0x80BC, "refresh_doc", 32);

    manager->RemoveIcon(0x80BA);
    SetIcon(manager, 0x80BA, "arrowleft_green", 16);
    SetIcon(manager, 0x80BA, "arrowleft_green", 32);

    manager->RemoveIcon(0x80B9);
    SetIcon(manager, 0x80B9, "arrowright_green", 16);
    SetIcon(manager, 0x80B9, "arrowright_green", 32);
}

