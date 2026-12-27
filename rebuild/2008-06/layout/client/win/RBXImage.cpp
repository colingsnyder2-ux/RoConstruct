// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppLeaves2008/RBXImage2008.h"
#include <atlbase.h>
#include <G3D/System.h>
#include <windows.h>
#include <typeinfo>
#include "v8datamodel/Accoutrement.h"
#include "v8tree/Instance.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "reflection/Metadata.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Feature.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Rocket.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Visit.h"
#include "util/Object.inl"

RBXImage::RBXImage() throw()
{
	m_hBitmap = NULL;
	m_pBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nPitch = 0;
	m_nBPP = 0;
	m_bIsDIBSection = false;
	m_bHasAlphaChannel = false;
	m_iTransparentColor = -1;
	m_hDC = NULL;
	m_nDCRefCount = 0;
	m_hOldBitmap = NULL;
}

RBXImage::~RBXImage() throw()
{
	Destroy();
}

void* RBXImage::GetPixelAddress(int x, int y) throw()
{
	return (void*)(((m_nBPP * x) / 8) + (m_nPitch * y) + (int)m_pBits);
}

RBXImage::operator HBITMAP() const throw()
{
	return m_hBitmap;
}

int RBXImage::GetWidth() const throw()
{
	return m_nWidth;
}

BOOL RBXImage::Create(int nWidth, int nHeight, int nBPP, DWORD dwFlags) throw()
{
	return CreateEx(nWidth, nHeight, nBPP, BI_RGB, NULL, dwFlags);
}

BOOL RBXImage::CreateEx(
    int nWidth, int nHeight, int nBPP, DWORD eCompression, const DWORD* pdwBitfields, DWORD dwFlags) throw()
{
	USES_ATL_SAFE_ALLOCA;
	LPBITMAPINFO pbmi;
	HBITMAP hBitmap;

	pbmi = (LPBITMAPINFO)_ATL_SAFE_ALLOCA(
	    sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * 256, _ATL_SAFE_ALLOCA_DEF_THRESHOLD);
	if (pbmi == NULL)
		return FALSE;

	memset(&pbmi->bmiHeader, 0, sizeof(pbmi->bmiHeader));
	pbmi->bmiHeader.biSize = sizeof(pbmi->bmiHeader);
	pbmi->bmiHeader.biWidth = nWidth;
	pbmi->bmiHeader.biHeight = nHeight;
	pbmi->bmiHeader.biPlanes = 1;
	pbmi->bmiHeader.biBitCount = USHORT(nBPP);
	pbmi->bmiHeader.biCompression = eCompression;
	if (nBPP <= 8)
	{
		memset(pbmi->bmiColors, 0, 256 * sizeof(RGBQUAD));
	}
	else
	{
		if (eCompression == BI_BITFIELDS)
		{
			memcpy(pbmi->bmiColors, pdwBitfields, 3 * sizeof(DWORD));
		}
	}

	hBitmap = ::CreateDIBSection(NULL, pbmi, DIB_RGB_COLORS, &m_pBits, NULL, 0);
	if (hBitmap == NULL)
	{
		return FALSE;
	}

	Attach(hBitmap, (nHeight < 0) ? DIBOR_TOPDOWN : DIBOR_BOTTOMUP);

	if (dwFlags & createAlphaChannel)
	{
		m_bHasAlphaChannel = true;
	}

	return TRUE;
}

void RBXImage::UpdateBitmapInfo(DIBOrientation eOrientation)
{
	DIBSECTION dibsection;
	int nBytes;

	nBytes = ::GetObject(m_hBitmap, sizeof(DIBSECTION), &dibsection);
	if (nBytes == sizeof(DIBSECTION))
	{
		m_bIsDIBSection = true;
		m_nWidth = dibsection.dsBmih.biWidth;
		m_nHeight = abs(dibsection.dsBmih.biHeight);
		m_nBPP = dibsection.dsBmih.biBitCount;
		m_nPitch = ComputePitch(m_nWidth, m_nBPP);
		m_pBits = dibsection.dsBm.bmBits;
		if (eOrientation == DIBOR_DEFAULT)
		{
			eOrientation = (dibsection.dsBmih.biHeight > 0) ? DIBOR_BOTTOMUP : DIBOR_TOPDOWN;
		}
		if (eOrientation == DIBOR_BOTTOMUP)
		{
			m_pBits = LPBYTE(m_pBits) + ((m_nHeight - 1) * m_nPitch);
			m_nPitch = -m_nPitch;
		}
	}
	else
	{
		// Non-DIBSection
		m_bIsDIBSection = false;
		m_nWidth = dibsection.dsBm.bmWidth;
		m_nHeight = dibsection.dsBm.bmHeight;
		m_nBPP = dibsection.dsBm.bmBitsPixel;
		m_nPitch = 0;
		m_pBits = 0;
	}
	m_iTransparentColor = -1;
	m_bHasAlphaChannel = false;
}

#pragma float_control(precise, on, push)
namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.

template const RBX::ICreator& RBX::FactoryProduct<RBX::Accoutrement, RBX::Instance, RBX::sAccoutrement>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Backpack, RBX::Hopper, RBX::sBackpack>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyColors, RBX::CharacterAppearance,
    RBX::sBodyColors>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyForce, RBX::BodyMover, RBX::sBodyForce>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyGyro, RBX::BodyMover, RBX::sBodyGyro>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyPosition, RBX::BodyMover, RBX::sBodyPosition>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyThrust, RBX::BodyMover, RBX::sBodyThrust>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyVelocity, RBX::BodyMover, RBX::sBodyVelocity>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Camera, RBX::Instance, RBX::sCamera>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance,
    RBX::sChangeHistoryService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Class, RBX::Reflection::Metadata::Item,
    RBX::Reflection::Metadata::sClass>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Classes, RBX::Instance,
    RBX::Reflection::Metadata::sClasses>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance, RBX::sClickDetector>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Clothing, RBX::CharacterAppearance,
    RBX::sClothing>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ControllerService, RBX::Instance,
    RBX::sControllerService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::DebrisService, RBX::Instance, RBX::sDebrisService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item,
    RBX::sDebugSettings>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Events, RBX::Reflection::Metadata::Members,
    RBX::Reflection::Metadata::sEvents>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Explosion, RBX::Instance, RBX::sExplosion>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::FlagStandService, RBX::Instance,
    RBX::sFlagStandService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::FlagStand, RBX::PartInstance, RBX::sFlagStand>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Flag, RBX::Tool, RBX::sFlag>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ForceField, RBX::Instance, RBX::sForceField>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Functions,
    RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sFunctions>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::GameSettings, RBX::GlobalSettings::Item,
    RBX::sGameSettings>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::GeometryService, RBX::Instance,
    RBX::sGeometryService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, RBX::sHat>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::HopperBin, RBX::BackpackItem, RBX::sHopperBin>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Humanoid, RBX::Instance, RBX::sHumanoid>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LegacyHopperService, RBX::Hopper,
    RBX::sLegacyHopperService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Lighting, RBX::Instance, RBX::sLighting>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::LocalScript, RBX::Script, RBX::sLocalScript>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Member, RBX::Reflection::Metadata::Item,
    RBX::Reflection::Metadata::sMember>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance, RBX::sModel>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Motor, RBX::JointInstance, RBX::sMotor>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ObjectValue, RBX::Instance, RBX::sObjectValue>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Pants, RBX::Clothing, RBX::sPants>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::PartInstance, RBX::PVInstance, RBX::sPart>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Reflection::Metadata::Properties,
    RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sProperties>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Rocket, RBX::BodyMover, RBX::sRocket>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ScriptContext, RBX::Instance, RBX::sScriptContext>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Script, RBX::Instance, RBX::sScript>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Seat, RBX::PartInstance, RBX::sSeat>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::ShirtGraphic, RBX::CharacterAppearance,
    RBX::sShirtGraphic>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Shirt, RBX::Clothing, RBX::sShirt>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance, RBX::sSkin>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Sky, RBX::Instance, RBX::sSky>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::SpawnLocation, RBX::PartInstance,
    RBX::sSpawnLocation>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance,
    RBX::sSpawnerService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::SpecialShape, RBX::Instance, RBX::sSpecialShape>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::StarterPackService, RBX::Hopper,
    RBX::sStarterPackService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Teams, RBX::Instance, RBX::sTeams>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::TimerService, RBX::Instance, RBX::sTimerService>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Tool, RBX::BackpackItem, RBX::sTool>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance,
    RBX::sVelocityMotor>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::getCreator();
#pragma float_control(pop)
