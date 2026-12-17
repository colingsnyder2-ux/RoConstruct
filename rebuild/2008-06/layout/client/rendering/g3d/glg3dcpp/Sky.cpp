// =============================================================================
// Sky.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Sky.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/Sky.h"
#include "util/ContentProvider.h"
#include "util/standardout.h"
#include <GLG3D/Sky.h>
#include <G3D/GImage.h>
#include <stdexcept>
#include <string>
#include <vector>

namespace RBX
{
	extern char sSky[]; // 00955bd4 (classDescriptor 005eb290)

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

	// testImage body here is INFERRED from the three size-compare throws in 005eaef0 (width, height, channels vs the first image).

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
				G3D::ReferenceCountedPointer<G3D::Sky> g3d = G3D::Sky::fromFile(
					NULL,
					directory,
					&filenames[0],
					sky->drawCelestialBodies,
					1.0,
					1);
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
