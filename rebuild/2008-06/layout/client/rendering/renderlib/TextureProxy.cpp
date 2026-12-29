// TextureProxy.cpp
// G3D/Ogre texture proxies, mega-textures, and Ogre adorn state/geometry helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/TextureProxy.h"
#include "OgreRbx/VisualEngine.h"
#include <OgreTextureManager.h>
#include <OgreBitwise.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include <OgreException.h>

#include "v8datamodel/BrickColor.h"
#include "util/StandardOut.h"
#include "GlobalSettingsValues.h"
#include "RenderLib/Material.h"
#include <OgreMaterialManager.h>
#include "RenderLib/EffectSettings.h"
#include <GLG3D/Draw.h>
// INFERRED: helper names and signatures.

// Halves a one-pixel-wide or tall image for mipmapping.
static void halve1Dimage_ubyte(GLint components, GLuint width, GLuint height, const GLubyte* dataIn, GLubyte* dataOut,
    GLint element_size, GLint ysize, GLint group_size)
{
	GLint halfWidth = width / 2;
	GLint halfHeight = height / 2;
	const char* src = (const char*)dataIn;
	GLubyte* dest = dataOut;
	int jj;

	assert(width == 1 || height == 1); /* must be 1D */
	assert(width != height); /* can't be square */

	if (height == 1)
	{ /* 1 row */
		assert(width != 1); /* widthxheight can't be 1x1 */
		halfHeight = 1;

		for (jj = 0; jj < halfWidth; jj++)
		{
			int kk;
			for (kk = 0; kk < components; kk++)
			{
				*dest = (*(const GLubyte*)src + *(const GLubyte*)(src + group_size)) / 2;

				src += element_size;
				dest++;
			}
			src += group_size; /* skip to next 2 */
		}
		int padBytes = ysize - (width * group_size);
		src += padBytes; /* for assertion only */
	}
	else if (width == 1)
	{ /* 1 column */
		int padBytes = ysize - (width * group_size);
		assert(height != 1); /* widthxheight can't be 1x1 */
		halfWidth = 1;
		/* one vertical column with possible pad bytes per row */
		/* average two at a time */

		for (jj = 0; jj < halfHeight; jj++)
		{
			int kk;
			for (kk = 0; kk < components; kk++)
			{
				*dest = (*(const GLubyte*)src + *(const GLubyte*)(src + ysize)) / 2;

				src += element_size;
				dest++;
			}
			src += padBytes; /* add pad bytes, if any, to get to end to row */
			src += ysize;
		}
	}

	assert(src == &((const char*)dataIn)[ysize * height]);
	assert((char*)dest == &((char*)dataOut)[components * element_size * halfWidth * halfHeight]);
} /* halve1Dimage_ubyte() */

/* Stand-in for GLU halveImage_ubyte (exe 007ada80, separate TU built with /arch:SSE2; its
   custom register convention is eax=width, edx=height). The 1D branch is omitted here so this
   x87 TU derives the same convention at the call site; 007ada80 itself is matched separately. */

// Halves an image by averaging 2x2 pixel blocks.
static void halveImage_ubyte(GLint components, GLuint width, GLuint height, const GLubyte* datain, GLubyte* dataout,
    GLint element_size, GLint ysize, GLint group_size)
{
	int i, j, k;
	int newwidth, newheight;
	int padBytes;
	GLubyte* s;
	const char* t;

	/* handle case where there is only 1 column/row */
	if (width == 1 || height == 1)
	{
		assert(!(width == 1 && height == 1)); /* can't be 1x1 */
		halve1Dimage_ubyte(components, width, height, datain, dataout, element_size, ysize, group_size);
		return;
	}

	newwidth = width / 2;
	newheight = height / 2;
	padBytes = ysize - (width * group_size);
	s = dataout;
	t = (const char*)datain;

	/* Piece o' cake! */
	for (i = 0; i < newheight; i++)
	{
		for (j = 0; j < newwidth; j++)
		{
			for (k = 0; k < components; k++)
			{
				s[0] = (*(const GLubyte*)t + *(const GLubyte*)(t + group_size) + *(const GLubyte*)(t + ysize) +
				           *(const GLubyte*)(t + ysize + group_size) + 2) /
				    4;
				s++;
				t += element_size;
			}
			t += group_size;
		}
		t += padBytes;
		t += ysize;
	}
}

namespace RBX
{
	namespace RenderNew
	{
		bool loadTexture(const std::string&, Ogre::Image&);
		int __fastcall nextPowerOfTwo(int);

		// Applies a shading value to a base colour, lightening or darkening it.
		void TextureProxy::shadePixel(const G3D::Color3uint8& base, G3D::Color3uint8& lighting)
		{
			for (int i = 0; i < 3; i++)
			{
				const int shade = lighting[i];
				float color = base[i];
				if (shade > 130)
				{
					float a = std::min(float((shade - 128.0f) / 128.0f), 1.0f);
					color = (1.0 - a) * color + 255.0f * a;
				}
				else if (shade < 126)
				{
					float a = shade / 128.0f;
					a = 0.5 + a * 0.5;
					color *= a;
				}
				lighting[i] = std::min(255, std::max(0, G3D::iRound(255.0 * pow(color / 255.0, 1.0))));
			}
		}

		// Builds the atlas with the strip tinted in each palette colour on first use.
		G3D::ReferenceCountedPointer<G3D::Texture> MegaTextureProxy::resolve(G3D::RenderDevice* rd)
		{
			if (!loaded)
			{
				MegaTextureProxy* self = this;
				size_t count = std::min(numStrips, BrickColor::colorPalette().size());

				G3D::GImage strip(filename, G3D::GImage::AUTODETECT);
				int atlasWidth = strip.width * numStrips;
				G3D::GImage atlas(atlasWidth, strip.height, 3);

				for (size_t i = 0; i < count; i++)
				{
					G3D::Color3uint8 color(BrickColor::colorPalette()[i].color3());

					G3D::Color3uint8 colorTable[256];
					for (size_t j = 0; j < 256; j++)
					{
						colorTable[j] = G3D::Color3uint8(j, j, j);
						RenderNew::TextureProxy::shadePixel(color, colorTable[j]);
					}

					for (int x = 0; x < strip.width; x++)
					{
						for (int y = 0; y < strip.height; y++)
						{
							const G3D::Color3uint8& src = strip.pixel3(x, y);
							G3D::Color3uint8& dst = atlas.pixel3(x + i * strip.width, y);
							dst = colorTable[src.r];
						}
					}
				}

				const char* name = "TextureAtlas";
				ogreTexture = Ogre::TextureManager::getSingleton().getByName(name);

				if (ogreTexture.isNull())
				{
					Ogre::Image image;
					image.loadDynamicImage(atlas.byte(), atlas.width, atlas.height, 1, Ogre::PF_BYTE_RGB, false, 1, 0);

					while (true)
					{
						try
						{
							ogreTexture = Ogre::TextureManager::getSingleton().create(name, "General");
							ogreTexture->loadImage(image);
							break;
						}
						catch (...)
						{
							if (image.getWidth() > 512 || image.getHeight() > 512)
							{
								Ogre::TextureManager::getSingleton().remove(ogreTexture->getHandle());
								image.resize(image.getWidth() / 2, image.getHeight() / 2);
								Ogre::LogManager::getSingleton().logMessage(
								    std::string("Error loading texture. Reduce size to ") + stringify(atlas.width) +
								    "x" + stringify(atlas.height) + " and try again\n");
							}
							else
							{
								Ogre::LogManager::getSingleton().logMessage(
								    std::string("Give up on loading texture ") + name);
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
	}

	// Loads an image, trying each known file extension until one works.
	// INFERRED: loadTexture spelling.
	bool RenderNew::loadTexture(const Ogre::String& filename, Ogre::Image& image)
	{
		const char* extensions[] = {
		    "png", "jpg", "gif", "bmp", "tif", "tiff", "pbm", "pgm", "tga", "dds", "xpm", "jig", "ico"};
		bool success;
		int i = 0;
		do
		{
			const char* extension = extensions[i];
			unsigned length = strlen(extension);
			success =
			    filename.substr(filename.length() - length - 1).find(Ogre::String(".") + extension) != Ogre::String::npos;
			if (success)
				break;
		} while (++i < 13);
		if (success)
		{
			success = true;
			try
			{
				image.load(filename, "General");
			}
			catch (...)
			{
				success = false;
			}
		}
		else
		{
			int type = G3D::GImage::resolveFormat(filename);
			if (type == G3D::GImage::UNKNOWN)
			{
				StandardOut::singleton()->print(
				    MESSAGE_ERROR, "Failed to load texture '%s': unknown format", filename.c_str());
				success = false;
			}
			else
			{
				const char* ext;
				switch (type)
				{
					case G3D::GImage::JPEG:
						ext = "jpg";
						break;
					case G3D::GImage::BMP:
						ext = "bmp";
						break;
					case G3D::GImage::PNG:
						ext = "png";
						break;
					case G3D::GImage::TGA:
						ext = "tga";
						break;
					case G3D::GImage::ICO:
						ext = "ico";
						break;
					case G3D::GImage::PCX:
						ext = "pcx";
						break;
					case G3D::GImage::PPM_ASCII:
					case G3D::GImage::PPM:
						ext = "ppm";
						break;
				}
				try
				{
					std::ifstream stream;
					stream.open(filename.c_str(), std::ios::in | std::ios::binary);
					Ogre::DataStreamPtr data(new Ogre::FileStreamDataStream(&stream, false));
					image.load(data, ext);
					success = true;
				}
				catch (...)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Failed to load texture '%s'", filename.c_str());
					success = false;
				}
			}
		}
		return success;
	}

	namespace RenderNew
	{
		// Every few calls, unloads unused textures outside the content folder and logs usage.
		void collectUnusedTextures()
		{
			static int count = 0;
			if (++count % 32 == 0)
			{
				int before = Ogre::TextureManager::getSingleton().getMemoryUsage();
				Ogre::StringVector keep;
				keep.push_back("*\\content\\*");
				Ogre::releaseUnusedResources(Ogre::TextureManager::getSingleton(), "Texture", keep);
				int after = Ogre::TextureManager::getSingleton().getMemoryUsage();
				Ogre::LogManager::getSingleton().logMessage("Tex usage: " + Ogre::StringConverter::toString(before) +
				    " => " + Ogre::StringConverter::toString(after));
			}
		}
	}
}

// INFERRED: names of the three unit-local helpers below are descriptive (no symbols);

// Checks a cached file is newer than its source, deleting it if stale.
static bool isCacheValid(const std::string& cached, const std::string& source)
{
	struct _stat cachedStat;
	if (_stat(cached.c_str(), &cachedStat) != 0)
		return false;

	struct _stat sourceStat;
	_stat(source.c_str(), &sourceStat);

	bool upToDate = cachedStat.st_mtime >= sourceStat.st_mtime;
	if (!upToDate)
		_unlink(cached.c_str());

	return upToDate;
}

// Writes a half-resolution copy of an image by averaging pixel blocks.
// INFERRED: external linkage (resolve calls it cdecl with both arguments on the stack).
void saveHalfSize(const G3D::GImage& source, const std::string& filename)
{
	G3D::GImage half(source.width / 2, source.height / 2, source.channels);
	int stride = source.width * source.channels;

	for (int y = 0; y < half.height; ++y)
	{
		for (int x = 0; x < half.width; ++x)
		{
			for (int c = 0; c < half.channels; ++c)
			{
				G3D::uint8* dst = half.byte() + (y * half.width + x) * half.channels + c;
				const G3D::uint8* src = source.byte() + (y * source.width + x) * source.channels * 2 + c;
				int sum;
				if (x * 2 + 1 < source.width && y * 2 + 1 < source.height)
					sum = src[source.channels + stride] + src[stride] + src[0] + src[source.channels];
				else
					sum = src[0] * 4;
				*dst = (sum + 2) >> 2;
			}
		}
	}

	half.save(filename, G3D::GImage::PNG);
}

// Writes a copy of an image halved until it fits the size limit.
static void saveScaled(const std::string& source, std::string target, int maxSize)
{
	G3D::GImage::Format format = G3D::GImage::resolveFormat(source);
	if (format == G3D::GImage::UNKNOWN)
		throw std::exception("unknown texture format");

	G3D::GImage image(source, format);

	if (image.width > maxSize || image.height > maxSize)
	{
		saveHalfSize(image, target);
		saveScaled(target, target, maxSize);
	}
	else if (target != source)
	{
		image.save(target, G3D::GImage::PNG);
	}
}

namespace RBX
{
	namespace Render
	{
		TextureProxy::TextureProxy(G3D::ReferenceCountedPointer<TextureProxy> root)
		    : loaded(false), textureManager(NULL), root(root)
		{
			this->filename = "";
		}

		// Creates a tinted variant of a base texture.
		TextureProxyBaseRef TextureProxy::shade(const G3D::Color3& color, const TextureProxyBaseRef& base)
		{
			TextureProxy* baseTex = dynamic_cast<TextureProxy*>(base.getPointer());
			TextureProxy* newTex = new TextureProxy(baseTex);
			newTex->textureManager = textureManager;
			newTex->root = baseTex;
			newTex->shadeColor = color;
			newTex->shadeTexture = this;
			return newTex;
		}

		G3D::ReferenceCountedPointer<G3D::Texture> TextureProxy::getIfResolved() const
		{
			return texture;
		}

		// Loads the texture on first use, generating the tinted version if needed.
		G3D::ReferenceCountedPointer<G3D::Texture> TextureProxy::resolve(G3D::RenderDevice* rd)
		{
			if (!loaded)
			{
				if (shadeTexture.notNull())
				{
					char name[1024];
					sprintf(name, "%g%g%g%s", shadeColor.r, shadeColor.g, shadeColor.b, shadeTexture->filename.c_str());
					texture = textureManager->findTexture(name);

					if (texture.isNull())
					{
						static std::string sourceFilename = shadeTexture->filename;
						static G3D::GImage sourceImage(sourceFilename, G3D::GImage::AUTODETECT);

						if (sourceFilename != shadeTexture->filename)
						{
							sourceFilename = shadeTexture->filename;
							sourceImage.load(sourceFilename, G3D::GImage::AUTODETECT);
						}

						G3D::GImage image(sourceImage);

						G3D::Color3uint8 colorTable[256];
						for (int j = 0; j < 256; ++j)
						{
							colorTable[j].r = colorTable[j].g = colorTable[j].b = j;
							RenderNew::TextureProxy::shadePixel(shadeColor, colorTable[j]);
						}

						int count = image.width * image.height;
						for (int i = 0; i < count; ++i)
							image.pixel3()[i] = colorTable[image.pixel3()[i].r];

						texture = G3D::Texture::fromGImage(
						    G3D::format("Generated bump texture, color = (%3.1f, %3.1f, %3.1f)", shadeColor.r,
						        shadeColor.g, shadeColor.b),
						    image, G3D::TextureFormat::RGB8, G3D::Texture::DIM_2D, G3D::Texture::Settings::defaults());

						textureManager->cacheTexture(texture, name);
					}
				}
				else if (root.isNull())
				{
					try
					{
						if (filename == "")
						{
							texture = G3D::Texture::createEmpty(8, 8);
						}
						else if ((filename.find("\\Cache\\") != std::string::npos ||
						             filename.find("\\cache\\") != std::string::npos) &&
						    floatProperty < 1.0f)
						{
							std::string scaledName = filename + "scaled.png";
							int size = 100000;

							if (!isCacheValid(scaledName, filename))
							{
								G3D::GImage::Format format = G3D::GImage::resolveFormat(filename);
								if (format == G3D::GImage::UNKNOWN)
									throw std::exception("unknown texture format");

								G3D::GImage image(filename, format);

								if (image.width > 128 && image.height > 128)
								{
									size = std::min(
									    static_cast<int>(image.width * floatProperty), static_cast<int>(image.height * floatProperty));
									saveHalfSize(image, scaledName);
								}
								else
								{
									scaledName = filename;
								}
							}

							saveScaled(scaledName, scaledName, std::min(512, size));
							texture = textureManager->loadTexture(scaledName, G3D::TextureFormat::AUTO,
							    tiled ? G3D::Texture::TILE : G3D::Texture::TRANSPARENT_BORDER);
						}
						else
						{
							saveScaled(filename, filename, 512);
							texture = textureManager->loadTexture(filename, G3D::TextureFormat::AUTO,
							    tiled ? G3D::Texture::TILE : G3D::Texture::TRANSPARENT_BORDER);
						}
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Failed to load texture '%s', %s", filename.c_str(), e.what());
						texture = NULL;
					}
					catch (...)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Failed to load texture '%s', unknown exception", filename.c_str());
						texture = NULL;
					}
				}
				else
				{
					G3D::ReferenceCountedPointer<G3D::Texture> rootTexture = root->resolve(rd);
					if (rootTexture.notNull() && !rootTexture->opaque())
						texture = rootTexture->alphaOnlyVersion();
				}

				root = NULL;
				shadeTexture = NULL;
				loaded = true;
			}

			return texture;
		}

		G3D::ReferenceCountedPointer<TextureProxy> TextureProxy::alphaOnlyVersion()
		{
			return new TextureProxy(this);
		}

		// Returns the texture's size in texels, or zero if not loaded.
		G3D::Vector2 TextureProxy::getSize()
		{
			G3D::ReferenceCountedPointer<G3D::Texture> t = getIfResolved();
			G3D::Vector2 out;
			if (t.notNull())
			{
				out.x = t->texelWidth();
				out.y = t->texelHeight();
			}
			else
			{
				out.y = 0.0f;
				out.x = 0.0f;
			}
			return out;
		}

		MegaTextureProxy::MegaTextureProxy(G3D::TextureManager& textureManager, const std::string& filename)
		    : TextureProxy(textureManager, filename, false), scalar(0.0f)
		{
		}

		// Builds the palette-tinted atlas texture on first use.
		G3D::ReferenceCountedPointer<G3D::Texture> MegaTextureProxy::resolve(G3D::RenderDevice* rd)
		{
			if (!loaded)
			{
				MegaTextureProxy* self = this;
				size_t count = std::min(numStrips, BrickColor::colorPalette().size());

				G3D::GImage strip(filename, G3D::GImage::AUTODETECT);
				int atlasWidth = strip.width * numStrips;
				G3D::GImage atlas(atlasWidth, strip.height, 3);

				for (size_t i = 0; i < count; i++)
				{
					G3D::Color3uint8 color(BrickColor::colorPalette()[i].color3());

					G3D::Color3uint8 colorTable[256];
					for (size_t j = 0; j < 256; j++)
					{
						colorTable[j] = G3D::Color3uint8(j, j, j);
						RenderNew::TextureProxy::shadePixel(color, colorTable[j]);
					}

					for (int x = 0; x < strip.width; x++)
					{
						for (int y = 0; y < strip.height; y++)
						{
							const G3D::Color3uint8& src = strip.pixel3(x, y);
							G3D::Color3uint8& dst = atlas.pixel3(x + i * strip.width, y);
							dst = colorTable[src.r];
						}
					}
				}

				G3D::Texture::Settings settings;
				settings.wrapMode = G3D::Texture::CLAMP;
				self->texture = G3D::Texture::fromGImage(
				    "MegaTexture", atlas, G3D::TextureFormat::RGB8, G3D::Texture::DIM_2D, settings);
				self->root = NULL;
				self->loaded = true;
			}

			return texture;
		}
	}

	namespace RenderNew
	{
		// Returns the Ogre texture's size, or zero if absent.
		G3D::Vector2 TextureProxy::getSize()
		{
			G3D::Vector2 out;
			if (!ogreTexture.isNull())
			{
				out.x = ogreTexture->getWidth();
				out.y = ogreTexture->getHeight();
			}
			else
			{
				out.y = 0.0f;
				out.x = 0.0f;
			}
			return out;
		}

		TextureProxy::TextureProxy(const std::string& name) : loaded(false)
		{
			filename = name;
		}

		TextureProxy::TextureProxy(G3D::ReferenceCountedPointer<TextureProxy> root)
		    : loaded(false), textureManager(NULL), root(root)
		{
			this->filename = "";
		}

		// Creates a tinted variant of a base texture.
		TextureProxyBaseRef TextureProxy::shade(const G3D::Color3& color, const TextureProxyBaseRef& base)
		{
			TextureProxy* baseTex = dynamic_cast<TextureProxy*>(base.getPointer());
			TextureProxy* newTex = new TextureProxy(baseTex);
			newTex->textureManager = textureManager;
			newTex->root = baseTex;
			newTex->shadeColor = color;
			newTex->shadeTexture = this;
			return newTex;
		}

		TextureProxy::~TextureProxy() {}

		MegaTextureProxy::MegaTextureProxy(G3D::TextureManager& textureManager, const std::string& filename)
		    : TextureProxy(textureManager, filename, false), scalar(0.0f)
		{
		}

		Ogre::String shadeResourceGroup("shadetex");

		// Loads or generates the texture through Ogre on first use.
		G3D::TextureRef TextureProxy::resolve(G3D::RenderDevice* rd)
		{
			// INFERRED: Ogre caller passes VisualEngine through backend-neutral renderer pointer.
			Ogre::VisualEngine* engine = reinterpret_cast<Ogre::VisualEngine*>(rd);
			if (!loaded)
			{
				if (shadeTexture.notNull())
				{
					if (!shadeGroupCreated)
					{
						Ogre::ResourceGroupManager::getSingleton().createResourceGroup(shadeResourceGroup);
						Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup(shadeResourceGroup);
						shadeGroupCreated = true;
					}
					if (!ogreTexture.isNull())
						Ogre::LogManager::getSingleton().logMessage(
						    "RBX Texture " + ogreTexture->getName() + " overwritten");
					char name[1024];
					sprintf(name, "%g%g%gshadeTex", shadeColor.r, shadeColor.g, shadeColor.b);
					ogreTexture = Ogre::TextureManager::getSingleton().getByName(name);
					if (ogreTexture.isNull())
					{
						static std::string sourceFilename = shadeTexture->filename;
						static G3D::GImage sourceImage(sourceFilename, G3D::GImage::AUTODETECT);
						Ogre::Image image;
						image.load(shadeTexture->filename, "General");
						G3D::Color3uint8 lookup[256];
						for (int i = 0; i < 256; ++i)
						{
							lookup[i].r = lookup[i].g = lookup[i].b = i;
							shadePixel(shadeColor, lookup[i]);
						}
						int count = image.getWidth() * image.getHeight();
						for (int i = 0; i < count; ++i)
						{
							unsigned char* pixel = image.getData() + i * 3;
							*reinterpret_cast<G3D::Color3uint8*>(pixel) = lookup[pixel[0]];
						}
						Ogre::Image finalImage;
						std::vector<unsigned char> mipData;
						if (!engine->textureSquareOnly)
						{
							int width = image.getWidth();
							int height = image.getHeight();
							int mipmaps = Ogre::Bitwise::getBitShift(
							    Ogre::Bitwise::firstPO2From((width > height ? width : height)));
							mipData.resize(Ogre::Image::calculateSize(mipmaps, 1, width, height, 1, Ogre::PF_B8G8R8));
							unsigned char* output = &mipData[0];
							unsigned char* previous = 0;
							int previousWidth = -1, previousHeight = -1;
							for (int level = 0; level <= mipmaps; ++level)
							{
								if (level == 0)
									memcpy(&mipData[0], image.getData(), width * height * 3);
								else
									halveImage_ubyte(
									    3, previousWidth, previousHeight, previous, output, 1, previousWidth * 3, 3);
								previous = output;
								output += width * height * 3;
								previousWidth = width;
								previousHeight = height;
								if (width > 1)
									width /= 2;
								if (height > 1)
									height /= 2;
							}
							finalImage.loadDynamicImage(&mipData[0], image.getWidth(), image.getHeight(), 1,
							    Ogre::PF_B8G8R8, false, 1, mipmaps);
						}
						else
						{
							size_t h = image.getHeight();
							size_t w = image.getWidth();
							unsigned char* d = image.getData();
							finalImage.loadDynamicImage(d, w, h, 1, Ogre::PF_B8G8R8, false, 1, 0);
						}
						std::string textureName(name);
						ogreTexture =
						    Ogre::TextureManager::getSingleton().create(textureName, shadeResourceGroup, false, 0, 0);
						ogreTexture->loadImage(finalImage);
						root = 0;
						loaded = true;
						Ogre::LogManager::getSingleton().logMessage(
						    std::string("create shadetex=") + ogreTexture->getName() + "\n");
						collectUnusedTextures();
					}
				}
				else if (root.isNull())
				{
					if (filename == "")
					{
						Ogre::LogManager::getSingleton().logMessage("filename is empty in resolve()\n");
					}
					else
					{
						Ogre::Image image;
						ogreTexture = Ogre::TextureManager::getSingleton().getByName(filename);
						if (ogreTexture.isNull())
						{
							if (!loadTexture(filename, image))
							{
								ogreTexture.setNull();
							}
							else if (image.getFormat() && image.getWidth() > 0 && image.getHeight() > 0)
							{
								int aaMode = engine->antialiasing;
								if (aaMode == 1) // antialiasing on
								{
									int width = nextPowerOfTwo(image.getWidth());
									int height = nextPowerOfTwo(image.getHeight());
									if (width != image.getWidth() || height != image.getHeight())
									{
										Ogre::LogManager::getSingleton().logMessage("Texture resized (AA): (" +
										    Ogre::StringConverter::toString(image.getWidth()) + "," +
										    Ogre::StringConverter::toString(image.getHeight()) + ") -> (" +
										    Ogre::StringConverter::toString(width) + "," +
										    Ogre::StringConverter::toString(height) + ")");
										image.resize(width, height, Ogre::Image::FILTER_BILINEAR);
									}
								}
								// Both limits divide by the width (the height is never used), as in the original.
								float widthLimit = 512.0f / image.getWidth();
								float heightLimit = 512.0f / image.getWidth();
								float scale = std::min(heightLimit, widthLimit);
								scale = std::min(scale, floatProperty);
								if (image.getWidth() > 128 && image.getHeight() > 128 && scale < 1.0f)
								{
									int width = static_cast<int>(image.getWidth() * scale);
									int height = static_cast<int>(image.getHeight() * scale);
									Ogre::LogManager::getSingleton().logMessage("Texture resized (limit): (" +
									    Ogre::StringConverter::toString(image.getWidth()) + "," +
									    Ogre::StringConverter::toString(image.getHeight()) + ") -> (" +
									    Ogre::StringConverter::toString(width) + "," +
									    Ogre::StringConverter::toString(height) + ")");
									image.resize(width, height, Ogre::Image::FILTER_BILINEAR);
								}
								try
								{
									ogreTexture =
									    Ogre::TextureManager::getSingleton().create(filename, "General", false, 0, 0);
									ogreTexture->loadImage(image);
									Ogre::LogManager::getSingleton().logMessage(
									    std::string("create tex=") + ogreTexture->getName());
								}
								catch (Ogre::Exception& error)
								{
									ogreTexture.setNull();
									// INFERRED: the name is read after setNull, as in the client.
									Ogre::LogManager::getSingleton().logMessage(std::string("RBX failed to load ") +
									    ogreTexture->getName() + " what(): " + error.what());
								}
								collectUnusedTextures();
							}
						}
					}
				}
				else
				{
					G3D::TextureRef resolved = root->resolve(rd);
					if (resolved.notNull() && !resolved->opaque())
						texture = resolved->alphaOnlyVersion();
				}
				if (ogreTexture.isNull())
					Ogre::LogManager::getSingleton().logMessage("RBX texture not loaded in resolve()\n");
				root = 0;
				shadeTexture = 0;
				loaded = true;
			}
			return texture;
		}
	}

	namespace Render
	{
		size_t Material::levelCount() const
		{
			return levels.size();
		}

		RenderBase::MaterialBase::Level& Material::getLevel(int index)
		{
			return levels[index];
		}

		// Picks the detail level for a quality value between 0 and 1.
		const RenderBase::MaterialBase::Level* Material::detailLevel(float lvl) const
		{
			if (levelCount() == 0)
			{
				return NULL;
			}
			else
			{
				int sizeMinusOne = levels.size() - 1;
				int level = lvl * levels.size();

				if (level <= 0)
					level = 0;
				else if (level >= sizeMinusOne)
					level = sizeMinusOne;

				const Level& detail = levels[level];
				return detail.isEmptyLevel() ? NULL : &detail;
			}
		}

		bool Material::veryTransparent() const
		{
			return levels.size() > 0 && levels[0].mTransparent > 0.25f;
		}

		bool Material::Level::isEmptyLevel() const
		{
			return emptyLevel;
		}

		TextureProxyBaseRef Material::Level::baseTexture() const
		{
			return mBaseTexture;
		}

		const G3D::Color3& Material::Level::color() const
		{
			return mColor;
		}

		float Material::Level::specular() const
		{
			return mSpecular;
		}

		float Material::Level::shiny() const
		{
			return mShiny;
		}

		float Material::Level::reflect() const
		{
			return mReflect;
		}

		float Material::Level::transparent() const
		{
			return mTransparent;
		}

		// Returns the level's base texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::baseTexture(G3D::RenderDevice* rd) const
		{
			if (mBaseTexture.isNull())
				return NULL;
			else
				return mBaseTexture->resolve(rd);
		}

		void Material::Level::setBaseTexture(TextureProxyBaseRef texture)
		{
			mBaseTexture = texture;
		}

		// Returns the level's alpha matte texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::matte(G3D::RenderDevice* rd) const
		{
			if (mMatte.isNull())
				return NULL;
			else
				return mMatte->resolve(rd);
		}

		Material::Level::Level()
		    : emptyLevel(true),
		      mColor(G3D::Color3::white()),
		      mSpecular(0.0f),
		      mShiny(0.0f),
		      mReflect(0.0f),
		      mTransparent(0.0f)
		{
		}

		// Stores the surface values and derives a matte from the texture.
		Material::Level::Level(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular, float shiny,
		    float reflect, float transparent)
		    : emptyLevel(false),
		      mBaseTexture(baseTexture),
		      mColor(color),
		      mSpecular(specular),
		      mShiny(shiny),
		      mReflect(reflect),
		      mTransparent(transparent)
		{
			if (baseTexture.notNull())
				mMatte = dynamic_cast<TextureProxy*>(baseTexture.getPointer())->alphaOnlyVersion();
			if (mTransparent > 0.0f)
				mReflect = 0.0f;
		}

		Material::Level::~Level() {}

		// Applies the level's color, shine and textures to the render device.
		void Material::Level::configureRenderDevice(G3D::RenderDevice* rd) const
		{
			rd->setColor(color());
			rd->setSpecularCoefficient(specular());
			rd->setShininess(shiny());
			rd->setTexture(0, baseTexture(rd));
			if (mBaseTexture.notNull())
			{
				switch (mBaseTexture->getIntProperty())
				{
				case 0:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_INTERPOLATE);
					break;
				case 1:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_MODULATE);
					break;
				case 2:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_REPLACE);
					break;
				default:
					rd->setTextureCombineMode(0, G3D::RenderDevice::TEX_MODULATE);
					break;
				}
			}
		}

		Material::Material() {}

		Material::~Material() {}

		const RenderBase::MaterialBase::Level& Material::appendEmptyLevel()
		{
			return levels.next();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(TextureProxyBaseRef baseTexture, G3D::Color3 color,
		    float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(baseTexture, color, specular, shiny, reflect, transparent));
			return levels.last();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(
		    G3D::Color3 color, float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(NULL, color, specular, shiny, reflect, transparent));
			return levels.last();
		}
	}
}

// Rounds up to a power of two, at least 2.
int __fastcall roundUpToPowerOfTwo(int value)
{
	if (value < 2)
		return 2;
	int result = 1;
	if (value > result)
	{
		do
			result += result;
		while (result < value);
	}
	return result;
}

namespace RBX
{
	namespace RenderNew
	{
		size_t Material::levelCount() const
		{
			return levels.size();
		}

		RenderBase::MaterialBase::Level& Material::getLevel(int index)
		{
			return levels[index];
		}

		// Picks the detail level for a quality value between 0 and 1.
		const RenderBase::MaterialBase::Level* Material::detailLevel(float lvl) const
		{
			if (levelCount() == 0)
			{
				return NULL;
			}
			else
			{
				int sizeMinusOne = levels.size() - 1;
				int level = lvl * levels.size();

				if (level <= 0)
					level = 0;
				else if (level >= sizeMinusOne)
					level = sizeMinusOne;

				const Level& detail = levels[level];
				return detail.isEmptyLevel() ? NULL : &detail;
			}
		}

		bool Material::veryTransparent() const
		{
			return levels.size() > 0 && levels[0].mTransparent > 0.25f;
		}

		bool Material::Level::isEmptyLevel() const
		{
			return emptyLevel;
		}

		TextureProxyBaseRef Material::Level::baseTexture() const
		{
			return mBaseTexture;
		}

		const G3D::Color3& Material::Level::color() const
		{
			return mColor;
		}

		float Material::Level::specular() const
		{
			return mSpecular;
		}

		float Material::Level::shiny() const
		{
			return mShiny;
		}

		float Material::Level::reflect() const
		{
			return mReflect;
		}

		float Material::Level::transparent() const
		{
			return mTransparent;
		}

		// Returns the level's base texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::baseTexture(G3D::RenderDevice* rd) const
		{
			if (mBaseTexture.isNull())
				return NULL;
			else
				return mBaseTexture->resolve(rd);
		}

		void Material::Level::setBaseTexture(TextureProxyBaseRef texture)
		{
			mBaseTexture = texture;
		}

		// Returns the level's alpha matte texture, or null.
		G3D::ReferenceCountedPointer<G3D::Texture> Material::Level::matte(G3D::RenderDevice* rd) const
		{
			if (mMatte.isNull())
				return NULL;
			else
				return mMatte->resolve(rd);
		}

		Material::Level::Level()
		    : emptyLevel(true),
		      mColor(G3D::Color3::white()),
		      mSpecular(0.0f),
		      mShiny(0.0f),
		      mReflect(0.0f),
		      mTransparent(0.0f),
		      ogreMaterial(NULL)
		{
		}

		Material::Level::Level(TextureProxyBaseRef baseTexture, G3D::Color3 color, float specular, float shiny,
		    float reflect, float transparent)
		    : emptyLevel(false),
		      mBaseTexture(baseTexture),
		      mColor(color),
		      mSpecular(specular),
		      mShiny(shiny),
		      mReflect(reflect),
		      mTransparent(transparent),
		      ogreMaterial(NULL)
		{
		}

		// Removes the Ogre material created for this level.
		Material::Level::~Level()
		{
			if (!ogreMaterial.isNull())
			{
				std::string name = ogreMaterial->getName();
				Ogre::MaterialManager::getSingleton().remove(ogreMaterial->getHandle());
				Ogre::LogManager::getSingleton().logMessage("RBX removed " + name);
			}
		}

		Material::Material() {}

		Material::~Material() {}

		const RenderBase::MaterialBase::Level& Material::appendEmptyLevel()
		{
			return levels.next();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(TextureProxyBaseRef baseTexture, G3D::Color3 color,
		    float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(baseTexture, color, specular, shiny, reflect, transparent));
			return levels.last();
		}

		const RenderBase::MaterialBase::Level& Material::appendLevel(
		    G3D::Color3 color, float specular, float shiny, float reflect, float transparent)
		{
			levels.append(Level(NULL, color, specular, shiny, reflect, transparent));
			return levels.last();
		}
	}
}

bool compareLights(const G3D::GLight& A, const G3D::GLight& B);

namespace RBX
{
	namespace Render
	{
		G3D::ToneMap* EffectSettings::getToneMap()
		{
			static std::auto_ptr<G3D::ToneMap> toneMap(new G3D::ToneMap());
			return toneMap.get();
		}

		DepthBlur* EffectSettings::getDepthBlur()
		{
			static std::auto_ptr<DepthBlur> depthBlur(new DepthBlur());
			return depthBlur.get();
		}

		// Enables effects by detail level and trims the lighting to the supported light counts.
		G3D::ReferenceCountedPointer<G3D::Lighting> EffectSettings::update(float shadingDetail, float meshDetail,
		    bool shadows, float cameraDistanceFromCharacters,
		    const G3D::ReferenceCountedPointer<G3D::Lighting>& desiredLighting,
		    const G3D::LightingParameters& desiredSkyParameters, G3D::LightingParameters& outSkyParameters)
		{
			int lightCount = desiredLighting->lightArray.size();
			int shadowLightCount = desiredLighting->shadowedLightArray.size();
			int numShadowLights = shadowLightCount >= 8 ? 8 : shadowLightCount;
			int maxLights = G3D::glGetInteger(GL_MAX_LIGHTS) - 3;
			int numNonShadowLights = lightCount >= maxLights ? maxLights : lightCount;
			numNonShadowLights = numNonShadowLights > 0 ? numNonShadowLights : 0;

			_groundLOD = 1.0f;
			_LODShift = 0.0f;
			_skyBox = false;
			_alphaBlendShadowLights = true;
			_stencilShadows = false;
			_useAllLightsInUnshadowedPass = false;
			_toneMap = false;
			_hemisphereLighting = false;
			_depthBlur = false;
			_farCullZ = -G3D::inf();

			G3D::ReferenceCountedPointer<G3D::Lighting> lighting = G3D::Lighting::create();
			*lighting = *desiredLighting;

			G3D::glGetInteger(GL_STENCIL_BITS);

			if (shadingDetail >= 10)
			{
				_skyBox = true;
			}

			_groundLOD = meshDetail * 0.01f;

			if (shadingDetail >= 30.0f)
			{
				_hemisphereLighting = true;
			}

			_LODShift = meshDetail * 0.02f - 1.0f;

			if (shadows && numShadowLights > 0)
			{
				_stencilShadows = true;
				numShadowLights = 1;

				if (numNonShadowLights == 0)
				{
					_alphaBlendShadowLights = false;
				}
			}

			lighting->shadowedLightArray.sort(compareLights);

			int excessShadowLights = lighting->shadowedLightArray.size() - numShadowLights;

			if (excessShadowLights > 0)
			{
				for (int i = 0; i < excessShadowLights; i++)
				{
					lighting->lightArray.append(
					    lighting->shadowedLightArray[lighting->shadowedLightArray.size() - excessShadowLights + i]);
				}

				lighting->shadowedLightArray.resize(lighting->shadowedLightArray.size() - excessShadowLights, true);
			}

			lighting->lightArray.sort(compareLights);

			int excessLights = lighting->lightArray.size() - numNonShadowLights;

			if (excessLights > 0)
			{
				lighting->lightArray.resize(lighting->lightArray.size() - excessLights, true);
			}

			_useAllLightsInUnshadowedPass = !_stencilShadows;

			for (int i = 0; i < lighting->lightArray.size(); i++)
			{
				G3D::GLight& l = lighting->lightArray[i];
				l.color *= 1.0f;
			}
			for (int i = 0; i < lighting->shadowedLightArray.size(); i++)
			{
				G3D::GLight& l = lighting->shadowedLightArray[i];
				l.color *= 1.0f;
			}

			if (_toneMap)
			{
				getToneMap()->setEnabled(true);
				lighting = getToneMap()->prepareLighting(lighting);
				outSkyParameters = getToneMap()->prepareLightingParameters(desiredSkyParameters);
			}
			else
			{
				outSkyParameters = desiredSkyParameters;
			}

			return lighting;
		}

		// Creates screen-sized depth and color textures, reusing them if the size is unchanged.
		void DepthBlur::allocateTextures(const G3D::Rect2D& screenRect)
		{
			if (!depth.isNull() && depth->vector2Bounds() == screenRect.wh())
			{
				return;
			}

			depth = G3D::Texture::createEmpty("Depth Buffer", static_cast<int>(screenRect.width()), static_cast<int>(screenRect.height()),
			    G3D::TextureFormat::depth(0), G3D::Texture::DIM_2D_NPOT, G3D::Texture::Settings::video());

			color = G3D::Texture::createEmpty("Color Buffer", static_cast<int>(screenRect.width()), static_cast<int>(screenRect.height()),
			    G3D::TextureFormat::RGB8, G3D::Texture::DIM_2D_NPOT, G3D::Texture::Settings::video());

			shader->args.set("depth", depth);
			shader->args.set("color", color);
		}

		// Copies the screen and redraws it through the blur shader.
		void DepthBlur::apply(G3D::RenderDevice* rd)
		{
			if (!shader.isNull())
			{
				rd->push2D();

				G3D::Rect2D screenRect = rd->getViewport();

				allocateTextures(screenRect);

				depth->copyFromScreen(screenRect, true);
				color->copyFromScreen(screenRect, true);

				rd->setShader(shader);

				G3D::Draw::fastRect2D(screenRect, rd, G3D::Color4(G3D::Color3::white(), 1));

				rd->pop2D();
			}
		}

		// Compiles the blur shader when the graphics card supports it.
		DepthBlur::DepthBlur()
		{
			if (G3D::GLCaps::supports_GL_ARB_shader_objects() && G3D::GLCaps::supports_GL_ARB_shading_language_100() &&
			    G3D::GLCaps::supports_GL_EXT_texture_rectangle())
			{
				shader = G3D::Shader::fromStrings(
					"",
					STR(
					uniform sampler2D depth;
				uniform sampler2D color;
				void main(void) {
					float d = texture2D(depth, gl_TexCoord[0].xy).r;
					float b = max(0.0, d - 0.99) * 100.0;
					vec2 s = g3d_sampler2DInvSize(color) * b * 2.0;
					vec3 c0 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, s.y)).rgb;
					vec3 c1 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, s.y)).rgb;
					vec3 c2 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, -s.y)).rgb;
					vec3 c3 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, -s.y)).rgb;
					vec3 c4 = texture2D(color, gl_TexCoord[0].xy + vec2( 0, s.y)).rgb;
					vec3 c5 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, 0)).rgb;
					vec3 c6 = texture2D(color, gl_TexCoord[0].xy + vec2( 0, -s.y)).rgb;
					vec3 c7 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, 0)).rgb;
					vec3 c8 = texture2D(color, gl_TexCoord[0].xy).rgb;
					gl_FragColor.rgb = (c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8) / 9.0;
					gl_FragColor.a = 1.0;
				}
				)
				);

				shader->setPreserveState(false);
			}
		}
	}
}

#include "OgreRbx/RbxAdornState.h"
#include <OgreManualObject.h>
#include "ViewNew/RenderBaseMesh.h"

#include <ddraw.h>
#include <OgreRoot.h>
#include "OgreRbx/GeometryCreate.h"
#include <OgreMeshManager.h>
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/TwoDManager.h"
#include "OgreRbx/RbxSceneManager.h"
#include <OgreRenderWindow.h>
#include <OgreRenderSystem.h>
#include <d3d9.h>
#include <OgreHardwareBufferManager.h>
#include "OgreRbx/RbxSubMesh.h"
// INFERRED: analog 00679ae0 names receiver OgreUtil; target consumes position/normal triples and four-float colors.
namespace RBX {
class OgreUtil {
public:
    Ogre::VertexData* createVertexData(const Ogre::Vector3*, unsigned, const Ogre::Vector3*, const G3D::Color4*, const float*);
};
}
namespace Ogre
{
	// Size of the sine and cosine tables (CACHE_SIZE in GLU's quad.c).
	const int CACHE_SIZE = 240;

	// INFERRED name: sets the offset added to every vertex.
	void RbxAdornState::setOffset(const Vector3& value)
	{
		offset = value;
	}

	// Sets smooth filled outward shapes with no colour override or offset.
	RbxAdornState::RbxAdornState()
	{
		normals = Smooth;
		textureCoords = false;
		orientation = Outside;
		drawStyle = Fill;
		colour = ColourValue(-1.0f, -1.0f, -1.0f, -1.0f);
		offset = Vector3(0.0f, 0.0f, 0.0f);
	}

// quad.c's GL_QUAD_STRIP vertices as an indexed triangle list.
#define VTX(R, Z) \
	{ \
		int count = positions.size(); \
		if (positions.size() >= 2) \
		{ \
			if (count % 2) \
			{ \
				object->position(positions[count - 1]); \
				object->index(index++); \
				object->normal(normalsCache[count - 1]); \
				object->position(positions[count - 2]); \
				object->index(index++); \
				object->normal(normalsCache[count - 2]); \
\
				object->position(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z); \
				object->index(index++); \
				object->normal(currentNormal); \
				positions.push_back(Ogre::Vector3(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z)); \
				normalsCache.push_back(currentNormal); \
			} \
			else \
			{ \
				object->position(positions[count - 2]); \
				object->index(index++); \
				object->normal(normalsCache[count - 2]); \
				object->position(positions[count - 1]); \
				object->index(index++); \
				object->normal(normalsCache[count - 1]); \
\
				object->position(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z); \
				object->index(index++); \
				object->normal(currentNormal); \
				positions.push_back(Ogre::Vector3(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z)); \
				normalsCache.push_back(currentNormal); \
			} \
		} \
		else \
		{ \
			positions.push_back(Ogre::Vector3(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z)); \
			normalsCache.push_back(currentNormal); \
		} \
	}
	ManualObject* RbxAdornState::cylinder(SceneManager* manager, const String& name, ManualObject* object,
	    float baseRadius, float topRadius, float height, int slices, int stacks)
	{
		if (!object)
			object = manager->createManualObject(name);
		const Ogre::Vector3& off = offset;

		int i, j;
		float sinCache[CACHE_SIZE];
		float cosCache[CACHE_SIZE];
		float sinCache2[CACHE_SIZE];
		float cosCache2[CACHE_SIZE];
		float sinCache3[CACHE_SIZE];
		float cosCache3[CACHE_SIZE];
		float angle;
		float zLow, zHigh;
		float sintemp, costemp;
		float length;
		float deltaRadius;
		float zNormal;
		float xyNormalRatio;
		float radiusLow, radiusHigh;
		int needCache2, needCache3;

		if (slices >= CACHE_SIZE)
			slices = CACHE_SIZE - 1;

		if (slices < 2 || stacks < 1 || baseRadius < 0.0 || topRadius < 0.0 || height < 0.0)
		{
			return 0;
		}

		deltaRadius = baseRadius - topRadius;
		length = sqrt(deltaRadius * deltaRadius + height * height);
		if (length == 0.0)
		{
			return 0;
		}

		needCache2 = needCache3 = 0;
		if (normals == Smooth)
		{
			needCache2 = 1;
		}

		if (normals == Flat)
		{
			if (drawStyle != Point)
			{
				needCache3 = 1;
			}
			if (drawStyle == Line)
			{
				needCache2 = 1;
			}
		}

		zNormal = deltaRadius / length;
		xyNormalRatio = height / length;

		for (i = 0; i < slices; i++)
		{
			angle = 2 * Ogre::Math::PI * i / slices;
			if (needCache2)
			{
				if (orientation == Outside)
				{
					sinCache2[i] = xyNormalRatio * sin(angle);
					cosCache2[i] = xyNormalRatio * cos(angle);
				}
				else
				{
					sinCache2[i] = -xyNormalRatio * sin(angle);
					cosCache2[i] = -xyNormalRatio * cos(angle);
				}
			}
			sinCache[i] = sin(angle);
			cosCache[i] = cos(angle);
		}

		if (needCache3)
		{
			for (i = 0; i < slices; i++)
			{
				angle = 2 * Ogre::Math::PI * (i - 0.5) / slices;
				if (orientation == Outside)
				{
					sinCache3[i] = xyNormalRatio * sin(angle);
					cosCache3[i] = xyNormalRatio * cos(angle);
				}
				else
				{
					sinCache3[i] = -xyNormalRatio * sin(angle);
					cosCache3[i] = -xyNormalRatio * cos(angle);
				}
			}
		}

		sinCache[slices] = sinCache[0];
		cosCache[slices] = cosCache[0];
		if (needCache2)
		{
			sinCache2[slices] = sinCache2[0];
			cosCache2[slices] = cosCache2[0];
		}
		if (needCache3)
		{
			sinCache3[slices] = sinCache3[0];
			cosCache3[slices] = cosCache3[0];
		}

		switch (drawStyle)
		{
			case Fill:

				for (j = 0; j < stacks; j++)
				{
					zLow = j * height / stacks;
					zHigh = (j + 1) * height / stacks;
					radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);
					radiusHigh = baseRadius - deltaRadius * (static_cast<float>(j + 1) / stacks);

					std::vector<Ogre::Vector3> positions;
					int index = 0;
					std::vector<Ogre::Vector3> normalsCache;
					Ogre::Vector3 currentNormal;
					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						switch (normals)
						{
							case Flat:
								currentNormal = Ogre::Vector3(sinCache3[i], cosCache3[i], zNormal);
								break;
							case Smooth:
								currentNormal = Ogre::Vector3(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
							}
							VTX(radiusLow, zLow);
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j + 1) / stacks);
							}
							VTX(radiusHigh, zHigh);
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j + 1) / stacks);
							}
							VTX(radiusHigh, zHigh);
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
							}
							VTX(radiusLow, zLow);
						}
					}
					object->end();
				}
				break;
			case Point:
				object->begin("", Ogre::RenderOperation::OT_POINT_LIST);
				if (colour.r >= 0.0f)
					object->colour(colour);
				for (i = 0; i < slices; i++)
				{
					sintemp = sinCache[i];
					costemp = cosCache[i];
					for (j = 0; j <= stacks; j++)
					{
						zLow = j * height / stacks;
						radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, zLow + offset.z);
						switch (normals)
						{
							case Flat:
							case Smooth:
								object->normal(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
				}
				object->end();
				break;
			case Line:
				for (j = 1; j < stacks; j++)
				{
					zLow = j * height / stacks;
					radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, zLow + offset.z);
						switch (normals)
						{
							case Flat:
								object->normal(sinCache3[i], cosCache3[i], zNormal);
								break;
							case Smooth:
								object->normal(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				// Falls through: the line style also draws the silhouette.
			case Silhouette:
				for (j = 0; j <= stacks; j += stacks)
				{
					zLow = j * height / stacks;
					radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, zLow + offset.z);
						switch (normals)
						{
							case Flat:
								object->normal(sinCache3[i], cosCache3[i], zNormal);
								break;
							case Smooth:
								object->normal(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				for (i = 0; i < slices; i++)
				{
					switch (normals)
					{
						case Flat:
						case Smooth:
							object->normal(sinCache2[i], cosCache2[i], 0.0);
							break;
						case None:
						default:
							break;
					}
					sintemp = sinCache[i];
					costemp = cosCache[i];
					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (j = 0; j <= stacks; j++)
					{
						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, zLow + offset.z);
						zLow = j * height / stacks;
						radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				break;
			default:
				break;
		}

		return object;
	}

	ManualObject* RbxAdornState::partialDisk(SceneManager* manager, const String& name, ManualObject* object,
	    float innerRadius, float outerRadius, int slices, int loops, float startAngle, float sweepAngle)
	{
		if (!object)
			object = manager->createManualObject(name);
		int index = 0;

		int i, j;
		float sinCache[CACHE_SIZE];
		float cosCache[CACHE_SIZE];
		double angle;
		float sintemp, costemp;
		float deltaRadius;
		float radiusLow, radiusHigh;
		float texLow = 0.0f, texHigh = 0.0f;
		float angleOffset;
		int slices2;
		int finish;

		if (slices >= CACHE_SIZE)
			slices = CACHE_SIZE - 1;
		if (slices < 2 || loops < 1 || outerRadius <= 0.0f || innerRadius < 0.0f || innerRadius > outerRadius)
		{
			return 0;
		}

		if (sweepAngle < -360.0f)
			sweepAngle = 360.0f;
		if (sweepAngle > 360.0f)
			sweepAngle = 360.0f;
		if (sweepAngle < 0)
		{
			startAngle += sweepAngle;
			sweepAngle = -sweepAngle;
		}

		if (sweepAngle == 360.0f)
		{
			slices2 = slices;
		}
		else
		{
			slices2 = slices + 1;
		}

		deltaRadius = outerRadius - innerRadius;

		angleOffset = startAngle / 180.0f * Ogre::Math::PI;
		for (i = 0; i <= slices; i++)
		{
			angle = angleOffset + double((Ogre::Math::PI * sweepAngle) / 180.0f) * i / slices;
			sinCache[i] = sin(angle);
			cosCache[i] = cos(angle);
		}

		if (sweepAngle == 360.0f)
		{
			sinCache[slices] = sinCache[0];
			cosCache[slices] = cosCache[0];
		}

		switch (drawStyle)
		{
			case Fill:
				if (innerRadius == 0.0f)
				{
					finish = loops - 1;

					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					object->position(0.0f + offset.x, 0.0f + offset.y, 0.0f + offset.z);
					object->index(index++);
					switch (normals)
					{
						case Flat:
						case Smooth:
							if (orientation == Outside)
							{
								object->normal(0.0f, 0.0f, 1.0);
							}
							else
							{
								object->normal(0.0f, 0.0f, -1.0);
							}
							break;
						default:
						case None:
							break;
					}

					if (textureCoords)
					{
						object->textureCoord(0.5f, 0.5f);
					}
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(loops - 1) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
					}

					if (orientation == Outside)
					{
						for (i = slices; i >= 0; i--)
						{
							object->position(radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y,
							    0.0f + offset.z);
							object->index(index++);
							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
						}
					}
					else
					{
						for (i = 0; i <= slices; i++)
						{
							object->position(radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y,
							    0.0f + offset.z);
							object->index(index++);
							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
						}
					}
					object->end();
				}
				else
				{
					finish = loops;
				}
				for (j = 0; j < finish; j++)
				{
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);
					radiusHigh = outerRadius - deltaRadius * (static_cast<float>(j + 1) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
						texHigh = radiusHigh / outerRadius / 2;
					}

					std::vector<Ogre::Vector3> positions;
					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					switch (normals)
					{
						case Flat:
						case Smooth:
							if (orientation == Outside)
							{
								object->normal(0.0f, 0.0f, 1.0);
							}
							else
							{
								object->normal(0.0f, 0.0f, -1.0);
							}
							break;
						default:
						case None:
							break;
					}

					for (i = 0; i <= slices; i++)
					{
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
								}
							}

							if (textureCoords)
							{
								object->textureCoord(texHigh * sinCache[i] + 0.5f, texHigh * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
								}
							}
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(texHigh * sinCache[i] + 0.5f, texHigh * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
								}
							}

							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
								}
							}
						}
					}
					object->end();
				}
				break;
			case Point:
				object->begin("", Ogre::RenderOperation::OT_POINT_LIST);
				index = 0;
				if (colour.r >= 0.0f)
					object->colour(colour);
				switch (normals)
				{
					case Flat:
					case Smooth:
						if (orientation == Outside)
						{
							object->normal(0.0f, 0.0f, 1.0);
						}
						else
						{
							object->normal(0.0f, 0.0f, -1.0);
						}
						break;
					default:
					case None:
						break;
				}

				for (i = 0; i < slices2; i++)
				{
					sintemp = sinCache[i];
					costemp = cosCache[i];
					for (j = 0; j <= loops; j++)
					{
						radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);

						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							texLow = radiusLow / outerRadius / 2;

							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
				}
				object->end();
				break;
			case Line:
				if (innerRadius == outerRadius)
				{
					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					switch (normals)
					{
						case Flat:
						case Smooth:
							if (orientation == Outside)
							{
								object->normal(0.0f, 0.0f, 1.0);
							}
							else
							{
								object->normal(0.0f, 0.0f, -1.0);
							}
							break;
						default:
						case None:
							break;
					}

					for (i = 0; i <= slices; i++)
					{
						object->position(innerRadius * sinCache[i] + offset.x, innerRadius * cosCache[i] + offset.y,
						    0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							object->textureCoord(sinCache[i] / 2 + 0.5f, cosCache[i] / 2 + 0.5f);
						}
					}
					object->end();
					break;
				}
				for (j = 0; j <= loops; j++)
				{
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);

					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
					object->end();
				}
				for (i = 0; i < slices2; i++)
				{
					sintemp = sinCache[i];
					costemp = cosCache[i];
					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);

					for (j = 0; j <= loops; j++)
					{
						radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);

						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							texLow = radiusLow / outerRadius / 2;
							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
					object->end();
				}
				break;
			case Silhouette:
				if (sweepAngle < 360.0f)
				{
					for (i = 0; i <= slices; i += slices)
					{
						sintemp = sinCache[i];
						costemp = cosCache[i];
						object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
						index = 0;
						if (colour.r >= 0.0f)
							object->colour(colour);
						switch (normals)
						{
							case Flat:
							case Smooth:
								if (orientation == Outside)
								{
									object->normal(0.0f, 0.0f, 1.0);
								}
								else
								{
									object->normal(0.0f, 0.0f, -1.0);
								}
								break;
							default:
							case None:
								break;
						}

						for (j = 0; j <= loops; j++)
						{
							radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);

							object->position(
							    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, 0.0f + offset.z);
							object->index(index++);
							if (textureCoords)
							{
								texLow = radiusLow / outerRadius / 2;
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
						}
						object->end();
					}
				}
				for (j = 0; j <= loops; j += loops)
				{
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);

					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
					object->end();
					if (innerRadius == outerRadius)
						break;
				}
				break;
			default:
				break;
		}

		return object;
	}

	ManualObject* RbxAdornState::disk(SceneManager* manager, const String& name, ManualObject* object,
	    float innerRadius, float outerRadius, int slices, int loops)
	{
		return partialDisk(manager, name, object, innerRadius, outerRadius, slices, loops, 0.0f, 360.0f);
	}

	ManualObject* RbxAdornState::sphere(
	    SceneManager* manager, const String& name, ManualObject* object, float radius, int slices, int stacks)
	{
		const Ogre::Vector3& off = offset;
		if (!object)
			object = manager->createManualObject(name);
		unsigned int index = 0;

		int i, j;
		float sinCache1a[CACHE_SIZE];
		float cosCache1a[CACHE_SIZE];
		float sinCache2a[CACHE_SIZE];
		float cosCache2a[CACHE_SIZE];
		float sinCache3a[CACHE_SIZE];
		float cosCache3a[CACHE_SIZE];
		float sinCache1b[CACHE_SIZE];
		float cosCache1b[CACHE_SIZE];
		float sinCache2b[CACHE_SIZE];
		float cosCache2b[CACHE_SIZE];
		float sinCache3b[CACHE_SIZE];
		float cosCache3b[CACHE_SIZE];
		float angle;
		float zLow, zHigh;
		float sintemp1, sintemp2, sintemp3 = 0.0, sintemp4 = 0.0;
		float costemp1, costemp2 = 0.0, costemp3 = 0.0, costemp4 = 0.0;
		bool needCache2, needCache3;
		int start, finish;

		if (slices >= CACHE_SIZE)
			slices = CACHE_SIZE - 1;
		if (stacks >= CACHE_SIZE)
			stacks = CACHE_SIZE - 1;
		if (slices < 2 || stacks < 1 || radius < 0.0)
		{
			return 0;
		}

		needCache2 = needCache3 = false;

		if (normals == Smooth)
		{
			needCache2 = true;
		}

		if (normals == Flat)
		{
			if (drawStyle != Point)
			{
				needCache3 = true;
			}
			if (drawStyle == Line)
			{
				needCache2 = true;
			}
		}

		for (i = 0; i < slices; i++)
		{
			angle = 2 * Ogre::Math::PI * i / slices;
			sinCache1a[i] = sin(angle);
			cosCache1a[i] = cos(angle);
			if (needCache2)
			{
				sinCache2a[i] = sinCache1a[i];
				cosCache2a[i] = cosCache1a[i];
			}
		}

		for (j = 0; j <= stacks; j++)
		{
			angle = Ogre::Math::PI * j / stacks;
			if (needCache2)
			{
				if (orientation == Outside)
				{
					sinCache2b[j] = sin(angle);
					cosCache2b[j] = cos(angle);
				}
				else
				{
					sinCache2b[j] = -sin(angle);
					cosCache2b[j] = -cos(angle);
				}
			}
			sinCache1b[j] = radius * sin(angle);
			cosCache1b[j] = radius * cos(angle);
		}

		sinCache1b[0] = 0;
		sinCache1b[stacks] = 0;

		if (needCache3)
		{
			for (i = 0; i < slices; i++)
			{
				angle = 2 * Ogre::Math::PI * (i - 0.5) / slices;
				sinCache3a[i] = sin(angle);
				cosCache3a[i] = cos(angle);
			}
			for (j = 0; j <= stacks; j++)
			{
				angle = Ogre::Math::PI * (j - 0.5) / stacks;
				if (orientation == Outside)
				{
					sinCache3b[j] = sin(angle);
					cosCache3b[j] = cos(angle);
				}
				else
				{
					sinCache3b[j] = -sin(angle);
					cosCache3b[j] = -cos(angle);
				}
			}
		}

		sinCache1a[slices] = sinCache1a[0];
		cosCache1a[slices] = cosCache1a[0];
		if (needCache2)
		{
			sinCache2a[slices] = sinCache2a[0];
			cosCache2a[slices] = cosCache2a[0];
		}
		if (needCache3)
		{
			sinCache3a[slices] = sinCache3a[0];
			cosCache3a[slices] = cosCache3a[0];
		}

		switch (drawStyle)
		{
			case Fill:
				if (!textureCoords)
				{
					start = 1;
					finish = stacks - 1;
					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
					if (colour.r >= 0.0f)
						object->colour(colour);
					index = 0;
					object->position(0.0 + off.x, 0.0 + off.y, radius + off.z);
					object->index(index++);
					switch (normals)
					{
						case Flat:
							sintemp3 = sinCache3b[1];
							costemp3 = cosCache3b[1];
							break;
						case Smooth:
							sintemp3 = sinCache2b[1];
							costemp3 = cosCache2b[1];
							object->normal(sinCache2a[0] * sinCache2b[0], cosCache2a[0] * sinCache2b[0], cosCache2b[0]);
							break;
						default:
							break;
					}
					sintemp2 = sinCache1b[1];
					zHigh = cosCache1b[1];

					if (orientation == Outside)
					{
						for (i = slices; i >= 0; i--)
						{
							object->position(
							    sintemp2 * sinCache1a[i] + off.x, sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									if (i != slices)
									{
										object->normal(
										    sinCache3a[i + 1] * sintemp3, cosCache3a[i + 1] * sintemp3, costemp3);
									}
									break;
								case None:
								default:
									break;
							}
						}
					}
					else
					{
						for (i = 0; i <= slices; i++)
						{
							object->position(
							    sintemp2 * sinCache1a[i] + off.x, sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									object->normal(sinCache3a[i] * sintemp3, cosCache3a[i] * sintemp3, costemp3);
									break;
								case None:
								default:
									break;
							}
						}
					}
					object->end();

					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
					if (colour.r >= 0.0f)
						object->colour(colour);
					index = 0;
					object->position(0.0 + off.x, 0.0 + off.y, -radius + off.z);
					object->index(index++);

					if (orientation == Outside)
					{
						sintemp2 = sinCache1b[stacks - 1];
						zHigh = cosCache1b[stacks - 1];
						switch (normals)
						{
							case Flat:
								sintemp3 = sinCache3b[stacks];
								costemp3 = cosCache3b[stacks];
								break;
							case Smooth:
								sintemp3 = sinCache2b[stacks - 1];
								costemp3 = cosCache2b[stacks - 1];
								object->normal(sinCache2a[stacks] * sinCache2b[stacks],
								    cosCache2a[stacks] * sinCache2b[stacks], cosCache2b[stacks]);
								break;
							default:
								break;
						}
						for (i = 0; i <= slices; i++)
						{
							object->position(
							    sintemp2 * sinCache1a[i] + off.x, sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									object->normal(sinCache3a[i] * sintemp3, cosCache3a[i] * sintemp3, costemp3);
									break;
								case None:
								default:
									break;
							}
						}
					}
					else
					{
						for (i = slices; i >= 0; i--)
						{
							object->position(sinCache1b[1] * sinCache1a[i] + off.x,
							    sinCache1b[1] * cosCache1a[i] + off.y, cosCache1b[1] + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									if (i != slices)
									{
										object->normal(
										    sinCache3a[i + 1] * sintemp3, cosCache3a[i + 1] * sintemp3, costemp3);
									}
									break;
								case None:
								default:
									break;
							}
						}
					}
					object->end();
				}
				else
				{
					start = 0;
					finish = stacks;
				}
				for (j = start; j < finish; j++)
				{
					zLow = cosCache1b[j];
					zHigh = cosCache1b[j + 1];
					sintemp1 = sinCache1b[j];
					sintemp2 = sinCache1b[j + 1];
					switch (normals)
					{
						case Flat:
							sintemp4 = sinCache3b[j + 1];
							costemp4 = cosCache3b[j + 1];
							break;
						case Smooth:
							if (orientation == Outside)
							{
								sintemp3 = sinCache2b[j + 1];
								costemp3 = cosCache2b[j + 1];
								sintemp4 = sinCache2b[j];
								costemp4 = cosCache2b[j];
							}
							else
							{
								sintemp3 = sinCache2b[j];
								costemp3 = cosCache2b[j];
								sintemp4 = sinCache2b[j + 1];
								costemp4 = cosCache2b[j + 1];
							}
							break;
						default:
							break;
					}

					std::vector<Ogre::Vector3> positions;
					std::vector<Ogre::Vector3> normalsCache;
					Ogre::Vector3 currentNormal;
					if (j == start)
					{
						object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
						index = 0;
					}
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						switch (normals)
						{
							case Smooth:
								currentNormal =
								    Ogre::Vector3(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
								break;
							case Flat:
							case None:
							default:
								break;
						}
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j + 1) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
									    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
									    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
						switch (normals)
						{
							case Smooth:
								currentNormal =
								    Ogre::Vector3(sinCache2a[i] * sintemp4, cosCache2a[i] * sintemp4, costemp4);
								break;
							case Flat:
								currentNormal =
								    Ogre::Vector3(sinCache3a[i] * sintemp4, cosCache3a[i] * sintemp4, costemp4);
								break;
							case None:
							default:
								break;
						}
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
									    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j + 1) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
									    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
					}
					if (j == finish - 1)
						object->end();
				}
				break;
			case Point:
				object->begin("", Ogre::RenderOperation::OT_POINT_LIST);
				index = 0;
				if (colour.r >= 0.0f)
					object->colour(colour);
				for (j = 0; j <= stacks; j++)
				{
					sintemp1 = sinCache1b[j];
					costemp1 = cosCache1b[j];
					switch (normals)
					{
						case Flat:
						case Smooth:
							sintemp2 = sinCache2b[j];
							costemp2 = cosCache2b[j];
							break;
						default:
							break;
					}
					for (i = 0; i < slices; i++)
					{
						object->position(
						    sintemp1 * sinCache1a[i] + off.x, sintemp1 * cosCache1a[i] + off.y, costemp1 + off.z);
						object->index(index++);
						switch (normals)
						{
							case Flat:
							case Smooth:
								object->normal(sinCache2a[i] * sintemp2, cosCache2a[i] * sintemp2, costemp2);
								break;
							case None:
							default:
								break;
						}

						zLow = j * radius / stacks;

						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
						}
					}
				}
				object->end();
				break;
			case Line:
			case Silhouette:
				for (j = 1; j < stacks; j++)
				{
					sintemp1 = sinCache1b[j];
					costemp1 = cosCache1b[j];
					switch (normals)
					{
						case Flat:
						case Smooth:
							sintemp2 = sinCache2b[j];
							costemp2 = cosCache2b[j];
							break;
						default:
							break;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						object->position(
						    sintemp1 * sinCache1a[i] + off.x, sintemp1 * cosCache1a[i] + off.y, costemp1 + off.z);
						object->index(index++);
						switch (normals)
						{
							case Flat:
								object->normal(sinCache3a[i] * sintemp2, cosCache3a[i] * sintemp2, costemp2);
								break;
							case Smooth:
								object->normal(sinCache2a[i] * sintemp2, cosCache2a[i] * sintemp2, costemp2);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				for (i = 0; i < slices; i++)
				{
					sintemp1 = sinCache1a[i];
					costemp1 = cosCache1a[i];
					switch (normals)
					{
						case Flat:
						case Smooth:
							sintemp2 = sinCache2a[i];
							costemp2 = cosCache2a[i];
							break;
						default:
							break;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (j = 0; j <= stacks; j++)
					{
						object->position(
						    sintemp1 * sinCache1b[j] + off.x, costemp1 * sinCache1b[j] + off.y, cosCache1b[j] + off.z);
						object->index(index++);
						switch (normals)
						{
							case Flat:
								object->normal(sintemp2 * sinCache3b[j], costemp2 * sinCache3b[j], cosCache3b[j]);
								break;
							case Smooth:
								object->normal(sintemp2 * sinCache2b[j], costemp2 * sinCache2b[j], cosCache2b[j]);
								break;
							case None:
							default:
								break;
						}

						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				break;
			default:
				break;
		}

		return object;
	}

// Ogre::VisualEngine: Roblox's owner of the Ogre Root, scene manager, camera and render window.
// INFERRED: +0x1c (4 bytes of the frame history) is never read or written; size 0x808 requires it.

	Root* sRoot;
	static DWORD sVideoMemory;
	static bool sVideoMemoryQueried;

	// Queries video memory through DirectDraw once and returns the cached value.
	DWORD getVideoMemory()
	{
		if (!sVideoMemoryQueried)
		{
			CoInitialize(0);
			LPDIRECTDRAW2 directDraw = 0;
			DWORD freeMemory = 0;
			if (SUCCEEDED(CoCreateInstance(CLSID_DirectDraw, 0, CLSCTX_INPROC_SERVER, IID_IDirectDraw2,
			        reinterpret_cast<void**>(&directDraw))))
			{
				directDraw->Initialize(0);
				DDSCAPS caps;
				caps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
				if (FAILED(directDraw->GetAvailableVidMem(&caps, &sVideoMemory, &freeMemory)))
				{
					sVideoMemory = 0;
					freeMemory = 0;
				}
				directDraw->Release();
			}
			CoUninitialize();
			sVideoMemoryQueried = true;
		}
		return sVideoMemory;
	}

	void destroyRoot()
	{
		if (sRoot)
		{
			delete sRoot;
			sRoot = 0;
		}
	}

	// Unloads resources that nothing else references, keeping names that match the patterns.
	void releaseUnusedResources(ResourceManager& manager, const String& type, const StringVector& keepPatterns)
	{
		StringVector names;
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			const String& name = resource->getName();
			if (resource.useCount() == ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS + 1 &&
			    resource->getGroup() != ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME)
			{
				for (int i = 0; i < static_cast<int>(keepPatterns.size()); ++i)
				{
					if (StringUtil::match(name, keepPatterns[i], true))
						goto nextResource;
				}
				names.push_back(name);
			}
			else if (resource.useCount() <= ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS)
			{
				LogManager::getSingleton().logMessage(
				    "Strange rc: " + StringConverter::toString(resource.useCount()) + "for " + name);
			}
		nextResource:;
		}
		for (int i = 0; i < static_cast<int>(names.size()); ++i)
		{
			ResourcePtr resource = manager.getByName(names[i]);
			manager.remove(resource);
			if (resource.useCount() != 1)
				LogManager::getSingleton().logMessage(String("Wrong ref count ") +
				    StringConverter::toString(resource.useCount()) + " for " + type + " " + resource->getName());
			else
				LogManager::getSingleton().logMessage(String("delete: ") + type + " " + resource->getName());
		}
	}

	// Logs every resource in a manager with its reference count and group.
	void dumpResources(ResourceManager& manager, const String& type)
	{
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		int index = 0;
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			LogManager::getSingleton().logMessage(type + StringConverter::toString(index) +
			    "(rc=" + StringConverter::toString(resource.useCount()) + ") " + resource->getName() +
			    " grp=" + resource->getGroup());
			++index;
		}
	}

	FrameHistory::FrameHistory() : count(0) {}

	void FrameHistory::push(const Frame& frame)
	{
		frames[count % 100] = frame;
		++count;
	}

	// Returns the frame recorded the given number of frames ago.
	FrameHistory::Frame* FrameHistory::get(int ago)
	{
		int index = count - ago - 1;
		return &frames[index % 100];
	}

	// Frames recorded so far.
	int FrameHistory::getCount() const
	{
		return count;
	}

	// Returns the median of the last n frame times, or -1 if there are too few.
	float FrameHistory::median(int n)
	{
		if (n > 99 || count < n)
			return -1.0f;
		std::vector<float> values(n);
		values.clear();
		for (int i = 1; i <= n; ++i)
			values.push_back(frames[(count - i) % 100].time);
		std::sort(values.begin(), values.end());
		return values[n / 2];
	}

	VisualEngine::VisualEngine()
	    : sceneManager(0), camera(0), renderTarget(0), viewport(0), twoD(0), largeVertexBufferSetting(-1)
	{
	}

	// Tears down the scene and render target and releases unused Ogre resources.
	VisualEngine::~VisualEngine()
	{
		if (!sRoot)
			return;
		if (sceneManager)
			sRoot->destroySceneManager(sceneManager);
		if (renderTarget)
			sRoot->detachRenderTarget(renderTarget);
		delete twoD;

		StringVector textureKeep;
		StringVector materialKeep;
		StringVector meshKeep;
		releaseUnusedResources(MaterialManager::getSingleton(), "Material", materialKeep);
		releaseUnusedResources(TextureManager::getSingleton(), "Texture", textureKeep);
		releaseUnusedResources(MeshManager::getSingleton(), "Mesh", materialKeep);
		dumpResources(MaterialManager::getSingleton(), "matl");
		dumpResources(TextureManager::getSingleton(), "tex");
		dumpResources(MeshManager::getSingleton(), "mesh");

		boost::call_once(&initializeGeometryContext, geometryOnce);
		std::map<RbxSubMesh*, String>& names = geometryContext->names;
		LogManager::getSingleton().logMessage("RBX sms c=" + StringConverter::toString(names.size()));
		if (!names.empty())
		{
			String remaining;
			for (std::map<RbxSubMesh*, String>::const_iterator it = names.begin(); it != names.end(); ++it)
				remaining += " " + it->second;
			LogManager::getSingleton().logMessage("RBX sms remaining: " + remaining);
		}

		MeshPtr mesh(MeshManager::getSingleton().getByName("rbxvb"));
		if (!mesh.isNull())
		{
			int total = mesh->getNumSubMeshes();
			int used = 0;
			for (int i = 0; i < total; ++i)
				if (mesh->getSubMesh(i)->indexData)
					++used;
			LogManager::getSingleton().logMessage("RBX sm c=" + StringConverter::toString(used));
		}
		if (RbxSceneNode::spheres)
			LogManager::getSingleton().logMessage(
			    "RBX sm2sph c=" + StringConverter::toString(RbxSceneNode::spheres->size()));
	}

	// Values of initialize's api argument.
	enum
	{
		ApiDirect3D9 = 0,
		ApiOpenGL = 1
	};

	// Creates the Ogre root, render system, window, scene manager and resources.
	void VisualEngine::initialize(int api, HWND hwnd, int width, int height, int antialiasMode, std::string logFile)
	{
		try
		{
			if (!sRoot)
			{
				sRoot = new Root("", "", logFile);
				static RbxSceneManagerFactory factory;
				sRoot->addSceneManagerFactory(&factory);
				ResourceGroupManager::getSingleton().initialiseResourceGroup("General");
				ResourceGroupManager::getSingleton().addResourceLocation(".", "FileSystem", "General");
				if (api == ApiDirect3D9)
				{
					try
					{
						sRoot->loadPlugin("rgdx.dll");
					}
					catch (std::exception& e)
					{
						LogManager::getSingleton().logMessage("Error loading DX9 render system.\n");
						destroyRoot();
						throw std::runtime_error(
						    std::string("Cannot initialize graphics; installation error likely. Error: ") + e.what());
					}
				}
				else if (api == ApiOpenGL)
				{
					try
					{
						sRoot->loadPlugin("rggl.dll");
					}
					catch (...)
					{
						LogManager::getSingleton().logMessage("Error loading OGL render system.\n");
						destroyRoot();
						throw std::runtime_error("Cannot initialize graphics; installation error likely.");
					}
				}
				try
				{
					sRoot->loadPlugin("rgpar.dll");
				}
				catch (...)
				{
					LogManager::getSingleton().logMessage("Error loading particle system.\n");
					destroyRoot();
					throw std::runtime_error("Cannot initialize gfx component; installation error likely.");
				}
				RenderSystemList* renderers = sRoot->getAvailableRenderers();
				sRoot->setRenderSystem(*renderers->begin());
				ConfigOptionMap& config = Root::getSingleton().getRenderSystem()->getConfigOptions();
				ConfigOptionMap::iterator precision = config.find("Floating-point mode");
				if (precision != config.end() && precision->second.currentValue != "Consistent")
				{
					precision->second.currentValue = "Consistent";
					LogManager::getSingleton().logMessage("NOTE forcing Floating-point mode to be Consistent");
				}
				sRoot->initialise(false);
			}

			videoMemorySize = getVideoMemory();
			ConfigOptionMap& options = Root::getSingleton().getRenderSystem()->getConfigOptions();

			static int windowCount = 0;
			char name[8];
			_snprintf(name, 8, "win%d", windowCount++);

			NameValuePairList params;
			params["externalWindowHandle"] = StringConverter::toString((unsigned long)hwnd);

			bool found = false;
			ConfigOptionMap::iterator videoMode = options.find("Video Mode");
			if (videoMode != options.end())
			{
				ConfigOption& option = videoMode->second;
				for (int i = 0; i < static_cast<int>(option.possibleValues.size()); ++i)
					if (StringUtil::match(option.possibleValues[i], "*32-bit*", false))
					{
						found = true;
						break;
					}
			}
			if (!found)
			{
				params["colourDepth"] = 16;
				LogManager::getSingleton().logMessage("RBX warning 16-bit color");
			}

			// antialiasMode and antialiasing use CRenderSettings::AntialiasingMode: 0 auto, 1 on, 2 off.
			if (antialiasMode == 0 || antialiasMode == 1)
			{
				ConfigOptionMap::iterator aa = options.find("Anti aliasing");
				int best = -1;
				if (aa != options.end())
				{
					StringVector& values = aa->second.possibleValues;
					for (int i = 0; i < static_cast<int>(values.size()); ++i)
					{
						if (values[i] == "NonMaskable 1")
						{
							if (best < 1)
								best = 1;
						}
						else if (values[i] == "NonMaskable 2")
						{
							if (best < 2)
								best = 2;
						}
						else if (values[i] == "NonMaskable 3")
						{
							if (best < 3)
								best = 3;
						}
						else if (values[i] == "NonMaskable 4")
						{
							if (best < 4)
								best = 4;
						}
					}
				}
				if (best >= 4)
				{
					params["FSAA"] = "1";
					params["FSAAQuality"] = "0";
					LogManager::getSingleton().logMessage("RBX antiliasing is on\n");
					antialiasing = 1;
				}
				else
				{
					LogManager::getSingleton().logMessage("RBX antiliasing is off\n");
					antialiasing = 2;
				}
			}
			else if (antialiasMode == 2)
			{
				antialiasing = 2;
			}

			try
			{
				renderTarget = sRoot->createRenderWindow(name, width, height, false, &params);
			}
			catch (...)
			{
				LogManager::getSingleton().logMessage("Error createRenderWindow.\n");
				throw std::runtime_error("Cannot open window.");
			}

			if (api == ApiDirect3D9)
			{
				try
				{
					IDirect3DSurface9* surface;
					renderTarget->getCustomAttribute("D3DZBUFFER", &surface);
					D3DSURFACE_DESC desc;
					if (SUCCEEDED(surface->GetDesc(&desc)))
					{
						switch (desc.Format)
						{
							case D3DFMT_D16_LOCKABLE:
							case D3DFMT_D16:
								zBufferBits = 16;
								break;
							case D3DFMT_D15S1:
								zBufferBits = 15;
								break;
							case D3DFMT_D32:
							case D3DFMT_D32F_LOCKABLE:
								zBufferBits = 32;
								break;
							case D3DFMT_D24S8:
							case D3DFMT_D24X8:
							case D3DFMT_D24X4S4:
							case D3DFMT_D24FS8:
								zBufferBits = 24;
								break;
							default:
								zBufferBits = 32;
								LogManager::getSingleton().logMessage("RBX unknown zbuffer format");
								break;
						}
					}
					else
					{
						zBufferBits = 24;
					}
				}
				catch (...)
				{
					zBufferBits = 24;
				}
			}
			else
			{
				zBufferBits = -1;
			}
			LogManager::getSingleton().logMessage("RBX zbuffer bits " + StringConverter::toString(zBufferBits));

			unsigned int maxVertexIndex = (unsigned int)-1;
			softwareVertexProcessing = false;
			textureSquareOnly = false;
			supportDepthBias = true;
			if (api == ApiDirect3D9)
			{
				try
				{
					IDirect3DDevice9* device;
					renderTarget->getCustomAttribute("D3DDEVICE", &device);
					D3DCAPS9 caps;
					device->GetDeviceCaps(&caps);
					maxVertexIndex = caps.MaxVertexIndex;
					LogManager::getSingleton().logMessage(
					    "RBX maxVertexIndex=" + StringConverter::toString(maxVertexIndex));
					softwareVertexProcessing = device->GetSoftwareVertexProcessing() != 0;
					LogManager::getSingleton().logMessage(
					    "RBX softwareVertexProcessing=" + StringConverter::toString(softwareVertexProcessing));
					bool& squareOnly = textureSquareOnly;
					squareOnly = (static_cast<BYTE>(caps.TextureCaps) & D3DPTEXTURECAPS_SQUAREONLY) != 0;
					LogManager::getSingleton().logMessage(
					    "RBX textureSquareOnly=" + StringConverter::toString(textureSquareOnly));
					bool& depthBias = supportDepthBias;
					depthBias = (caps.RasterCaps & D3DPRASTERCAPS_DEPTHBIAS) != 0;
					LogManager::getSingleton().logMessage(
					    "RBX supportDepthBias=" + StringConverter::toString(supportDepthBias));
				}
				catch (...)
				{
				}
			}

			ConfigOptionMap::const_iterator renderingDevice = options.find("Rendering Device");
			String deviceName;
			if (renderingDevice != options.end())
				deviceName = renderingDevice->second.currentValue;
			else
				deviceName = "Unknown";
			LogManager::getSingleton().logMessage("RBX device=" + deviceName);
			LogManager::getSingleton().logMessage("RBX vidMemSize=" + StringConverter::toString(videoMemorySize));

			bool smallBuffers = maxVertexIndex < 0x10000 || StringUtil::match(deviceName, "*Intel*", false) ||
			    StringUtil::match(deviceName, "*GeForce*MX*", false) || videoMemorySize / (1024 * 1024) < 32;
			if (smallBuffers)
			{
				LogManager::getSingleton().logMessage("RBX useLargeVertexBuffer=false");
				useLargeVertexBufferAdorn = false;
				useLargeVertexBuffer = false;
			}
			else
			{
				LogManager::getSingleton().logMessage("RBX useLargeVertexBuffer=true");
				useLargeVertexBufferAdorn = true;
				useLargeVertexBuffer = true;
			}
			if (largeVertexBufferSetting == 0)
			{
				useLargeVertexBufferAdorn = false;
				useLargeVertexBuffer = false;
			}
			else if (largeVertexBufferSetting == 1)
			{
				useLargeVertexBufferAdorn = true;
				useLargeVertexBuffer = true;
			}

			if (StringUtil::match(deviceName, "*Savage*") && !textureSquareOnly)
			{
				LogManager::getSingleton().logMessage("RBX Savage lies");
				textureSquareOnly = true;
			}

			static int sceneCount = 0;
			String sceneName = String("sm") + StringConverter::toString(sceneCount++);
			sceneManager = dynamic_cast<RbxSceneManager*>(sRoot->createSceneManager("RbxSceneManager", sceneName));
			camera = sceneManager->createCamera("Camera");
			camera->setAutoAspectRatio(true);
			camera->setNearClipDistance(5.0f);
			viewport = renderTarget->addViewport(camera);
			viewport->setBackgroundColour(ColourValue(0, 0, 0));
			camera->setAspectRatio(Real(width) / height);
			ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
			if (videoMemorySize > 0)
				TextureManager::getSingleton().setMemoryBudget(videoMemorySize);
			twoD = new TwoDManager();
			twoD->setup(sceneManager, renderTarget, RENDER_QUEUE_OVERLAY, true, false);
		}
		catch (Ogre::Exception& e)
		{
			throw std::runtime_error(e.getDescription().c_str());
		}
	}

	Vector3 toVector3(const G3D::Vector3& vector)
	{
		return Vector3(vector.x, vector.y, vector.z);
	}

	ColourValue toColourValue(const G3D::Color4& colour)
	{
		return ColourValue(colour.r, colour.g, colour.b, colour.a);
	}

	// Creates a submesh with a 16 or 32 bit static index buffer.
	SubMesh* GeometryBuilder::createIndices(
	    const MeshPtr& mesh, const unsigned short* indices16, const unsigned* indices32, unsigned triangles)
	{
		boost::call_once(initializeGeometryContext, geometryOnce);
		boost::recursive_mutex::scoped_lock lock(geometryContext->mutex);
		SubMesh* submesh = mesh->createSubMesh();
		size_t count = triangles * 3;
		HardwareIndexBufferSharedPtr buffer = HardwareBufferManager::getSingleton().createIndexBuffer(
		    indices16 ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT, count,
		    HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		buffer->writeData(0, buffer->getSizeInBytes(),
		    indices16 ? static_cast<const void*>(indices16) : static_cast<const void*>(indices32), true);
		submesh->useSharedVertices = true;
		submesh->indexData->indexBuffer = buffer;
		submesh->indexData->indexCount = count;
		submesh->indexData->indexStart = 0;
		return submesh;
	}
}

namespace RBX
{
	// Builds Ogre vertex buffers from position, normal, colour and texture coordinate arrays.
	// INFERRED: receiver and signature (00679ae0).
	Ogre::VertexData* OgreUtil::createVertexData(const Ogre::Vector3* positions, unsigned int count,
	    const Ogre::Vector3* normals, const G3D::Color4* colors, const float* texCoords)
	{
		Ogre::RenderSystem* rs = Ogre::Root::getSingleton().getRenderSystem();
		Ogre::VertexData* vd = new Ogre::VertexData();
		vd->vertexCount = count;
		Ogre::VertexDeclaration* decl = vd->vertexDeclaration;
		unsigned short source = 0;
		decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION);
		unsigned int vsize = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
		Ogre::HardwareVertexBufferSharedPtr vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
		    vsize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		vbuf->writeData(0, vbuf->getSizeInBytes(), positions, true);
		Ogre::VertexBufferBinding* bind = vd->vertexBufferBinding;
		bind->setBinding(source, vbuf);
		++source;
		if (colors)
		{
			std::vector<Ogre::uint32> colourData;
			colourData.resize(count);
			for (unsigned int i = 0; i < count; ++i)
			{
				float ca = colors[i].r;
				float cb = colors[i].r;
				float cg = colors[i].r;
				float cr = colors[i].r;
				Ogre::ColourValue c(cr, cg, cb, ca);
				rs->convertColourValue(c, &colourData[i]);
			}
			decl->addElement(source, 0, Ogre::VET_COLOUR, Ogre::VES_DIFFUSE);
			unsigned int csize = Ogre::VertexElement::getTypeSize(Ogre::VET_COLOUR);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    csize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), &colourData[0], true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (normals)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_NORMAL);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), normals, true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (texCoords)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT2);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), texCoords, true);
			bind->setBinding(source, vbuf);
		}
		return vd;
	}
}

namespace Ogre
{
	// Replaces a mesh's shared vertex data and sets its bounds.
	// INFERRED method name; 00679e70 replaces Mesh::sharedVertexData (+0x1e4),
	void GeometryBuilder::update(MeshPtr& mesh, const float* vertices, unsigned vertexCount, const float* normals,
	    const float* colours, const float* texCoords, const Vector3* minimum, const Vector3* maximum)
	{
		if (mesh->sharedVertexData)
		{
			delete mesh->sharedVertexData;
			mesh->sharedVertexData = 0;
		}
		mesh->sharedVertexData = createVertexData(vertices, vertexCount, normals, colours, texCoords);
		Vector3 difference;
		if (minimum && maximum)
		{
			mesh->_setBounds(
			    AxisAlignedBox(minimum->x, minimum->y, minimum->z, maximum->x, maximum->y, maximum->z), true);
			difference.z = maximum->z - minimum->z;
			difference.y = maximum->y - minimum->y;
			difference.x = maximum->x - minimum->x;
			mesh->_setBoundingSphereRadius(
			    static_cast<float>(sqrt(static_cast<double>(difference.squaredLength()))) * 0.5f);
		}
		else
		{
			Vector3 low(1.0e9f, 1.0e9f, 1.0e9f), high(-1.0e9f, -1.0e9f, -1.0e9f);
			for (unsigned i = 0; i < 3 * vertexCount; i += 3)
			{
				if (low.x > vertices[i])
					low.x = vertices[i];
				if (low.y > vertices[i + 1])
					low.y = vertices[i + 1];
				if (low.z > vertices[i + 2])
					low.z = vertices[i + 2];
				if (high.x < vertices[i])
					high.x = vertices[i];
				if (high.y < vertices[i + 1])
					high.y = vertices[i + 1];
				if (high.z < vertices[i + 2])
					high.z = vertices[i + 2];
			}
			mesh->_setBounds(AxisAlignedBox(low.x, low.y, low.z, high.x, high.y, high.z), true);
			difference.z = high.z - low.z;
			difference.y = high.y - low.y;
			difference.x = high.x - low.x;
			mesh->_setBoundingSphereRadius(
			    static_cast<float>(sqrt(static_cast<double>(difference.squaredLength()))) * 0.5f);
		}
	}

// INFERRED: 0067c130 inlines box construction but imports Vector3::length (unlike 0067bcc0).

	// Creates an indexed submesh with its own vertex and index buffers.
	// INFERRED: method and signature (0067c130); fields from its allocation and stores.
	RbxSubMesh* GeometryBuilder::createIndexed(const float* vertices, unsigned vertexCount, const float* normals,
	    const float* colours, const float* texCoords, const unsigned short* indices16, const unsigned* indices32,
	    unsigned triangleCount, Vector3* minimum, Vector3* maximum)
	{
		boost::call_once(initializeGeometryContext, geometryOnce);
		GeometryContext* context = geometryContext;
		boost::recursive_mutex::scoped_lock lock(context->mutex);
		RbxSubMesh* result = new RbxSubMesh;
		result->parent = 0;
		result->vertexData = createVertexData(vertices, vertexCount, normals, colours, texCoords);
		result->useSharedVertices = false;
		unsigned indexCount = 3 * triangleCount;
		HardwareIndexBufferSharedPtr buffer = HardwareBufferManager::getSingleton().createIndexBuffer(
		    indices16 ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT, indexCount,
		    HardwareBuffer::HBU_STATIC_WRITE_ONLY, false);
		buffer->writeData(
		    0, buffer->getSizeInBytes(), indices16 ? static_cast<const void*>(indices16) : indices32, true);
		result->indexData->indexBuffer = buffer;
		result->indexData->indexCount = indexCount;
		result->indexData->indexStart = 0;
		{
			Vector3 low(1.0e9f, 1.0e9f, 1.0e9f), high(-1.0e9f, -1.0e9f, -1.0e9f);
			for (unsigned i = 0; i < 3 * vertexCount; i += 3)
			{
				if (low.x > vertices[i])
					low.x = vertices[i];
				if (low.y > vertices[i + 1])
					low.y = vertices[i + 1];
				if (low.z > vertices[i + 2])
					low.z = vertices[i + 2];
				if (high.x < vertices[i])
					high.x = vertices[i];
				if (high.y < vertices[i + 1])
					high.y = vertices[i + 1];
				if (high.z < vertices[i + 2])
					high.z = vertices[i + 2];
			}
			*minimum = low;
			*maximum = high;
			AxisAlignedBox bounds(low.x, low.y, low.z, high.x, high.y, high.z);
			result->bounds = bounds;
			result->radius = bounds.getHalfSize().length();
		}
		std::string name = "sms" + StringConverter::toString(context->counter++);
		context->names[result] = name;
		LogManager::getSingleton().logMessage("RBX cr " + name, LML_NORMAL, false);
		return result;
	}

	// Inferred receiver and signature; adapted from existing vertex-data implementation.
	Ogre::VertexData* GeometryBuilder::createVertexData(
	    const float* positions, unsigned int count, const float* normals, const float* colors, const float* texCoords)
	{
		Ogre::RenderSystem* rs = Ogre::Root::getSingleton().getRenderSystem();
		Ogre::VertexData* vd = new Ogre::VertexData();
		vd->vertexCount = count;
		Ogre::VertexDeclaration* decl = vd->vertexDeclaration;
		unsigned short source = 0;
		decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION);
		unsigned int vsize = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
		Ogre::HardwareVertexBufferSharedPtr vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
		    vsize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		vbuf->writeData(0, vbuf->getSizeInBytes(), positions, true);
		Ogre::VertexBufferBinding* bind = vd->vertexBufferBinding;
		bind->setBinding(source, vbuf);
		++source;
		if (colors)
		{
			std::vector<Ogre::uint32> colourData;
			colourData.resize(count);
			for (unsigned int i = 0; i < count; ++i)
			{
				float ca = colors[i * 4];
				float cb = colors[i * 4];
				float cg = colors[i * 4];
				float cr = colors[i * 4];
				Ogre::ColourValue c(cr, cg, cb, ca);
				rs->convertColourValue(c, &colourData[i]);
			}
			decl->addElement(source, 0, Ogre::VET_COLOUR, Ogre::VES_DIFFUSE);
			unsigned int csize = Ogre::VertexElement::getTypeSize(Ogre::VET_COLOUR);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    csize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), &colourData[0], true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (normals)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_NORMAL);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), normals, true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (texCoords)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT2);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), texCoords, true);
			bind->setBinding(source, vbuf);
		}
		return vd;
	}

	// Creates a named manual mesh from raw geometry and sets its bounds.
	// INFERRED: name create (0067bcc0).
	MeshPtr GeometryBuilder::create(const char* name, const char* group, const float* vertices, unsigned vertexCount,
	    const float* normals, const float* colours, const float* texCoords, const Vector3* minimum,
	    const Vector3* maximum)
	{
		boost::call_once(initializeGeometryContext, geometryOnce);
		boost::recursive_mutex::scoped_lock lock(geometryContext->mutex);
		MeshPtr mesh = MeshManager::getSingleton().createManual(name, group, 0);
		update(mesh, vertices, vertexCount, normals, colours, texCoords, minimum, maximum);
		float radius;
		if (minimum && maximum)
		{
			mesh->_setBounds(
			    AxisAlignedBox(minimum->x, minimum->y, minimum->z, maximum->x, maximum->y, maximum->z), true);
			// INFERRED: written per component: the subtraction runs z, y, x (0067be44).
			Vector3 difference;
			difference.z = maximum->z - minimum->z;
			difference.y = maximum->y - minimum->y;
			difference.x = maximum->x - minimum->x;
			double r = sqrt(static_cast<double>(difference.squaredLength()));
			radius = static_cast<float>(r);
		}
		else
		{
			Vector3 low(1.0e9f, 1.0e9f, 1.0e9f), high(-1.0e9f, -1.0e9f, -1.0e9f);
			for (unsigned i = 0; i < 3 * vertexCount; i += 3)
			{
				if (low.x > vertices[i])
					low.x = vertices[i];
				if (low.y > vertices[i + 1])
					low.y = vertices[i + 1];
				if (low.z > vertices[i + 2])
					low.z = vertices[i + 2];
				if (high.x < vertices[i])
					high.x = vertices[i];
				if (high.y < vertices[i + 1])
					high.y = vertices[i + 1];
				if (high.z < vertices[i + 2])
					high.z = vertices[i + 2];
			}
			mesh->_setBounds(AxisAlignedBox(low.x, low.y, low.z, high.x, high.y, high.z), true);
			Vector3 difference;
			difference.z = high.z - low.z;
			difference.y = high.y - low.y;
			difference.x = high.x - low.x;
			radius = sqrt(difference.squaredLength());
		}
		mesh->_setBoundingSphereRadius(radius * 0.5f);
		mesh->load(false);
		return mesh;
	}
}
