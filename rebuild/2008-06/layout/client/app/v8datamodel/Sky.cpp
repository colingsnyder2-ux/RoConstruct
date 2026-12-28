// Sky.cpp
// The Sky instance: six skybox images and the renderer sky built from them.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Sky.h"
#include <GLG3D/Sky.h>
#include "v8tree/ServiceFind.h"

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string originalAssetFolder(); // 0055c4c0
	}
	// INFERRED: testImage body from the three size-compare throws in 005eaef0 (width, height, channels vs the
	// first image).

	// Loads an image and checks it matches the first face's size and channels.
	static std::string testImage(const std::string& fileName, const G3D::GImage& first)
	{
		G3D::GImage image;
		image.load(fileName);
		if (image.width != first.width)
			throw std::runtime_error("skybox images have different widths");
		if (image.height != first.height)
			throw std::runtime_error("skybox images have different heights");
		if (image.channels != first.channels)
			throw std::runtime_error("skybox images have different numbers of channels");
		return fileName;
	}

	// Builds the G3D sky from the six face images, or a default if that fails.
	G3D::ReferenceCountedPointer<G3D::Sky> Sky::getG3DSky(Sky* sky)
	{
		if (sky)
		{
			try
			{
				std::vector<std::string> storage(6);
				std::string* filenames = &storage[0];
				{
					filenames[0] = ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyFt);
					G3D::GImage image;
					image.load(filenames[0]);
					filenames[1] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyBk), image);
					filenames[2] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyUp), image);
					filenames[3] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyDn), image);
					filenames[4] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyRt), image);
					filenames[5] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyLf), image);
				}
				std::string directory = LDraw2Lua::originalAssetFolder() + "Sky\\";
				G3D::ReferenceCountedPointer<G3D::Sky> g3d =
				    G3D::Sky::fromFile(NULL, directory, filenames, sky->drawCelestialBodies, 1.0, 1);
				if (g3d.notNull())
					g3d->setNumStars(sky->numStars);
				return g3d;
			}
			catch (const G3D::GImage::Error& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e.reason.c_str());
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e);
			}
		}
		return G3D::Sky::fromFile(
		    NULL, LDraw2Lua::originalAssetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1);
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

	// Sets default skybox textures, stars and celestial bodies.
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
