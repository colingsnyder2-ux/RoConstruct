#include "CSettingsDialog.h"
#include "CSettingsExplorer.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/Selection.h"

IMPLEMENT_DYNCREATE(CSettingsDialog, CDialog)
// CSettingsExplorer's runtime class is in this unit: GetRuntimeClass 00466b80 and CreateObject 00466b90 follow
// CSettingsDialog::GetRuntimeClass 00466b60, and its base getter 00466b70 is `jmp` to CInstanceExplorer's
// GetThisClass (CInstanceExplorer is another TU). Its vtables 0081bdcc..0081bdf4 sit in this unit's .rdata.
IMPLEMENT_DYNCREATE(CSettingsExplorer, CInstanceExplorer)

BEGIN_MESSAGE_MAP(CSettingsDialog, CDialog)
    ON_BN_CLICKED(1002, &CSettingsDialog::OnResetSettings)
END_MESSAGE_MAP()

// Original 00466e10.
CSettingsDialog::CSettingsDialog(CWnd* parent)
    : CDialog(122, parent),
      explorer(NULL)
{
}

// Original 00466ca0.
CSettingsDialog::~CSettingsDialog() {}

// Original 00466c00.
void CSettingsDialog::OnResetSettings()
{
    AfxMessageBox(143, MB_ICONINFORMATION);
    RBX::GlobalSettings::singleton()->eraseSettingsStore();
    EndDialog(IDCANCEL);
}

// Original 00467030.
BOOL CSettingsDialog::OnInitDialog()
{
    if (!CDialog::OnInitDialog())
        return FALSE;
    if (!splitter.CreateStatic(this, 1, 2))
        return FALSE;
    if (!splitter.CreateView(0, 0, const_cast<CRuntimeClass*>(&CSettingsExplorer::classCSettingsExplorer), CSize(200, 200), NULL))
        return FALSE;
    explorer = (CSettingsExplorer*)splitter.GetPane(0, 0);
    explorer->setRoot(RBX::GlobalSettings::singleton().get());
    propGrid.Create(CRect(0, 0, 0, 0), &splitter, splitter.IdFromRowCol(0, 1));
    RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(RBX::GlobalSettings::singleton().get());
    propGrid.setSelection(selection);
    {
        CRect rect;
        GetDlgItem(1001)->GetWindowRect(&rect);
        ScreenToClient(&rect);
        splitter.MoveWindow(&rect);
    }
    return TRUE;
}

// DxUserInput mouse-delta helpers with the C++ names/signatures that util/DxUserInput.h declares (0046a010, 0046a130, 004672e0).
// Bodies are the byte-proved analog drafts AutoRecover_0046a010 / AutoRecover_0046a130 / AutoRecover_004672e0 (extern "C" fn_<addr>
// spellings, which no layout caller can reference), re-spelled with the declared parameter types.
// Byte status (native-asm --obj vs 2008-06 exe): sub_004672e0 IDENTICAL; sub_0046a010 and sub_0046a130 are behavioural analogs, NOT byte-exact
// (the extern "C" drafts score 54.2 / 85.3 under exact_check.py; these respellings compile to the same instruction shape).
// INFERRED: names sub_<addr> are the registry placeholders the header already uses.
#include "util/Rect.h"

void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int margin, float f)
{
    const float kx = d.x * 0.5f;
    const float ky = 0.5f * d.y;
    const float m = (float)margin;

    RBX::Rect r(G3D::Vector2(m - kx, m - ky), G3D::Vector2(kx - m, ky - m));

    G3D::Vector2 pos(c.x, c.y);
    RBX::Rect other(pos, pos);
    r.unionWith(other);

    // INFERRED: the Rect is laid out as { Vector2 min; Vector2 max; }
    const G3D::Vector2* corners = reinterpret_cast<const G3D::Vector2*>(&r);

    G3D::Vector2 v(a.x + pos.x, a.y + pos.y);
    pos = v.clamp(corners[0], corners[1]);

    float dx = v.x - pos.x;
    float dy = v.y - pos.y;

    c.x = pos.x + dx * f;
    c.y = pos.y + dy * f;

    b.x += dx;
    b.y += dy;
}

void __cdecl sub_0046a130(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
    float t = a.y + c.y;
    sub_0046a010(a, b, c, d, 6, 0.0f);
    b.y = 0.0f;
    c.y = t;
    float v = -(d.y * 0.5f - 2.0f);   // 00819bac = 0.5f, 0081c434 = 2.0f
    if (v > c.y)
        c.y = v;
}

static inline float signOf(float v)
{
    return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

// INFERRED: sign(v) is 1 / -1 / 0; the constant at 0x81c3b8 is taken as -1.0f.
G3D::Vector2& __cdecl sub_004672e0(G3D::Vector2& out, const G3D::Vector2& in, int n)
{
    out.x = in.x;
    out.y = in.y;
    out.x += signOf(in.x) * (float)n;
    out.y += signOf(in.y) * (float)n;
    return out;
}

void showSettingsDialog(CWnd* parent)
{
    if (AfxMessageBox(136, MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK) {
        CSettingsDialog dialog(parent);
        if (dialog.DoModal() == IDOK) {
            AfxMessageBox(142, MB_ICONINFORMATION);
            RBX::GlobalSettings::singleton()->saveState();
        }
    }
}

extern "C" char g_008147a4[];   // INFERRED: unnamed global at 0x008147a4 in the original
extern "C" char g_008147ac[];   // INFERRED: unnamed global at 0x008147ac in the original
extern "C" char g_0081480c[];   // INFERRED: unnamed global at 0x0081480c in the original
struct Local_0043d560 {
    void* vtbl;
    char pad[0x300]; // INFERRED: size covers offsets touched (0x20, 0x118)
};

extern "C" void* __fastcall fn_0043b400(Local_0043d560* self, int unusedEdx, int arg1, int arg2);

extern "C" Local_0043d560* __fastcall fn_0043d560(Local_0043d560* self, int unusedEdx, int arg1, int arg2)
{
    fn_0043b400(self, 0, arg1, arg2);
    // INFERRED: derived-class ctor resetting vtables (primary, +0x20, +0x118)
    *(void**)self = (void*)((int)&g_0081480c);
    *(void**)((char*)self + 0x20) = (void*)((int)&g_008147ac);
    *(void**)((char*)self + 0x118) = (void*)((int)&g_008147a4);
    return self;
}

// 2008-06 RBX::DxUserInput window helper, using the existing native declaration.
#include "util/DxUserInput.h"

namespace RBX
{
	// INFERRED: 00467380 belongs to DxUserInput, not CSettingsDialog: its caller is
	// DxUserInput::applyMouseDelta and window is the existing +0x16c CWnd member.
	bool DxUserInput::sub_00467380() const
	{
		CRect rect;
		window->GetClientRect(&rect);
		CPoint point(rect.left, rect.top);
		long x = point.x;
		long y = point.y;
		window->ClientToScreen(&point);

		if (point.x != x || point.y != y)
			return false;
		return true;
	}
}
