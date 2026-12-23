// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/TextureProxy2008.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/GImage.h>
#include <GLG3D/TextureFormat.h>
#include <G3D/format.h>
#include <leaves2008/StandardOut2008.h>
#include <algorithm>
#include <cstdio>
#include <sys/stat.h>
#include <io.h>
#include <sstream>

// INFERRED: names of the three unit-local helpers below are descriptive (no symbols); bodies from 007b80f0 /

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

// INFERRED: external linkage (resolve calls it cdecl with both arguments on the stack, unlike the static 007b80f0).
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
		    : loaded(false),
		      textureManager(NULL),
		      root(root)
		{
			this->filename = "";
		}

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
							shadePixel(shadeColor, colorTable[j]);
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
									    (int)(image.width * floatProperty), (int)(image.height * floatProperty));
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
		    : TextureProxy(textureManager, filename, false),
		      scalar(0.0f)
		{
		}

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
						shadePixel(color, colorTable[j]);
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
}

// Absorbs Fn_007b8610.cpp (twin unit, removed).

namespace RBX
{
	namespace RenderNew
	{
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
		    : loaded(false),
		      textureManager(NULL),
		      root(root)
		{
			this->filename = "";
		}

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
		    : TextureProxy(textureManager, filename, false),
		      scalar(0.0f)
		{
		}
	}
}
