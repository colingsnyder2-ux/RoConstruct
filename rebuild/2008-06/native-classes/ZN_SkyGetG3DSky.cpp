// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_sky /I{headers}/g3d-image-2008 /I{headers}/../../../tools/libs/g3d-6.09/source/include
// ZN copy of SkyGetG3DSky.cpp: assetFolder() now calls the real static 0055c4c0 (the ContentProvider::assetFolder member was an abs-0 extern).
// STOPGAP, NOT BYTE-EXACT (never census): RBX::Sky::getG3DSky 005ebbb0 (1460 B). Same behaviour as the exe:
//   vector<string> filenames(6); filenames[0] = ContentProvider::getFile(skyFt); GImage::load(filenames[0]);
//   filenames[1..5] = testImage(getFile(Bk, Up, Dn, Rt, Lf), image); dir = assetFolder() + "Sky\\";
//   g3d = G3D::Sky::fromFile(NULL, dir, &filenames[0], drawCelestialBodies, 1.0, 1); g3d->setNumStars(numStars);
//   catch (GImage::Error&) -> StandardOut print(MESSAGE_WARNING 2, e.reason); fallback (sky == NULL or error) =
//   fromFile(NULL, assetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1).
// Why not exact: the exe's testImage 005eaef0 takes (const string& in esi, GImage& in edi) and returns by hidden pointer:
// a /GL register convention (same dead end as InitializeAllIcons), so the five call sites cannot be reproduced.
// testImage body here is INFERRED from the three size-compare throws in 005eaef0 (width, height, channels vs the first image).

#include "v8datamodel/Sky.h"
#include "util/ContentProvider.h"
#include "util/standardout.h"
#include <GLG3D/Sky.h>
#include <G3D/GImage.h>
#include <stdexcept>
#include <string>
namespace LDraw2Lua { std::string originalAssetFolder(); }   // 0055c4c0 (static cdecl), not a ContentProvider member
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
				std::string directory = ::LDraw2Lua::originalAssetFolder() + "Sky\\";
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
		return G3D::Sky::fromFile(NULL, ::LDraw2Lua::originalAssetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1);
	}
}
