// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "DataModelLockInline.h"
#include "CPropertyGridItemBrickColor.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"

template<>
bool XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::readValue()
{
	return GetBool() ? true : false;
}

template<>
void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::displayValue(
    const bool& value)
{
	SetBool(value);
}

typedef XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >
    Color3ItemBase;

template<>
G3D::Color3 Color3ItemBase::readValue()
{
	COLORREF c = GetColor();
	const float scale = 1.0f / 255.0f;
	return G3D::Color3(GetRValue(c) * scale, GetGValue(c) * scale, GetBValue(c) * scale);
}

template<>
void Color3ItemBase::displayValue(const G3D::Color3& value)
{
	SetColor(RGB((BYTE)(value.r * 255.0), (BYTE)(value.g * 255.0), (BYTE)(value.b * 255.0)));
}

typedef XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> > BoolItemT;

template<>
void BoolItemT::writeValue(RBX::Instance* instance, const bool& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

template bool BoolItemT::emptyValue();

template XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::XItem(
    const RBX::Reflection::EnumPropertyDescriptor*, CPropGrid*);

template<>
void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::displayValue(
    const float& value)
{
	char text[32];
	sprintf(text, "%.3g", value);
	SetValue(CString(text));
}

template<>
void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::displayValue(const int& value)
{
	char text[32];
	sprintf(text, "%d", value);
	SetValue(CString(text));
}

template<>
float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::readValue()
{
	float value;
	if (RBX::StringConverter<float>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return 0.0f;
}

template<>
int XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::readValue()
{
	int value;
	if (RBX::StringConverter<int>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return 0;
}

template class XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >;

// dd: definition dropped, defined in Fn_00437a20.obj: CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)

void CPropertyGridItemBrickColor::SetColor(COLORREF clr)
{
	m_clrValue = clr;
	CXTPPropertyGridItem::SetValue(brickColorName(clr));
}

CPropertyGridItemBrickColor::CPropertyGridItemBrickColor(CString strCaption, COLORREF clr)
    : CXTPPropertyGridItemColor(strCaption, clr)
{
	m_nFlags = xtpGridItemHasComboButton;
	SetColor(clr);
	m_strDefaultValue = m_strValue;
}

COLORREF CPropertyGridItemBrickColor::brickColorRef(CString strName)
{
	G3D::Color3uint8 color = RBX::BrickColor::parse(strName).color3uint8();
	return RGB(color.r, color.g, color.b);
}

void CPropertyGridItemBrickColor::SetValue(CString strValue)
{
	if (strValue != _T(""))
	{
		SetColor(brickColorRef(strValue));
	}
	else
	{
		m_clrValue = (COLORREF)-1;
		CXTPPropertyGridItem::SetValue(_T(""));
	}
}

void CPropertyGridItemBrickColor::OnInplaceButtonDown(CXTPPropertyGridInplaceButton* pButton)
{
	if (m_pGrid->SendNotifyMessage(XTP_PGN_INPLACEBUTTONDOWN, (LPARAM)pButton) == TRUE)
		return;
	if (!OnRequestEdit())
		return;

	CRect rcItem = GetItemRect();
	m_pGrid->ClientToScreen(&rcItem);
	rcItem.left = rcItem.right - 158;

	CXTPPopupBar* pPopup =
	    CXTPPopupToolBar::CreatePopupToolBar(0); // 006ee720 (CreateObject of CXTPPopupToolBar 0097e038)
	CRobloxControlColorSelector* pSelector = new CRobloxControlColorSelector;
	pPopup->GetControls()->Add(pSelector, 0);
	if (GetValue() != _T(""))
		pSelector->SetColor(GetColor());

	if (CXTPCommandBars::TrackPopupMenu(
	        pPopup, TPM_RIGHTALIGN | TPM_NONOTIFY, rcItem.right, rcItem.bottom, AfxGetMainWnd()) &&
	    pSelector->m_bColorPicked)
		OnValueChanged(brickColorName(pSelector->GetColor()));
	pPopup->InternalRelease();
}

CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)
{
	const float scale = 1.0f / 255.0f;
	RBX::BrickColor color =
	    RBX::BrickColor::closest(G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale, GetBValue(clr) * scale));
	return color.name().c_str();
}
