// =============================================================================
// CInsertObjectDialog.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CInsertObjectDialog.cpp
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
