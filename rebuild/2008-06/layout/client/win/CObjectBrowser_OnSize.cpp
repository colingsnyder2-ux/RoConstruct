// =============================================================================
// CObjectBrowser_OnSize.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CObjectBrowser_OnSize.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct Rect
{
	int left, top, right, bottom;
};

extern "C" __declspec(dllimport) int __stdcall GetClientRect(void *, Rect *);

class CWnd
{
public:
	void *vtable;
	char reserved0[28];
	void *handle;
	char reserved1[244];

protected:
	long Default();
public:
	void MoveWindow(int, int, int, int, int);
};

class CSplitterWnd;
typedef void (__thiscall *RefreshFunction)(CSplitterWnd *);

struct SplitterVTable
{
	void *reserved[84];
	RefreshFunction refresh;
};

class CSplitterWnd
{
public:
	SplitterVTable *table;
	char reserved0[28];
	void *handle;
	char reserved1[244];

	void GetRowInfo(int, int &, int &) const;
	void SetRowInfo(int, int, int);
};

class CObjectBrowser : public CWnd
{
public:
	void OnSize(unsigned int type, int width, int height);
};

struct CObjectBrowserBody
{
	char reserved[88];
	CWnd first;
	CSplitterWnd second;
};

void CObjectBrowser::OnSize(unsigned int type, int width, int height)
{
	Default();
	CObjectBrowserBody *self = reinterpret_cast<CObjectBrowserBody *>(this);
	if (type != 1 && self->first.handle)
	{
		Rect rect;
		int minimum;
		GetClientRect(self->first.handle, &rect);
		int h = rect.bottom - rect.top;

		{
			int cur; (void)cur;
			int difference = height - h;
			if (h != h) difference = h;
			self->first.MoveWindow(0, 0, width, height, 1);

			if (self->second.handle)
			{
				self->second.GetRowInfo(0, cur, minimum);
				type = difference + cur;
				width = height - 150;
				type = *(static_cast<int>(type) < width ? reinterpret_cast<int *>(&type) : &width);
				width = 50;
				type = *(static_cast<int>(type) > width ? reinterpret_cast<int *>(&type) : &width);
				self->second.SetRowInfo(0, type, 0);
				self->second.table->refresh(&self->second);
			}
		}
	}
}
