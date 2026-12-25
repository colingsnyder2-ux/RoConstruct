// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Sky.h"
#include <GLG3D/Sky.h>
#include "reflection/reflection.inl"
#include <stdlib.h>

namespace RBX
{
	extern char sSky[]; // 00955bd4 (classDescriptor 005eb290)

	// testImage body here is INFERRED from the three size-compare throws in 005eaef0 (width, height, channels vs the first image).

	static std::string testImage(const std::string& fileName, const G3D::GImage& first)
	{
		G3D::GImage image;
		image.load(fileName);
		if (image.width != first.width)
			throw std::runtime_error("Sky image width mismatch");
		if (image.height != first.height)
			throw std::runtime_error("Sky image height mismatch");
		if (image.channels != first.channels)
			throw std::runtime_error("Sky image channels mismatch");
		return fileName;
	}

	G3D::ReferenceCountedPointer<G3D::Sky> Sky::getG3DSky(Sky* sky)
	{
		if (sky)
		{
			try
			{
				std::vector<std::string> filenames(6);
				{
					ContentProvider& cp = ContentProvider::singleton();
					filenames[0] = cp.getFile(sky->skyFt);
					G3D::GImage image;
					image.load(filenames[0]);
					filenames[1] = testImage(cp.getFile(sky->skyBk), image);
					filenames[2] = testImage(cp.getFile(sky->skyUp), image);
					filenames[3] = testImage(cp.getFile(sky->skyDn), image);
					filenames[4] = testImage(cp.getFile(sky->skyRt), image);
					filenames[5] = testImage(cp.getFile(sky->skyLf), image);
				}
				std::string directory = ContentProvider::singleton().assetFolder() + "Sky\\";
				G3D::ReferenceCountedPointer<G3D::Sky> g3d =
				    G3D::Sky::fromFile(NULL, directory, &filenames[0], sky->drawCelestialBodies, 1.0, 1);
				if (g3d.notNull())
					g3d->setNumStars(sky->numStars);
				return g3d;
			}
			catch (const G3D::GImage::Error& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e.reason.c_str());
			}
		}
		return G3D::Sky::fromFile(
		    NULL, ContentProvider::singleton().assetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1);
	}

	char sSky[] = "Sky";

	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyUp(
	    "SkyboxUp", "Appearance", &Sky::skyUp, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyLf(
	    "SkyboxLf", "Appearance", &Sky::skyLf, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt(
	    "SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyBk(
	    "SkyboxBk", "Appearance", &Sky::skyBk, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyFt(
	    "SkyboxFt", "Appearance", &Sky::skyFt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyDn(
	    "SkyboxDn", "Appearance", &Sky::skyDn, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<int, 1> Sky::prop_StarCount(
	    "StarCount", "Appearance", &Sky::numStars, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> Sky::prop_CelestialBodiesShown(
	    "CelestialBodiesShown", "Appearance", &Sky::drawCelestialBodies, Reflection::PropertyDescriptor::STANDARD);

}

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Sky, RBX::Instance, RBX::sSky>::Creator::create()
    const;

namespace RBX
{
	Sky::Sky() : drawCelestialBodies(true), numStars(3000)
	{
		setName("Sky");

		skyUp = ContentId::fromAssets("Sky\\null_plainsky512_up.jpg");
		skyLf = ContentId::fromAssets("Sky\\null_plainsky512_lf.jpg");
		skyRt = ContentId::fromAssets("Sky\\null_plainsky512_rt.jpg");
		skyBk = ContentId::fromAssets("Sky\\null_plainsky512_bk.jpg");
		skyFt = ContentId::fromAssets("Sky\\null_plainsky512_ft.jpg");
		skyDn = ContentId::fromAssets("Sky\\null_plainsky512_dn.jpg");
	}
}

extern "C" void* __fastcall stopgapD_005b15c0(void* self, void*, int flags)
{ // orig base dtor 005b0da0
	if (flags & 1)
		free(self);
	return self;
}

extern "C" void* __fastcall stopgapD_005b6e20(void* self, void*, int flags)
{ // orig base dtor 005b6a40
	if (flags & 1)
		free(self);
	return self;
}

extern "C" void* __fastcall stopgapD_005e1de0(void* self, void*)
{
	return self;
}

extern "C" void* stopgapD_005a3050(void)
{
	return 0;
}

extern "C" void __fastcall stopgapD_00699c60(void*, void*, int, int, int, int) {}

extern "C" void __fastcall stopgapD_0065a5d0(void*, void*, int, int, int, int, int) {}

extern "C" void stopgapD_007fb770(void) {}

extern "C" void stopgapD_007fcac0(void) {}

extern "C" void stopgapD_007ff500(void) {}

// ---- Sky prop_SkyRt atexit destructors: orig: if(p=prop.ptr) free(p); prop.vtable = 0x80b730 (base BoundProp vtbl).
// INFERRED: layout {vtbl@+0, ..., ptr@+0x18} from disasm (e.g. 976198/9761b0). Operates on a dummy, not the real static.
struct StopgapSkyProp
{
	void* vtbl;
	char pad[0x14];
	void* ptr;
};

static StopgapSkyProp g_stopgapSkyProp = {0};

static void stopgapSkyDtor()
{
	if (g_stopgapSkyProp.ptr)
	{
		free(g_stopgapSkyProp.ptr);
		g_stopgapSkyProp.ptr = 0;
	}
}

extern "C" void stopgapD_007fdd90(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007fe0b0(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007ff340(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007ff3c0(void)
{
	stopgapSkyDtor();
}

extern "C" void stopgapD_007ff400(void)
{
	stopgapSkyDtor();
}

// ALIAS: @fn_005b15c0@12=@stopgapD_005b15c0@12
// ALIAS: @fn_005b6e20@12=@stopgapD_005b6e20@12
// ALIAS: @fn_005e1de0@8=@stopgapD_005e1de0@8
// ALIAS: _fn_005a3050=_stopgapD_005a3050
// ALIAS: @fn_00699c60@24=@stopgapD_00699c60@24
// ALIAS: _fn_007fb770=_stopgapD_007fb770
// ALIAS: _fn_007fcac0=_stopgapD_007fcac0
// ALIAS: _fn_007ff500=_stopgapD_007ff500
// Sky: one distinct wanted spelling (not currently in unresolved.json); five addresses cannot share one name, bind to first.
// ALIAS: ??__F?prop_SkyRt@Sky@RBX@@2V?$BoundProp@VTextureId@RBX@@$00@Reflection@2@A@@YAXXZ=_stopgapD_007fdd90
