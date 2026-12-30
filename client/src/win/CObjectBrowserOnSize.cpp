// CObjectBrowserOnSize.cpp
// Lays out the Object Browser's panes on resize.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct Rect
{
	int left, top, right, bottom;
};

extern "C" __declspec(dllimport) int __stdcall GetClientRect(void*, Rect*);

class CWnd
{
public:
	void* vtable;
	char reserved0[28];
	void* handle;
	char reserved1[244];

protected:
	long Default();

public:
	void MoveWindow(int, int, int, int, int);
};

class CSplitterWnd;
typedef void(__thiscall* RefreshFunction)(CSplitterWnd*);

struct SplitterVTable
{
	void* reserved[84];
	RefreshFunction refresh;
};

class CSplitterWnd
{
public:
	SplitterVTable* table;
	char reserved0[28];
	void* handle;
	char reserved1[244];

	void GetRowInfo(int, int&, int&) const;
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

// Resizes the class, member and declaration panes to fit the window.
void CObjectBrowser::OnSize(unsigned int type, int width, int height)
{
	Default();
	CObjectBrowserBody* self = reinterpret_cast<CObjectBrowserBody*>(this);
	if (type != 1 && self->first.handle)
	{
		Rect rect;
		int minimum;
		GetClientRect(self->first.handle, &rect);
		int h = rect.bottom - rect.top;

		{
			int cur;
			(void)cur;
			int difference = height - h;
			if (h != h)
				difference = h;
			self->first.MoveWindow(0, 0, width, height, 1);

			if (self->second.handle)
			{
				self->second.GetRowInfo(0, cur, minimum);
				type = difference + cur;
				width = height - 150;
				type = *(static_cast<int>(type) < width ? reinterpret_cast<int*>(&type) : &width);
				width = 50;
				type = *(static_cast<int>(type) > width ? reinterpret_cast<int*>(&type) : &width);
				self->second.SetRowInfo(0, type, 0);
				self->second.table->refresh(&self->second);
			}
		}
	}
}
