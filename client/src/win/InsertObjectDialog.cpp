// InsertObjectDialog.cpp
// Insert Object dialog: populates creatable class tree and inserts selected instance.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CInsertObjectDialog.h"
#include "RobloxResource.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/InstanceAncestry.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"

namespace RBX
{
	// True if the name is missing or the null name.
	static int isNullName(const Name* name)
	{
		if (!name || name == &Name::getNullName())
			return 1;
		return 0;
	}

	// Orders names by their text; the null name sorts before every other one.
	int Name::compare(const Name& first, const Name& second)
	{
		if (isNullName(&first))
			return int(bool(static_cast<unsigned char>(isNullName(&second)))) - 1;

		if (isNullName(&second))
			return int(!bool(static_cast<unsigned char>(isNullName(&first))));

		if (&first == &second)
			return 0;

		return first.name.compare(second.name);
	}
}

IMPLEMENT_DYNAMIC(CInsertObjectDialog, CDialog)

BEGIN_MESSAGE_MAP(CInsertObjectDialog, CDialog)
ON_NOTIFY(NM_DBLCLK, IDC_OBJECTLIST, &CInsertObjectDialog::OnNMDblclk)
END_MESSAGE_MAP()

CInsertObjectDialog::CInsertObjectDialog(boost::shared_ptr<RBX::Instance> parent, CWnd* parentWindow)
    : CDialog(parent ? IDD_INSERTOBJECT : IDD_INSERTSERVICE, parentWindow),
      parent(parent),
      className("")
{
}

CInsertObjectDialog::~CInsertObjectDialog() {}

// Focuses the class list when the dialog opens.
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
	return RBX::Name::compare(reinterpret_cast<RBX::Instance*>(first)->getClassName(),
	    reinterpret_cast<RBX::Instance*>(second)->getClassName());
}

// Reads the chosen class name and instance from the list.
void CInsertObjectDialog::DoDataExchange(CDataExchange* exchange)
{
	DDX_Control(exchange, IDC_OBJECTLIST, list);
	if (exchange->m_bSaveAndValidate)
	{
		POSITION position = list.GetFirstSelectedItemPosition();
		if (position)
		{
			int item = list.GetNextSelectedItem(position);
			className = list.GetItemText(item, 0);
			selected = RBX::shared_from(reinterpret_cast<RBX::Instance*>(list.GetItemData(item)));
		}
	}
	else if (list.GetItemCount() == 0)
	{
		list.SetView(LV_VIEW_LIST);
		list.ModifyStyle(0, LVS_ALIGNLEFT);
		list.SetImageList(&images, LVSIL_SMALL);
		addClasses(&RBX::Reflection::ClassDescriptor::rootDescriptor());
		list.SortItems(&CInsertObjectDialog::compareItems, 0);
	}
}

// Adds a class and its subclasses to the list if their metadata allows showing them.
void CInsertObjectDialog::addClasses(const RBX::Reflection::ClassDescriptor* descriptor)
{
	if (descriptor->name != RBX::Name::declare<RBX::sDataModel>())
	{
		RBX::Reflection::Metadata::Class* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor, false);
		AuthoringSettings& settings = AuthoringSettings::singleton();
		bool show = metadata && (!metadata->deprecated || settings.showDepricatedObjects) &&
		            (!metadata->preliminary || settings.showPreliminaryObjects) && metadata->browsable;
		if (show)
		{
			boost::shared_ptr<RBX::Instance> instance;
			try
			{
				instance = RBX::AbstractFactoryProduct<RBX::Instance>::create(descriptor->name);
			}
			catch (std::exception&)
			{
			}
			if (instance)
			{
				bool allowed;
				if (parent)
					allowed = instance->canSetParent(parent.get());
				else
					allowed = dynamic_cast<RBX::Service*>(instance.get()) != NULL;
				if (allowed)
				{
					instances.push_back(instance);
					int image = metadata->getImageIndex();
					const char* label = descriptor->name.c_str();
					int item = list.InsertItem(LVIF_TEXT | LVIF_IMAGE, 0, label, 0, 0, image, 0);
					list.SetItem(item, 0, LVIF_PARAM, NULL, 0, 0, 0, reinterpret_cast<LPARAM>(instance.get()));
					if (descriptor->name.name.compare(className) == 0)
						list.SetItemState(item, LVIS_SELECTED, LVIS_SELECTED);
				}
			}
		}
	}
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
	    boost::bind(&CInsertObjectDialog::addClasses, this, _1));
}
