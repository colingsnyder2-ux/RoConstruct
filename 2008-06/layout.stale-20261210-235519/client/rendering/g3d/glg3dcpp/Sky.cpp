// 2008-06 native RBX::Sky (inactive); evidence in native-headers/v8datamodel/Sky.h.
// Verified by tests/record_native_effects.py.
#include "v8datamodel/Sky.h"

namespace RBX
{
	char sSky[] = "Sky"; // 00955bd4 (classDescriptor 005eb290)

	// Template members the shared headers only declare (same definitions as Team.cpp / DecalBases.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// Dynamic initializers 007f6e80..007f6fd0 (in this order).
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyUp("SkyboxUp", "Appearance", &Sky::skyUp, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyLf("SkyboxLf", "Appearance", &Sky::skyLf, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt("SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyBk("SkyboxBk", "Appearance", &Sky::skyBk, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyFt("SkyboxFt", "Appearance", &Sky::skyFt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyDn("SkyboxDn", "Appearance", &Sky::skyDn, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<int, 1> Sky::prop_StarCount("StarCount", "Appearance", &Sky::numStars, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> Sky::prop_CelestialBodiesShown("CelestialBodiesShown", "Appearance", &Sky::drawCelestialBodies, Reflection::PropertyDescriptor::STANDARD);

#ifdef NATIVE_SKY_PENDING
	// Needs ContentId::fromAssets(const char*) (proposal for util/ContentProvider.h).
	Sky::Sky()
		: drawCelestialBodies(true),
		  numStars(3000)
	{
		setName("Sky");

		skyUp = ContentId::fromAssets("Sky\\null_plainsky512_up.jpg");
		skyLf = ContentId::fromAssets("Sky\\null_plainsky512_lf.jpg");
		skyRt = ContentId::fromAssets("Sky\\null_plainsky512_rt.jpg");
		skyBk = ContentId::fromAssets("Sky\\null_plainsky512_bk.jpg");
		skyFt = ContentId::fromAssets("Sky\\null_plainsky512_ft.jpg");
		skyDn = ContentId::fromAssets("Sky\\null_plainsky512_dn.jpg");
	}
#endif
}

// STOPGAP, NOT BYTE-EXACT (never census): RBX::Sky::getG3DSky 005ebbb0 (1460 B). Same behaviour as the exe:
//   vector<string> filenames(6); filenames[0] = ContentProvider::getFile(skyFt); GImage::load(filenames[0]);
//   filenames[1..5] = testImage(getFile(Bk, Up, Dn, Rt, Lf), image); dir = assetFolder() + "Sky\\";
//   g3d = G3D::Sky::fromFile(NULL, dir, &filenames[0], drawCelestialBodies, 1.0, 1); g3d->setNumStars(numStars);
//   catch (GImage::Error&) -> StandardOut print(MESSAGE_WARNING 2, e.reason); fallback (sky == NULL or error) =
//   fromFile(NULL, assetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1).
// Why not exact: the exe's testImage 005eaef0 takes (const string& in esi, GImage& in edi) and returns by hidden pointer:
// a /GL register convention (same dead end as InitializeAllIcons), so the five call sites cannot be reproduced.
// testImage body here is INFERRED from the three size-compare throws in 005eaef0 (width, height, channels vs the first image).
#include "util/ContentProvider.h"
#include "util/standardout.h"
#include <GLG3D/Sky.h>
#include <G3D/GImage.h>
#include <stdexcept>
#include <string>
#include <vector>

namespace RBX
{
	static std::string testImage(const std::string& fileName, const G3D::GImage& first)
	{
		G3D::GImage image;
		image.load(fileName);
		if (image.width != first.width) throw std::runtime_error("Sky image width mismatch");
		if (image.height != first.height) throw std::runtime_error("Sky image height mismatch");
		if (image.channels != first.channels) throw std::runtime_error("Sky image channels mismatch");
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
				G3D::ReferenceCountedPointer<G3D::Sky> g3d = G3D::Sky::fromFile(NULL, directory, &filenames[0], sky->drawCelestialBodies, 1.0, 1);
				if (g3d.notNull())
					g3d->setNumStars(sky->numStars);
				return g3d;
			}
			catch (const G3D::GImage::Error& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e.reason.c_str());
			}
		}
		return G3D::Sky::fromFile(NULL, ContentProvider::singleton().assetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1);
	}
}
