// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "CInsertObjectDialog.h"
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "v8datamodel/DataModel.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"
#include <boost/bind.hpp>

#include <algorithm>

IMPLEMENT_DYNAMIC(CInsertObjectDialog, CDialog)

BEGIN_MESSAGE_MAP(CInsertObjectDialog, CDialog)
ON_NOTIFY(NM_DBLCLK, 1000, &CInsertObjectDialog::OnNMDblclk)
END_MESSAGE_MAP()

CInsertObjectDialog::CInsertObjectDialog(boost::shared_ptr<RBX::Instance> parent, CWnd* parentWindow)
	: CDialog(parent ? 107 : 214, parentWindow),
	parent(parent),
	className("")
{
}

CInsertObjectDialog::~CInsertObjectDialog() {}

BOOL CInsertObjectDialog::OnInitDialog()
{
	CDialog::OnInitDialog();
	list.SetFocus();
	return FALSE;
}

void CInsertObjectDialog::OnNMDblclk(NMHDR*, LRESULT* result)
{
	OnOK();
	*result = 0;
}

int CALLBACK CInsertObjectDialog::compareItems(LPARAM first, LPARAM second, LPARAM)
{
	return RBX::Name::compare(
		const_cast<RBX::Name&>(reinterpret_cast<RBX::Instance*>(first)->getClassName()),
		const_cast<RBX::Name&>(reinterpret_cast<RBX::Instance*>(second)->getClassName()));
}

void CInsertObjectDialog::DoDataExchange(CDataExchange* exchange)
{
	DDX_Control(exchange, 1000, list);
	if (exchange->m_bSaveAndValidate) {
		POSITION position = list.GetFirstSelectedItemPosition();
		if (position) {
			int item = list.GetNextSelectedItem(position);
			className = list.GetItemText(item, 0);
			selected = RBX::shared_from(reinterpret_cast<RBX::Instance*>(list.GetItemData(item)));
		}
	} else if (list.GetItemCount() == 0) {
		list.SetView(LV_VIEW_LIST);
		list.ModifyStyle(0, LVS_ALIGNLEFT);
		list.SetImageList(&images, LVSIL_SMALL);
		addClasses(&RBX::Reflection::ClassDescriptor::rootDescriptor());
		list.SortItems(&CInsertObjectDialog::compareItems, 0);
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<boost::shared_ptr<RBX::Instance> > >;
