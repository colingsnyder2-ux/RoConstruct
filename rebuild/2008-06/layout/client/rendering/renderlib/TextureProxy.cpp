// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "RenderLib/TextureProxy2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include <G3D/GImage.h>
#include <OgreImage.h>
#include <OgreTextureManager.h>
#include <OgreResourceGroupManager.h>
#include <OgreBitwise.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include <OgreException.h>
#include <algorithm>
#include <vector>
#include <cstdio>
#include <cstring>

// INFERRED: helper names/signatures from server-exact resolve analog; require original reference proof.
// SGI GLU mipmap helper implementation from donor, without analog noinline/volatile controls.
#define NDEBUG 1
#include <assert.h>
#include <windows.h>
#include <GL/gl.h>

static void halve1Dimage_ubyte(GLint components, GLuint width, GLuint height,
			       const GLubyte *dataIn, GLubyte *dataOut,
			       GLint element_size, GLint ysize,
			       GLint group_size)
{
   GLint halfWidth= width / 2;
   GLint halfHeight= height / 2;
   const char *src= (const char *) dataIn;
   GLubyte *dest= dataOut;
   int jj;

   assert(width == 1 || height == 1); /* must be 1D */
   assert(width != height);	/* can't be square */

   if (height == 1) {		/* 1 row */
      assert(width != 1);	/* widthxheight can't be 1x1 */
      halfHeight= 1;

      for (jj= 0; jj< halfWidth; jj++) {
	 int kk;
	 for (kk= 0; kk< components; kk++) {
	    *dest= (*(const GLubyte*)src +
		 *(const GLubyte*)(src+group_size)) / 2;

	    src+= element_size;
	    dest++;
	 }
	 src+= group_size;	/* skip to next 2 */
      }
      {
	 int padBytes= ysize - (width*group_size);
	 src+= padBytes;	/* for assertion only */
      }
   }
   else if (width == 1) {	/* 1 column */
      int padBytes= ysize - (width * group_size);
      assert(height != 1);	/* widthxheight can't be 1x1 */
      halfWidth= 1;
      /* one vertical column with possible pad bytes per row */
      /* average two at a time */

      for (jj= 0; jj< halfHeight; jj++) {
	 int kk;
	 for (kk= 0; kk< components; kk++) {
	    *dest= (*(const GLubyte*)src + *(const GLubyte*)(src+ysize)) / 2;

	    src+= element_size;
	    dest++;
	 }
	 src+= padBytes; /* add pad bytes, if any, to get to end to row */
	 src+= ysize;
      }
   }

   assert(src == &((const char *)dataIn)[ysize*height]);
   assert((char *)dest == &((char *)dataOut)
	  [components * element_size * halfWidth * halfHeight]);
} /* halve1Dimage_ubyte() */

/* Stand-in for GLU halveImage_ubyte (exe 007ada80, separate TU built with /arch:SSE2; its
   custom register convention is eax=width, edx=height). The 1D branch is omitted here so this
   x87 TU derives the same convention at the call site; 007ada80 itself is matched separately. */
static void halveImage_ubyte(GLint components, GLuint width, GLuint height,
			const GLubyte *datain, GLubyte *dataout,
			GLint element_size, GLint ysize, GLint group_size)
{
    int i, j, k;
    int newwidth, newheight;
    int padBytes;
    GLubyte *s;
    const char *t;

    /* handle case where there is only 1 column/row */
    if (width == 1 || height == 1) {
       assert( !(width == 1 && height == 1) ); /* can't be 1x1 */
       halve1Dimage_ubyte(components,width,height,datain,dataout,
			  element_size,ysize,group_size);
       return;
    }

    newwidth = width / 2;
    newheight = height / 2;
    padBytes = ysize - (width*group_size);
    s = dataout;
    t = (const char *)datain;

    /* Piece o' cake! */
    for (i = 0; i < newheight; i++) {
	for (j = 0; j < newwidth; j++) {
	    for (k = 0; k < components; k++) {
		s[0] = (*(const GLubyte*)t +
			*(const GLubyte*)(t+group_size) +
			*(const GLubyte*)(t+ysize) +
			*(const GLubyte*)(t+ysize+group_size) + 2) / 4;
		s++; t += element_size;
	    }
	    t += group_size;
	}
	t += padBytes;
	t += ysize;
    }
}



namespace RBX { namespace RenderNew {
extern bool shadeGroupCreated;
// 0097f3b4 (initialized to "shadetex" at 007f9f80 in RobloxOrig.exe)
extern Ogre::String shadeResourceGroup;
bool loadTexture(const std::string&, Ogre::Image&);
int __fastcall nextPowerOfTwo(int);
void collectUnusedTextures();
inline G3D::TextureRef TextureProxy::resolve(G3D::RenderDevice* rd) {
    // INFERRED: Ogre caller passes VisualEngine through backend-neutral renderer pointer.
    Ogre::VisualEngine* engine = reinterpret_cast<Ogre::VisualEngine*>(rd);
    if (!loaded) {
        if (shadeTexture.notNull()) {
            if (!shadeGroupCreated) {
                Ogre::ResourceGroupManager::getSingleton().createResourceGroup(shadeResourceGroup);
                Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup(shadeResourceGroup);
                shadeGroupCreated = true;
            }
            if (!ogreTexture.isNull())
                Ogre::LogManager::getSingleton().logMessage("RBX Texture " + ogreTexture->getName() + " overwritten");
            char name[1024];
            sprintf(name, "%g%g%gshadeTex", shadeColor.r, shadeColor.g, shadeColor.b);
            ogreTexture = Ogre::TextureManager::getSingleton().getByName(name);
            if (ogreTexture.isNull()) {
                static std::string sourceFilename = shadeTexture->filename;
                static G3D::GImage sourceImage(sourceFilename, G3D::GImage::AUTODETECT);
                Ogre::Image image;
                image.load(shadeTexture->filename, "General");
                G3D::Color3uint8 lookup[256];
                for (int i = 0; i < 256; ++i) {
                    lookup[i].r = lookup[i].g = lookup[i].b = i;
                    shadePixel(shadeColor, lookup[i]);
                }
                int count = image.getWidth() * image.getHeight();
                for (int i = 0; i < count; ++i) {
                    unsigned char* pixel = image.getData() + i*3;
                    *reinterpret_cast<G3D::Color3uint8*>(pixel) = lookup[pixel[0]];
                }
                Ogre::Image finalImage;
                std::vector<unsigned char> mipData;
                if (!engine->textureSquareOnly) {
                    int width = image.getWidth();
                    int height = image.getHeight();
                    int mipmaps = Ogre::Bitwise::getBitShift(Ogre::Bitwise::firstPO2From((width > height ? width : height)));
                    mipData.resize(Ogre::Image::calculateSize(mipmaps, 1, width, height, 1, Ogre::PF_B8G8R8));
                    unsigned char* output = &mipData[0];
                    unsigned char* previous = 0;
                    int previousWidth = -1, previousHeight = -1;
                    for (int level = 0; level <= mipmaps; ++level) {
                        if (level == 0)
                            memcpy(&mipData[0], image.getData(), width*height*3);
                        else
                            halveImage_ubyte(3, previousWidth, previousHeight, previous, output,
                                             1, previousWidth*3, 3);
                        previous = output;
                        output += width*height*3;
                        previousWidth = width;
                        previousHeight = height;
                        if (width > 1) width /= 2;
                        if (height > 1) height /= 2;
                    }
                    finalImage.loadDynamicImage(&mipData[0], image.getWidth(), image.getHeight(), 1,
                                                 Ogre::PF_B8G8R8, false, 1, mipmaps);
                } else {
                    size_t h = image.getHeight();
                    size_t w = image.getWidth();
                    unsigned char* d = image.getData();
                    finalImage.loadDynamicImage(d, w, h, 1, Ogre::PF_B8G8R8, false, 1, 0);
                }
                std::string textureName(name);
                ogreTexture = Ogre::TextureManager::getSingleton().create(textureName, shadeResourceGroup, false, 0, 0);
                ogreTexture->loadImage(finalImage);
                root = 0;
                loaded = true;
                Ogre::LogManager::getSingleton().logMessage(std::string("create shadetex=") + ogreTexture->getName() + "\n");
                collectUnusedTextures();
            }
        } else if (root.isNull()) {
          if (filename == "") {
            Ogre::LogManager::getSingleton().logMessage("filename is empty in resolve()\n");
        } else {
            Ogre::Image image;
            ogreTexture = Ogre::TextureManager::getSingleton().getByName(filename);
            if (ogreTexture.isNull()) {
                if (!loadTexture(filename, image)) {
                    ogreTexture.setNull();
                } else if (image.getFormat() && image.getWidth() > 0 && image.getHeight() > 0) {
                    int aaMode = engine->antialiasing;
                    if (aaMode == 1) {
                        int width = nextPowerOfTwo(image.getWidth());
                        int height = nextPowerOfTwo(image.getHeight());
                        if (width != image.getWidth() || height != image.getHeight()) {
                            Ogre::LogManager::getSingleton().logMessage("Texture resized (AA): ("
                                + Ogre::StringConverter::toString(image.getWidth()) + ","
                                + Ogre::StringConverter::toString(image.getHeight()) + ") -> ("
                                + Ogre::StringConverter::toString(width) + ","
                                + Ogre::StringConverter::toString(height) + ")");
                            image.resize(width, height, Ogre::Image::FILTER_BILINEAR);
                        }
                    }
                    // Native deliberately calls getWidth twice at 007af654/679.
                    float widthLimit = 512.0f / image.getWidth();
                    float heightLimit = 512.0f / image.getWidth();
                    float scale = std::min(heightLimit, widthLimit);
                    scale = std::min(scale, floatProperty);
                    if (image.getWidth() > 128 && image.getHeight() > 128 && scale < 1.0f) {
                        int width = static_cast<int>(image.getWidth() * scale);
                        int height = static_cast<int>(image.getHeight() * scale);
                        Ogre::LogManager::getSingleton().logMessage("Texture resized (limit): ("
                            + Ogre::StringConverter::toString(image.getWidth()) + ","
                            + Ogre::StringConverter::toString(image.getHeight()) + ") -> ("
                            + Ogre::StringConverter::toString(width) + ","
                            + Ogre::StringConverter::toString(height) + ")");
                        image.resize(width, height, Ogre::Image::FILTER_BILINEAR);
                    }
                    try {
                        ogreTexture = Ogre::TextureManager::getSingleton().create(filename, "General", false, 0, 0);
                        ogreTexture->loadImage(image);
                        Ogre::LogManager::getSingleton().logMessage(std::string("create tex=") + ogreTexture->getName());
                    } catch (Ogre::Exception& error) {
                        ogreTexture.setNull();
                        // Preserve the observed name access after setNull; no
                        // invented fallback replaces the target's failure path.
                        Ogre::LogManager::getSingleton().logMessage(std::string("RBX failed to load ")
                            + ogreTexture->getName() + " what(): " + error.what());
                    }
                    collectUnusedTextures();
                }
            }
        }
        } else {
            G3D::TextureRef resolved = root->resolve(rd);
            if (resolved.notNull() && !resolved->opaque())
                texture=resolved->alphaOnlyVersion();
        }
        if (ogreTexture.isNull())
            Ogre::LogManager::getSingleton().logMessage("RBX texture not loaded in resolve()\n");
        root = 0;
        shadeTexture = 0;
        loaded = true;
    }
    return texture;
}
} }

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <G3D/Color3uint8.h>
#include <G3D/g3dmath.h>
#include <cmath>

namespace RBX { namespace RenderNew {
// INFERRED: method declaration from original resolve caller; body from 2008 donor.
void TextureProxy::shadePixel(const G3D::Color3uint8& base, G3D::Color3uint8& lighting) {
 for (int i = 0; i < 3; i++) {
  const int shade = lighting[i];
  float color = base[i];
  if (shade > 130) {
   float a = std::min(float((shade - 128.0f) / 128.0f), 1.0f);
   color = (1.0 - a) * color + 255.0f * a;
  } else if (shade < 126) {
   float a = shade / 128.0f;
   a = 0.5 + a * 0.5;
   color = color * a;
  }
  lighting[i] = std::min(255, std::max(0, G3D::iRound(255.0 * pow(color / 255.0, 1.0))));
 }
}
}}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "v8datamodel/BrickColor.h"

namespace RBX { namespace RenderNew {
G3D::ReferenceCountedPointer<G3D::Texture> MegaTextureProxy::resolve(G3D::RenderDevice* rd)
{
	if (!loaded) {
		MegaTextureProxy* self = this;
		size_t count = std::min(numStrips, BrickColor::colorPalette().size());

		G3D::GImage strip(filename, G3D::GImage::AUTODETECT);
		int atlasWidth = strip.width * numStrips;
		G3D::GImage atlas(atlasWidth, strip.height, 3);

		for (size_t i = 0; i < count; i++) {
			G3D::Color3uint8 color(BrickColor::colorPalette()[i].color3());

			G3D::Color3uint8 colorTable[256];
			for (size_t j = 0; j < 256; j++) {
				colorTable[j] = G3D::Color3uint8(j, j, j);
				Render::TextureProxy::shadePixel(color, colorTable[j]);
			}

			for (int x = 0; x < strip.width; x++) {
				for (int y = 0; y < strip.height; y++) {
					const G3D::Color3uint8& src = strip.pixel3(x, y);
					G3D::Color3uint8& dst = atlas.pixel3(x + i * strip.width, y);
					dst = colorTable[src.r];
				}
			}
		}

		const char* name = "TextureAtlas";
		ogreTexture = Ogre::TextureManager::getSingleton().getByName(name);

		if (ogreTexture.isNull()) {
			Ogre::Image image;
			image.loadDynamicImage(atlas.byte(), atlas.width, atlas.height, 1, Ogre::PF_BYTE_RGB, false, 1, 0);

			while (true) {
				try {
					ogreTexture = Ogre::TextureManager::getSingleton().create(name, "General");
					ogreTexture->loadImage(image);
					break;
				}
				catch (...) {
					if (image.getWidth() > 512 || image.getHeight() > 512) {
						Ogre::TextureManager::getSingleton().remove(ogreTexture->getHandle());
						image.resize(image.getWidth() / 2, image.getHeight() / 2);
						Ogre::LogManager::getSingleton().logMessage(std::string("Error loading texture. Reduce size to ") + stringify(atlas.width) + "x" + stringify(atlas.height) + " and try again\n");
					}
					else {
						Ogre::LogManager::getSingleton().logMessage(std::string("Give up on loading texture ") + name);
						break;
					}
				}
			}
		}

		self->root = NULL;
		self->loaded = true;
	}

	return texture;
}
} }

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <winsock2.h>
#include <OgreString.h>
#include <OgreDataStream.h>
#include <leaves2008/StandardOut2008.h>
#include <fstream>

// INFERRED: loadTexture spelling; original caller TextureProxy::resolve binds007adfb0.
bool loadTexture(const Ogre::String& filename, Ogre::Image& image)
{
    const char* extensions[] = {"png","jpg","gif","bmp","tif","tiff","pbm","pgm","tga","dds","xpm","jig","ico"};
    bool success;
    int i = 0;
    do {
        const char* extension = extensions[i];
        unsigned length = strlen(extension);
        success = filename.substr(filename.length() - length - 1).find(Ogre::String(".") + extension) != Ogre::String::npos;
        if (success)
            break;
    } while (++i < 13);
    if (success) {
        success = true;
        try {
            image.load(filename, "General");
        } catch (...) {
            success = false;
        }
    } else {
    int type = G3D::GImage::resolveFormat(filename);
    if (type == 9) {
        RBX::StandardOut::singleton()->print(static_cast<RBX::MessageType>(3), "Failed to load texture '%s': unknown format", filename.c_str());
        success = false;
    } else {
        const char* ext;
        switch (type) {
        case 0: ext = "jpg"; break;
        case 1: ext = "bmp"; break;
        case 5: ext = "png"; break;
        case 2: ext = "tga"; break;
        case 4: ext = "ico"; break;
        case 3: ext = "pcx"; break;
        case 6: case 7: ext = "ppm"; break;
        }
        try {
            std::ifstream stream;
            stream.open(filename.c_str(), std::ios::in | std::ios::binary);
            Ogre::DataStreamPtr data(new Ogre::FileStreamDataStream(&stream, false));
            image.load(data, ext);
            success = true;
        } catch (...) {
            RBX::StandardOut::singleton()->print(static_cast<RBX::MessageType>(3), "Failed to load texture '%s'", filename.c_str());
            success = false;
        }
    }
    }
    return success;
}

// Collector and helper symbols follow the original identity registry.
#undef OGRE_NONCLIENT_BUILD

namespace Ogre {
void releaseUnusedResources(ResourceManager&, const String&, const StringVector&);
}
namespace PlayerNativeMaterial {
void collectUnusedTextures() {
    static int count = 0;
    if (++count % 32 == 0) {
        int before = Ogre::TextureManager::getSingleton().getMemoryUsage();
        Ogre::StringVector keep;
        keep.push_back("*\\content\\*");
        Ogre::releaseUnusedResources(Ogre::TextureManager::getSingleton(), "Texture", keep);
        int after = Ogre::TextureManager::getSingleton().getMemoryUsage();
        Ogre::LogManager::getSingleton().logMessage("Tex usage: "
            + Ogre::StringConverter::toString(before) + " => " + Ogre::StringConverter::toString(after));
    }
}
}
