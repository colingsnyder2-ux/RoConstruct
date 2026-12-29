// TextureProxy.cpp
// Lazily loaded textures: tinting, colour atlases, scaled disk cache and cleanup.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/TextureProxy.h"
#include "OgreRbx/VisualEngine.h"
#include <OgreTextureManager.h>
#include <OgreBitwise.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include <OgreException.h>

// INFERRED: helper names and signatures.
#include "v8datamodel/BrickColor.h"
#include "util/StandardOut.h"
#include "GlobalSettingsValues.h"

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
}

#include "RenderLib/Material.h"
#include <OgreMaterialManager.h>

namespace RBX
{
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

#include "RenderLib/EffectSettings.h"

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
	}
}

#include <GLG3D/Draw.h>

namespace RBX
{
	namespace Render
	{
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
