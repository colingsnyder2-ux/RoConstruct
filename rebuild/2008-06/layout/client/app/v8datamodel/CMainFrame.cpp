// =============================================================================
// CMainFrame.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CMainFrame.cpp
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

#include "CMainFrame.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"
#include <G3D/Color3uint8.h>
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/PartInstance.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"
#include "util/Object.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/FlagStand.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"

namespace RBX
{
	extern Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint;

	template<>
	template<>
	inline boost::shared_ptr<Hat> __cdecl Creatable<Instance>::create<Hat>()
	{
		return boost::shared_ptr<Hat>(new Hat(), Creatable<Instance>::Deleter());
	}

	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Camera::CameraType (RBX::Camera::*)() const,
	void (RBX::Camera::*)(RBX::Camera::CameraType),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Camera::CameraType (RBX::Camera::*)() const,
	void (RBX::Camera::*)(RBX::Camera::CameraType const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Camera::CameraType (RBX::Camera::*)(),
	void (RBX::Camera::*)(RBX::Camera::CameraType),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Camera::CameraType (RBX::Camera::*)(),
	void (RBX::Camera::*)(RBX::Camera::CameraType const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

// Isolated ABI trial. Requires the 2008 property descriptor candidate header;
// do not include in the live client until descriptor construction and slots agree.

static __forceinline RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
	RBX::HistoryRecord::iterator it = record->find(instance);
	return it != record->end() ? &it->second : NULL;
}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement,
	RBX::sHat>::Creator::create() const;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::sCamera>();
template void RBX::Name::callDoDeclare<RBX::sFlagStand>();
template class RBX::Reflection::EnumPropDescriptor<class RBX::Camera,enum RBX::Camera::CameraType>;

boost::shared_ptr<RBX::DataModel> getActiveDataModel();

void CMainFrame::handle_431260(NMHDR* notification, LRESULT* result)
{
    CRobloxControlColorSelector* control = static_cast<CRobloxControlColorSelector*>(
        reinterpret_cast<NMXTPCONTROL*>(notification)->pControl);
    G3D::Color3uint8 color;
    color.r = GetRValue(control->GetColor());
    color.g = GetGValue(control->GetColor());
    color.b = GetBValue(control->GetColor());
    RBX::FillTool::color.set(RBX::BrickColor::closest(color));
    if (getActiveDataModel()) {
        RBX::DataModel::Lock lock(getActiveDataModel());
        RBX::Verb* verb = getActiveDataModel()->getVerb("FillTool");
        verb->doIt(getActiveDataModel().get());
    }
    *result = TRUE;
}
