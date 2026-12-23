// =============================================================================
// CScintillaView_PrintFooter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CScintillaView_PrintFooter.cpp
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

struct Text;
struct Size { int cx, cy; };
// INFERRED: the original calls CDC::MoveTo(int,int) (mfc90 ord4527) which returns CPoint through a hidden pointer; a user
// constructor makes this analog Point non-POD so MSVC returns it the same way (needed for the CDC::MoveTo alias to be ABI-safe).
struct Point { int x, y; Point() {} };
struct Rect { int left, top, right, bottom; };

extern void (__thiscall *const textConstruct)(Text *);
extern void (__thiscall *const textDestroy)(Text *);
extern const char *(__thiscall *const textData)(const Text *);
extern int (__thiscall *const textLength)(const Text *);
extern void (__cdecl *const textFormat)(Text *, const char *, ...);
extern const char pageFormat[];

struct __declspec(dllimport) Text {
	char *data;
	Text();
	__declspec(nothrow) ~Text();
};
struct __declspec(dllimport) Text2 {
	char *data;
	Text2();
	__declspec(nothrow) ~Text2();
};

__forceinline Text::Text() { textConstruct(reinterpret_cast<Text*>(this)); }
__forceinline Text2::Text2() { textConstruct(reinterpret_cast<Text*>(this)); }
struct DC;
typedef unsigned long (__thiscall *DCVirtual)(DC *, unsigned long);

struct DC {
	DCVirtual *table;
	void *output;
	void *attribute;
	unsigned int setAlignment(unsigned int);
	Point moveTo(int, int);
	int lineTo(int, int);
};

struct Page {
	char reserved[20];
	int number;
};

struct PrintInfo {
	char reserved[20];
	int limit;
	Rect area;
};

extern void __stdcall formatResource(Text2 &, unsigned int, const char *);

void __stdcall drawPage(DC *dc, Page *page, PrintInfo *info)
{
	Text number;
	textFormat(&number, pageFormat, page->number);

	Text2 caption;
	formatResource(caption, 198, textData(reinterpret_cast<Text*>(&number)));

	dc->table[14](dc, 0);
	unsigned int previous = dc->setAlignment(0);

	int height;
	{
		Size extent;
		::GetTextExtentPoint32A(
			(HDC)dc->attribute, textData(reinterpret_cast<Text*>(&caption)), textLength(reinterpret_cast<Text*>(&caption)), (LPSIZE)&extent);

		height = extent.cy * 2;
		int left = info->area.left;
		Rect rectangle;
		rectangle.top = info->area.bottom - height;
		rectangle.right = info->area.right;
		rectangle.bottom = info->area.bottom;
		int baseline = info->area.bottom - (height * 2) / 3;
		rectangle.left = left;

		::ExtTextOutA(
			(HDC)dc->output, left, baseline, 0, (const RECT*)&rectangle,
			textData(reinterpret_cast<Text*>(&caption)), textLength(reinterpret_cast<Text*>(&caption)), 0);
	}

	dc->moveTo(info->area.left, info->area.bottom - height + 5);
	dc->lineTo(info->area.right, info->area.bottom - height + 5);
	dc->setAlignment(previous);

	if (info->limit > info->area.bottom - height)
		info->limit = info->area.bottom - height;
}

// PrintFooter is a thiscall member in the original; same body as drawPage (autofill alias)
#pragma comment(linker, "/alternatename:?PrintFooter@CScintillaView@Scintilla@@MAEXPAVCDC@@PAUCPrintInfo@@AAURangeToFormat@@@Z=?drawPage@@YGXPAUDC@@PAUPage@@PAUPrintInfo@@@Z")
#pragma comment(linker, "/alternatename:?pageFormat@@3QBDB=??_C@_02DPKJAMEF@?$CFd?$AA@")
