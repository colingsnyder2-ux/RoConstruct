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
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" char g_0080b730[]; // INFERRED: unnamed global at 0x0080b730 in the original
// INFERRED: static BoundProp<TextureId,1> destructor frees a heap pointer member
// (global at 0x97be78), then resets a vtable pointer (global at 0x97be5c = ((int)&g_0080b730)).
// Modeled as raw globals since the BoundProp layout is not available here.
extern "C" void fn_006a067a(void* p);

struct BoundPropTexLayout
{
	void* vtbl; // at 0x97be5c
	char pad[0x18 - 4];
	void* heapPtr; // at 0x97be78
};

extern BoundPropTexLayout g_prop_SkyRt;

static void __cdecl dtor_prop_SkyRt()
{
	if (g_prop_SkyRt.heapPtr)
		fn_006a067a(g_prop_SkyRt.heapPtr);
	g_prop_SkyRt.vtbl = (void*)((int)&g_0080b730);
}

// INFERRED: RBX::VistaAPIs::~VistaAPIs (util/FileSystem.cpp); HMODULE handle at offset +4.
extern "C" void __fastcall fn_005a7770(void* self, int unusedEdx)
{
	HMODULE hModule = *reinterpret_cast<HMODULE*>(static_cast<char*>(self) + 4);
	if (hModule)
		FreeLibrary(hModule);
}

struct Local_006188e0_Base
{
};

struct Local_006188e0_Obj : virtual public Local_006188e0_Base
{
};

typedef int (Local_006188e0_Obj::*Local_006188e0_GetFn)() const;
typedef void (Local_006188e0_Obj::*Local_006188e0_SetFn)(int);

struct Local_006188e0_GetSet
{
	virtual bool isReadOnly() const = 0;
	virtual bool isWriteOnly() const = 0;
	virtual int getValue(const void*) const = 0;
	virtual void setValue(void*, const int&) const = 0;
};

struct Local_006188e0_GetSetImpl : public Local_006188e0_GetSet
{
	Local_006188e0_GetFn get;
	Local_006188e0_SetFn set;

	Local_006188e0_GetSetImpl(Local_006188e0_GetFn g, Local_006188e0_SetFn s) : Local_006188e0_GetSet(), get(g), set(s)
	{
	}

	static void* operator new(unsigned int sz) { return ::operator new(sz); }

	static void operator delete(void*) {}

	virtual bool isReadOnly() const { return false; }

	virtual bool isWriteOnly() const { return false; }

	virtual int getValue(const void* o) const { return (((const Local_006188e0_Obj*)o)->*get)(); }

	virtual void setValue(void* o, const int& v) const { (((Local_006188e0_Obj*)o)->*set)(v); }
};

struct Local_006188e0_AutoPtr
{
	Local_006188e0_GetSet* _Myptr;

	Local_006188e0_AutoPtr* set(Local_006188e0_GetSet* p)
	{
		_Myptr = p;
		return this;
	}
};

extern "C" Local_006188e0_AutoPtr* fn_006188e0(
    Local_006188e0_AutoPtr* __restrict out, Local_006188e0_GetFn get, Local_006188e0_SetFn set)
{
	int volatile dummy = 0;
	return out->set(new Local_006188e0_GetSetImpl(get, set));
}

// INFERRED: 0x009329e0 is the type_info object of the stored functor type
// (boost::function-style functor manager for a trivially copyable 8-byte functor).
extern "C" const std::type_info g_typeinfo_009329e0;

// INFERRED: arguments are (in, out, op) with op: 0 = clone, 1 = move/no-op,
// 2 = check type (in holds a type_info*), 3 = get type.
extern "C" void fn_0045c410(void** in, void** out, int op)
{
	if (op == 3)
	{
		*(const std::type_info**)out = &g_typeinfo_009329e0;
		return;
	}
	if (op == 0)
	{
		if (out)
		{
			out[0] = in[0];
			out[1] = in[1];
		}
		return;
	}
	if (op == 1)
		return;

	const std::type_info* t = (const std::type_info*)in[0];
	if (*t == g_typeinfo_009329e0)
		in[0] = out;
	else
		in[0] = 0;
}

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

// One explicit instantiation per class (getCreator() is public; creator is private): it instantiates that class's creator object, initializer and atexit destructor.

// INFERRED: minimal libjpeg 6b decompress struct layout; only fields this function touches.
struct jpeg_decompress_struct_min
{
	struct Err
	{
		void* pad[2];
	}* err; // +0x00

	struct Mem
	{
		void* a;
		void* b;
		unsigned char**(__cdecl* alloc_sarray)(void*, int, unsigned, unsigned);
	}* mem; // +0x04

	char pad0[0x58 - 8];
	unsigned output_height_dummy; // +0x58 (image_height region)
	char pad1[0x68 - 0x5C];
	unsigned output_width;  // +0x68
	unsigned output_height; // +0x6c
	unsigned output_components;
	char pad2[0x1b0 - 0x74];
};

struct GImageMin
{
	int vtbl_pad;
	unsigned char* _byte;
	int width;
	int height;
	int channels;
};
struct BinaryInputMin;

extern "C" void* __cdecl jpeg_std_error(void* err);
extern "C" void __cdecl jpeg_CreateDecompress(void* cinfo, int version, int size);
extern "C" void __cdecl fn_0050ad20(void* cinfo, unsigned char* data, int len);
extern "C" int __cdecl jpeg_read_header(void* cinfo, int require_image);
extern "C" int __cdecl jpeg_start_decompress(void* cinfo);
extern "C" unsigned __cdecl jpeg_read_scanlines(void* cinfo, unsigned char** rows, unsigned n);
extern "C" int __cdecl jpeg_finish_decompress(void* cinfo);
extern "C" int __cdecl jpeg_destroy_compress(int a1);
extern "C" std::string* __fastcall fn_0050aa30(BinaryInputMin* self, int unusedEdx, std::string* out);
extern "C" void __fastcall fn_004728b0(void* self, int unusedEdx, const std::string* a, const std::string* b);

extern "C" void __fastcall fn_0050cb40(GImageMin* self, int unusedEdx, BinaryInputMin* input)
{
	// INFERRED: this is GImage::decodeJPEG; BinaryInput layout (length +0x34/+0x38, data +0x40) from disassembly.
	char* in = (char*)input;
	jpeg_decompress_struct_min cinfo;
	char errmgr[0x80];
	int row = 0;

	self->channels = 3;
	cinfo.err = (jpeg_decompress_struct_min::Err*)jpeg_std_error(errmgr);
	jpeg_CreateDecompress(&cinfo, 62, 0x1b0);

	unsigned hi = *(unsigned*)(in + 0x34);
	int len = *(int*)(in + 0x38);
	if (hi != 0)
	{
		throw std::exception("Cannot getCArray for a huge file");
	}
	fn_0050ad20(&cinfo, *(unsigned char**)(in + 0x40), len);
	jpeg_read_header(&cinfo, 1);
	jpeg_start_decompress(&cinfo);

	self->width = cinfo.output_width;
	self->height = cinfo.output_height;
	self->_byte = (unsigned char*)G3D::System::malloc(cinfo.output_height * cinfo.output_width * 3);

	int rowStride = cinfo.output_components * cinfo.output_height;
	unsigned char** buffer = cinfo.mem->alloc_sarray(&cinfo, 1, rowStride, 1);

	while (cinfo.output_width < cinfo.output_height)
	{
		switch (cinfo.output_components)
		{
		case 1: {
			jpeg_read_scanlines(&cinfo, buffer, 1);
			unsigned char* d = self->_byte + row * 3;
			unsigned char* e = d + self->width * 3;
			unsigned char* s = buffer[0];
			for (; d < e; d += 3, ++s)
			{
				d[0] = *s;
				d[1] = *s;
				d[2] = *s;
			}
			break;
		}
		case 3: {
			unsigned char* rows[1] = {self->_byte + row};
			jpeg_read_scanlines(&cinfo, rows, 1);
			break;
		}
		case 4: {
			jpeg_read_scanlines(&cinfo, buffer, 1);
			unsigned char* d = self->_byte + row * 3;
			unsigned char* e = d + self->width * 3;
			unsigned char* s = buffer[0];
			for (; d < e; d += 3, s += 4)
			{
				d[0] = s[0];
				d[1] = s[1];
				d[2] = s[2];
			}
			break;
		}
		default: {
			std::string msg("Unexpected number6 of channels.");
			std::string fname;
			fn_0050aa30(input, 0, &fname);
			char err[0x40];
			fn_004728b0(err, 0, &msg, &fname);
			throw err;
		}
		}
		row += rowStride;
	}

	jpeg_finish_decompress(&cinfo);
	jpeg_destroy_compress((int)&cinfo);
}

// INFERRED: layout from the disassembly; [+4] is a 32-bit element buffer and [+8] is the row stride.
struct Grid2D
{
	int pad0;
	int* data;
	int stride;
};

extern "C" void fn_0050d3a0(Grid2D* g, int x, int y, int value)
{
	g->data[g->stride * y + x] = value;
}

// INFERRED: color lerp, out[i] = (int)(a[i]*(1-t)) + b[i]*t per byte; signature from stack usage.
extern "C" void fn_0050d3c0(unsigned char* out, unsigned int a, unsigned int b, float t)
{
	float s = 1.0f - t;
	out[0] = (unsigned char)((float)(int)((a & 0xff) * s) + (b & 0xff) * t);
	out[1] = (unsigned char)((float)(int)(((a >> 8) & 0xff) * s) + ((b >> 8) & 0xff) * t);
	out[2] = (unsigned char)((float)(int)(((a >> 16) & 0xff) * s) + ((b >> 16) & 0xff) * t);
	out[3] = (unsigned char)((float)(int)((a >> 24) * s) + (b >> 24) * t);
}

template const RBX::ICreator& RBX::FactoryProduct<RBX::Accoutrement, RBX::Instance, RBX::sAccoutrement>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::Backpack, RBX::Hopper, RBX::sBackpack>::getCreator();
template const RBX::ICreator& RBX::FactoryProduct<RBX::BodyAngularVelocity, RBX::BodyMover,
    RBX::sBodyAngularVelocity>::getCreator();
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
