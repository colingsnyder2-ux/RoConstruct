// =============================================================================
// CMainFrameIcons.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CMainFrameIcons.cpp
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

// FUN_004334d0); the id/name tables are generated from the 2008-06 disassembly. INFERRED names as in the address table.
#include <afxwin.h>
#include <atlimage.h>
#include <XTToolkitPro.h>
#include <G3D/GImage.h>
#include <algorithm>

class RBXImage;
static __declspec(noinline) bool loadIcon(CXTPImageManager* imageManager, UINT id, LPCTSTR name, XTPImageState state);
static __declspec(noinline) void SetIcon(CXTPImageManager* imageManager, UINT id, LPCSTR name, int size);
void InitializeIcons(CXTPImageManager* imageManager);
void InitializeAllIcons(CXTPImageManager* imageManager);

static __declspec(noinline) bool loadIcon(CXTPImageManager* imageManager, UINT id, LPCTSTR name, XTPImageState state)
{
	HINSTANCE instance = AfxFindResourceHandle(name, "PNG");
	if (instance == NULL) return false;
	HRSRC resource = FindResource(instance, name, "PNG");
	if (resource == NULL) return false;
	HGLOBAL global = LoadResource(instance, resource);
	if (global == NULL) return false;
	const G3D::uint8* data = static_cast<const G3D::uint8*>(LockResource(global));
	if (data == NULL) return false;
	G3D::GImage image(data, SizeofResource(instance, resource), G3D::GImage::PNG);
	for (int x = 0; x < image.width; x++)
		for (int y = 0; y < image.height; y++) {
			G3D::uint8* pixel = image.byte() + (y * image.width + x) * 4;
			std::swap(pixel[0], pixel[2]);
		}
	ATL::CImage bitmap;
	if (!bitmap.Create(image.width, image.height, image.channels * 8, image.channels == 4 ? ATL::CImage::createAlphaChannel : 0))
		return false;
	bitmap.GetBits();
	const G3D::uint8* source = image.byte();
	for (int y = 0; y < image.height; y++) {
		void* row = bitmap.GetPixelAddress(0, y);
		memcpy(row, source + y * image.width * 4, image.width * 4);
	}
	bool result = imageManager->SetIcon(CXTPImageManagerIconHandle((HBITMAP)bitmap), id, CSize(0, 0), state) != FALSE;
	FreeResource(global);
	return result;
}

static __declspec(noinline) void SetIcon(CXTPImageManager* imageManager, UINT id, LPCSTR name, int size)
{
	CString resourceName;
	resourceName.Format("\"%s_%d\"", name, size);
	if (loadIcon(imageManager, id, resourceName.MakeUpper(), xtpImageNormal)) {
		resourceName.Format("\"%s_%d_D\"", name, size);
		loadIcon(imageManager, id, resourceName.MakeUpper(), xtpImageDisabled);
		resourceName.Format("\"%s_%d_H\"", name, size);
		loadIcon(imageManager, id, resourceName.MakeUpper(), xtpImageHot);
	}
}

void InitializeIcons(CXTPImageManager* imageManager)
{
	imageManager->RemoveIcon(0x80bb);
	SetIcon(imageManager, 0x80bb, "stop", 16);
	SetIcon(imageManager, 0x80bb, "stop", 32);
	imageManager->RemoveIcon(0x80bd);
	SetIcon(imageManager, 0x80bd, "home_brown", 16);
	SetIcon(imageManager, 0x80bd, "home_brown", 32);
	imageManager->RemoveIcon(0x80bc);
	SetIcon(imageManager, 0x80bc, "refresh_doc", 16);
	SetIcon(imageManager, 0x80bc, "refresh_doc", 32);
	imageManager->RemoveIcon(0x80ba);
	SetIcon(imageManager, 0x80ba, "arrowleft_green", 16);
	SetIcon(imageManager, 0x80ba, "arrowleft_green", 32);
	imageManager->RemoveIcon(0x80b9);
	SetIcon(imageManager, 0x80b9, "arrowright_green", 16);
	SetIcon(imageManager, 0x80b9, "arrowright_green", 32);
}

void InitializeAllIcons(CXTPImageManager* imageManager)
{
	InitializeIcons(imageManager);
	imageManager->RemoveIcon(0xe100);
	SetIcon(imageManager, 0xe100, "new_document", 16);
	SetIcon(imageManager, 0xe100, "new_document", 32);
	imageManager->RemoveIcon(0xe101);
	SetIcon(imageManager, 0xe101, "open_document", 16);
	SetIcon(imageManager, 0xe101, "open_document", 32);
	imageManager->RemoveIcon(0xe103);
	SetIcon(imageManager, 0xe103, "save", 16);
	SetIcon(imageManager, 0xe103, "save", 32);
	imageManager->RemoveIcon(0xe12b);
	SetIcon(imageManager, 0xe12b, "undo", 16);
	SetIcon(imageManager, 0xe12b, "undo", 32);
	imageManager->RemoveIcon(0xe12c);
	SetIcon(imageManager, 0xe12c, "redo", 16);
	SetIcon(imageManager, 0xe12c, "redo", 32);
	imageManager->RemoveIcon(0xe120);
	SetIcon(imageManager, 0xe120, "delete_x", 16);
	SetIcon(imageManager, 0xe120, "delete_x", 32);
	imageManager->RemoveIcon(0xe122);
	SetIcon(imageManager, 0xe122, "copy_clipboard", 16);
	SetIcon(imageManager, 0xe122, "copy_clipboard", 32);
	imageManager->RemoveIcon(0xe123);
	SetIcon(imageManager, 0xe123, "cut_clipboard", 16);
	SetIcon(imageManager, 0xe123, "cut_clipboard", 32);
	imageManager->RemoveIcon(0xe125);
	SetIcon(imageManager, 0xe125, "paste_clipboard", 16);
	SetIcon(imageManager, 0xe125, "paste_clipboard", 32);
	imageManager->RemoveIcon(0x8040);
	SetIcon(imageManager, 0x8040, "paintcan", 16);
	SetIcon(imageManager, 0x8040, "paintcan", 32);
	imageManager->RemoveIcon(0x8073);
	SetIcon(imageManager, 0x8073, "lock", 16);
	SetIcon(imageManager, 0x8073, "lock", 32);
	imageManager->RemoveIcon(0x8010);
	SetIcon(imageManager, 0x8010, "lock", 16);
	SetIcon(imageManager, 0x8010, "lock", 32);
	imageManager->RemoveIcon(0x8011);
	SetIcon(imageManager, 0x8011, "lock_open", 16);
	SetIcon(imageManager, 0x8011, "lock_open", 32);
	imageManager->RemoveIcon(0x80da);
	SetIcon(imageManager, 0x80da, "recycle", 16);
	SetIcon(imageManager, 0x80da, "recycle", 32);
	imageManager->RemoveIcon(0x80f1);
	SetIcon(imageManager, 0x80f1, "script_go", 16);
	SetIcon(imageManager, 0x80f1, "script_go", 32);
	imageManager->RemoveIcon(0x80f3);
	SetIcon(imageManager, 0x80f3, "report", 16);
	SetIcon(imageManager, 0x80f3, "report", 32);
	imageManager->RemoveIcon(0x800f);
	SetIcon(imageManager, 0x800f, "table", 16);
	SetIcon(imageManager, 0x800f, "table", 32);
	imageManager->RemoveIcon(0x80e2);
	SetIcon(imageManager, 0x80e2, "text_list_numbers", 16);
	SetIcon(imageManager, 0x80e2, "text_list_numbers", 32);
	imageManager->RemoveIcon(0x80bf);
	SetIcon(imageManager, 0x80bf, "world", 16);
	SetIcon(imageManager, 0x80bf, "world", 32);
	imageManager->RemoveIcon(0x8101);
	SetIcon(imageManager, 0x8101, "bug_error", 16);
	SetIcon(imageManager, 0x8101, "bug_error", 32);
	imageManager->RemoveIcon(0x8100);
	SetIcon(imageManager, 0x8100, "shield", 16);
	SetIcon(imageManager, 0x8100, "shield", 32);
	imageManager->RemoveIcon(0x803a);
	SetIcon(imageManager, 0x803a, "ungroup", 16);
	SetIcon(imageManager, 0x803a, "ungroup", 32);
	imageManager->RemoveIcon(0x8039);
	SetIcon(imageManager, 0x8039, "group", 16);
	SetIcon(imageManager, 0x8039, "group", 32);
}
