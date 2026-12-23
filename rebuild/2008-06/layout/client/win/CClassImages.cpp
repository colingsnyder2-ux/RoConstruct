// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CClassImages.h"
#include <XTToolkitPro.h>
#include <stdexcept>
#include <string>

CClassImages::CClassImages()
{
	BOOL alpha = FALSE;
	HBITMAP handle = CXTPImageManagerIcon::LoadBitmapFromResource(MAKEINTRESOURCE(133), &alpha);
	CBitmap bitmap;
	bitmap.Attach(handle);
	if (alpha)
	{
		if (!Create(16, 16, ILC_COLOR32, 0, 0))
			throw std::runtime_error("Unable to create CClassImages");
		if (Add(&bitmap, &bitmap) == -1)
			throw std::runtime_error("Unable to add IDB_CLASSIMAGES");
	}
	else
	{
		if (!Create(16, 16, 0xff, 0, 0))
			throw std::runtime_error("Unable to create CClassImages");
		if (Add(&bitmap, RGB(255, 0, 255)) == -1)
			throw std::runtime_error("Unable to add IDB_CLASSIMAGES");
	}
}

CClassImages::~CClassImages() {}
