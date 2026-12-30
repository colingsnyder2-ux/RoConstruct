// TwoDManager.cpp
// Ogre TwoDManager 2D quad/line batching and RbxFont text renderer.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "G3D/BinaryInput.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreLogManager.h>
#include "OgreRbx/TwoDManager.h"
#include "OgreRbx/VRbxFont.h"
#include "OgreRbx/VisualEngine.h"
#include "G3D/fileutils.h"
#include "OgreRbx/RbxSubEntity.h"
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/RbxSubMesh.h"
#include <OgreEntity.h>
#include <OgreEdgeListBuilder.h>

using namespace Ogre;

struct Batch
{
	ResourceHandle texture;
	RenderOperation::OperationType points;
	int mode;
	unsigned count;
};

// TwoDManager::Quad::mode for line lists; triangle lists use 0.
enum
{
	LineRectangle = 0,
	SingleLine = 1
};

// List iterator post-increment.
template <>
template <>
__declspec(noinline) std::list<Batch>::_Iterator<true> std::list<Batch>::_Iterator<true>::operator++(int)
{
	_Myt_iter result = *this;
	++*this;
	return result;
}

struct CmdIt : std::list<TwoDManager::Quad>::iterator
{
	__declspec(noinline) TwoDManager::Quad& get() const
	{
		return **this;
	}
};

struct BatchIt : std::list<Batch>::iterator
{
	__declspec(noinline) Batch& get() const
	{
		return **this;
	}
};

// Batches the queued 2D quads and draws them.
void TwoDManager::render()
{
	RenderSystem* rs = Root::getSingleton().getRenderSystem();
	std::list<TwoDManager::Quad>::iterator i, end;
	std::list<Batch> batches;
	if (quads.empty())
		return;
	end = quads.end();
	i = quads.begin();
	unsigned vertexCount = 0;
	for (; i != end; i++)
	{
		if (i->operationType == RenderOperation::OT_TRIANGLE_LIST)
			vertexCount += 6;
		else if (i->mode == LineRectangle)
			vertexCount += 8;
		else
			vertexCount += 2;
	}
	unsigned capacity = vertexCount;
	if (capacity < 120)
		capacity = 120;
	if (vertexBuffer.isNull() || vertexBuffer->getNumVertices() < capacity)
	{
		if (!vertexBuffer.isNull())
		{
			delete renderOp.vertexData;
			renderOp.vertexData = 0;
			vertexBuffer.setNull();
		}
		createVertexBuffer(capacity);
		if (vertexBuffer.isNull())
		{
			LogManager::getSingleton().logMessage("TwoDManager: failed to create hardware buffer\n", LML_NORMAL, false);
			return;
		}
	}
	float* buffer = static_cast<float*>(vertexBuffer->lock(HardwareBuffer::HBL_DISCARD));
	RGBA* colourOut;
	i = quads.begin();
	Batch batch;
	batch.texture = i->texture;
	batch.points = i->operationType;
	batch.mode = i->mode;
	batch.count = 0;
	while (i != end)
	{
		unsigned written;
		float* out = buffer;
		if (batch.points == RenderOperation::OT_TRIANGLE_LIST)
		{
			*out++ = i->left;
			*out++ = i->bottom;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out++ = i->v1;
			*out++ = i->right;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u1;
			*out++ = i->v0;
			*out++ = i->left;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out++ = i->v0;
			*out++ = i->left;
			*out++ = i->bottom;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out++ = i->v1;
			*out++ = i->right;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u1;
			*out++ = i->v0;
			*out++ = i->right;
			*out++ = i->bottom;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u1;
			*out++ = i->v1;
			written = 6;
		}
		else
		{
			*out++ = i->left;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out = i->v0;
			if (batch.mode == LineRectangle)
			{
				out[1] = i->right;
				out += 2;
				*out++ = i->top;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->right;
				*out++ = i->top;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->right;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->right;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->left;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->left;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = static_cast<const CmdIt&>(i).get().left;
				*out++ = static_cast<const CmdIt&>(i).get().top;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = static_cast<const CmdIt&>(i).get().colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = static_cast<const CmdIt&>(i).get().u0;
				*out++ = static_cast<const CmdIt&>(i).get().v0;
				written = 8;
			}
			else
			{
				out[1] = static_cast<const CmdIt&>(i).get().right;
				out += 2;
				*out++ = static_cast<const CmdIt&>(i).get().bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = static_cast<const CmdIt&>(i).get().colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = static_cast<const CmdIt&>(i).get().u0;
				*out++ = static_cast<const CmdIt&>(i).get().v0;
				written = 2;
			}
		}
		batch.count += written;
		buffer = out;
		i++;
		if (i == end || batch.texture != i->texture || batch.points != static_cast<const CmdIt&>(i).get().operationType)
		{
			batches.push_back(batch);
			if (i != end)
			{
				batch.texture = i->texture;
				batch.points = i->operationType;
				batch.mode = i->mode;
				batch.count = 0;
			}
		}
	}
	vertexBuffer->unlock();
	prepareRenderState();
	TexturePtr current;
	std::list<Batch>::iterator batchesEnd = batches.end();
	renderOp.vertexData->vertexStart = 0;
	TexturePtr previous;
	std::list<Batch>::iterator b;
	for (b = batches.begin(); b != batchesEnd; b++)
	{
		if (b->texture)
		{
			current = TextureManager::getSingleton().getByHandle(static_cast<const BatchIt&>(b).get().texture);
			if (current.get() != previous.get())
			{
				rs->_setTexture(0, true, current);
				rs->_setTextureMatrix(0, Matrix4::IDENTITY);
				LayerBlendModeEx colour, alpha;
				colour.blendType = LBT_COLOUR;
				if (current->getName() == "ft0" || current->getFormat() == PF_A8)
				{
					colour.source2 = LBS_DIFFUSE;
					colour.operation = LBX_SOURCE2;
				}
				else
				{
					colour.source2 = LBS_CURRENT;
					colour.operation = LBX_SOURCE1;
				}
				colour.source1 = LBS_TEXTURE;
				previous = current;
				alpha.blendType = LBT_ALPHA;
				alpha.source1 = LBS_TEXTURE;
				alpha.source2 = LBS_DIFFUSE;
				alpha.operation = LBX_SOURCE1;
				rs->_setTextureBlendMode(0, colour);
				rs->_setTextureBlendMode(0, alpha);
				rs->_setTextureUnitFiltering(0, FO_LINEAR, FO_LINEAR, FO_LINEAR);
			}
		}
		else
		{
			rs->_disableTextureUnit(0);
			previous.setNull();
		}
		renderOp.vertexData->vertexCount = b->count;
		renderOp.operationType = b->points;
		rs->_render(renderOp);
		renderOp.vertexData->vertexStart += b->count;
	}
	quads.clear();
}

namespace Ogre
{
	TwoDManager::TwoDManager() {}

	TwoDManager::~TwoDManager() {}

	// Binds the scene, target and render queue it draws into and starts listening.
	void TwoDManager::setup(SceneManager* sceneManager, RenderTarget* target, uint8 queueId, bool afterQueue, bool flag)
	{
		this->afterQueue = afterQueue;
		this->queueId = queueId;
		this->sceneManager = sceneManager;
		this->target = target;
		this->flag = flag;
		vertexBuffer.setNull();
		sceneManager->addRenderQueueListener(this);
	}

	// Queues a textured, coloured quad.
	void TwoDManager::addQuad(String textureName, const G3D::Color4& color, Real left, Real top, Real right,
	    Real bottom, Real u0, Real v0, Real u1, Real v1)
	{
		TexturePtr texture;

		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		quad.u0 = u0;
		quad.v0 = v0;
		quad.u1 = u1;
		quad.v1 = v1;

		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.operationType = RenderOperation::OT_TRIANGLE_LIST;
		quad.mode = 0;

		if (textureName != "")
		{
			texture = TextureManager::getSingleton().getByName(textureName);
			if (texture.isNull())
				texture = TextureManager::getSingleton().load(textureName, "General");

			if (!texture.isNull())
			{
				quad.texture = texture.getPointer()->getHandle();
				if ((left == right) && (top == bottom))
				{
					texture.getPointer()->getWidth();
					texture.getPointer()->getHeight();
				}
			}
			else
				quad.texture = 0;
		}
		else
			quad.texture = 0;

		quads.push_back(quad);
	}

	// Queues an untextured shape of the given primitive type.
	void TwoDManager::primitive(RenderOperation::OperationType operationType, Real left, Real top, Real right,
	    Real bottom, const G3D::Color4& color)
	{
		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.texture = 0;
		quad.operationType = operationType;
		quad.mode = 0;
		quads.push_back(quad);
	}

	// Queues a single line from (left, top) to (right, bottom), despite the name.
	void TwoDManager::outlineRectangle(Real left, Real top, Real right, Real bottom, const G3D::Color4& color)
	{
		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.texture = 0;
		quad.operationType = RenderOperation::OT_LINE_LIST;
		quad.mode = SingleLine;
		quads.push_back(quad);
	}

	void TwoDManager::renderQueueStarted(uint8 queueGroupId, const String& invocation, bool& skipThisInvocation)
	{
		if (!afterQueue && queueGroupId == queueId)
			render();
	}

	void TwoDManager::renderQueueEnded(uint8 queueGroupId, const String& invocation, bool& repeatThisInvocation)
	{
		if (afterQueue && queueGroupId == queueId)
			render();
	}

	// INFERRED: createVertexBuffer and prepareRenderState names.
	void TwoDManager::prepareRenderState()
	{
		LayerBlendModeEx colour, alpha;
		RenderSystem* rs = Root::getSingleton().getRenderSystem();
		colour.blendType = LBT_COLOUR;
		colour.operation = LBX_SOURCE1;
		colour.source1 = LBS_TEXTURE;
		alpha.blendType = LBT_ALPHA;
		alpha.operation = LBX_SOURCE1;
		alpha.source1 = LBS_TEXTURE;
		TextureUnitState::UVWAddressingMode address = {
		    TextureUnitState::TAM_CLAMP, TextureUnitState::TAM_CLAMP, TextureUnitState::TAM_CLAMP};
		rs->_setWorldMatrix(Matrix4::IDENTITY);
		Matrix4 projection;
		if (flag)
		{
			Matrix4 view = Matrix4::IDENTITY;
			view[0][3] = -0.5f;
			view[1][3] = -0.5f;
			view[2][3] = 0;
			view[0][0] = 0.5f;
			view[1][1] = 0.5f;
			view[2][2] = 0;
			rs->_setViewMatrix(view);
			rs->_makeOrthoMatrix(Radian(Math::PI * 0.5f), static_cast<float>(target->getWidth()) / target->getHeight(),
			    1, 0, projection);
		}
		else
		{
			float nearPlane = target->getHeight() * 0.5f;
			target->getHeight();
			Matrix4 view = Matrix4::IDENTITY;
			view.setTrans(Vector3(target->getWidth() * -0.5f, target->getHeight() * -0.5f, 0));
			rs->_setViewMatrix(view);
			rs->_makeOrthoMatrix(Radian(Math::PI * 0.5f), static_cast<float>(target->getWidth()) / target->getHeight(),
			    nearPlane, 0, projection);
		}
		rs->_setProjectionMatrix(projection);
		rs->_setTextureMatrix(0, Matrix4::IDENTITY);
		rs->_setTextureCoordSet(0, 0);
		rs->_setTextureCoordCalculation(0, TEXCALC_NONE);
		rs->_setTextureUnitFiltering(0, FO_LINEAR, FO_LINEAR, FO_LINEAR);
		rs->_setTextureBlendMode(0, colour);
		rs->_setTextureBlendMode(0, alpha);
		rs->_setTextureAddressingMode(0, address);
		rs->_disableTextureUnitsFrom(1);
		rs->setLightingEnabled(false);
		rs->_setFog(FOG_NONE, ColourValue::White, 1, 0, 1);
		rs->_setCullingMode(CULL_NONE);
		rs->_setDepthBufferParams(false, false, CMPF_LESS_EQUAL);
		rs->_setColourBufferWriteEnabled(true, true, true, false);
		rs->setShadingType(SO_GOURAUD);
		rs->_setPolygonMode(PM_SOLID);
		rs->unbindGpuProgram(GPT_FRAGMENT_PROGRAM);
		rs->unbindGpuProgram(GPT_VERTEX_PROGRAM);
		rs->_setSceneBlending(SBF_SOURCE_ALPHA, SBF_ONE_MINUS_SOURCE_ALPHA);
		rs->_setAlphaRejectSettings(CMPF_ALWAYS_PASS, 0);
	}

	// INFERRED: method name, from TwoDManager::render.
	void TwoDManager::createVertexBuffer(unsigned int count)
	{
		renderOp.vertexData = new VertexData;
		renderOp.vertexData->vertexStart = 0;
		VertexDeclaration* declaration = renderOp.vertexData->vertexDeclaration;
		size_t offset = 0;
		declaration->addElement(0, offset, VET_FLOAT3, VES_POSITION);
		offset += VertexElement::getTypeSize(VET_FLOAT3);
		declaration->addElement(0, offset, VET_COLOUR, VES_DIFFUSE);
		offset += VertexElement::getTypeSize(VET_COLOUR);
		declaration->addElement(0, offset, VET_FLOAT2, VES_TEXTURE_COORDINATES);
		vertexBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
		    declaration->getVertexSize(0), count, HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE, false);
		renderOp.vertexData->vertexBufferBinding->setBinding(0, vertexBuffer);
		renderOp.useIndexes = false;
		renderOp.operationType = RenderOperation::OT_TRIANGLE_LIST;
	}

	// INFERRED: counter spelling; original read/write address0097dbc8.
	int fontTextureCount = 0;

	// Reads glyph widths, metrics and the texture from a font file.
	RbxFont::RbxFont(const std::string& filename, G3D::BinaryInput& b)
	{
		b.readInt32(); // version

		// Read the widths
		for (int c = 0; c < 128; ++c)
		{
			subWidth[c] = b.readUInt16();
		}

		baseline = b.readUInt16();
		int texWidth = b.readUInt16();
		charWidth = texWidth / 16;
		charHeight = texWidth / 16;

		// The input may not be a power of 2
		int width = G3D::ceilPow2(charWidth * 16);
		int height = G3D::ceilPow2(charHeight * 8);

		const G3D::uint8* ptr = ((G3D::uint8*)b.getCArray()) + b.getPosition();

		char name[8];
		_snprintf(name, 8, "ft%d", fontTextureCount++);
		texture = TextureManager::getSingleton().create(name, "General");
		DataStreamPtr stream(new MemoryDataStream((void*)ptr, width * height, false));
		texture->loadRawData(stream, width, height, PF_A8);
	}

	// Builds the vertex and texture coordinate array for a string.
	G3D::Vector2 RbxFont::computePackedArray(
	    const std::string& s, double x, double y, double w, double h, Spacing spacing, G3D::Vector2* array) const
	{
		const double propW = w / charWidth;
		const size_t n = s.length(); // unsigned in the original (jbe/jb loop tests)

		// Shrink the vertical texture coordinates by 1 texel to avoid
		// bilinear interpolation interactions with mipmapping.
		float sy = h / charHeight;

		float x0 = 0;

		const float mwidth = subWidth[(int)'M'] * 0.85f * propW;

		int count = -1;
		for (size_t i = 0; i < n; ++i)
		{
			char c = s[i] & 127; // s[i] % 128; avoid using illegal chars

			if (c != ' ')
			{
				int row = c >> 4; // fast version of c / 16
				int col = c & 15; // fast version of c % 16

				// Fixed width
				float sx = (spacing == PROPORTIONAL_SPACING) ? (charWidth - subWidth[static_cast<int>(c)]) * propW * 0.5f : 0.0f;

				float xx = x - sx;
				// Tex, Vert
				++count;
				array[count].x = col * charWidth;
				array[count].y = row * charHeight + 1;

				++count;
				array[count].x = xx;
				array[count].y = y + sy;

				++count;
				array[count].x = col * charWidth;
				array[count].y = (row + 1) * charHeight - 2;

				++count;
				array[count].x = xx;
				array[count].y = y + h - sy;

				xx += w;
				++count;
				array[count].x = (col + 1) * charWidth - 1;
				array[count].y = (row + 1) * charHeight - 2;

				++count;
				array[count].x = xx;
				array[count].y = y + h - sy;

				++count;
				array[count].x = (col + 1) * charWidth - 1;
				array[count].y = row * charHeight + 1;

				++count;
				array[count].x = xx;
				array[count].y = y + sy;
			}

			x += (spacing == PROPORTIONAL_SPACING) ? propW * subWidth[static_cast<int>(c)] : mwidth;
		}

		return G3D::Vector2(x - x0, h);
	}

	// Returns the screen width and height of a string at the given size and spacing.
	// INFERRED: method spelling from GFont port; unique target00684640.
	G3D::Vector2 RbxFont::get2DStringBounds(const std::string& s, double size, Spacing spacing) const
	{
		int n = s.length();

		double h = size * 1.5;
		double w = h * charWidth / charHeight;
		double propW = w / charWidth;
		double x = 0;
		double y = h;

		if (spacing == PROPORTIONAL_SPACING)
		{
			for (int i = 0; i < n; ++i)
			{
				char c = s[i] & 127;
				x += propW * subWidth[static_cast<int>(c)];
			}
		}
		else
		{
			x = subWidth[(int)'M'] * n * 0.85 * propW;
		}

		return G3D::Vector2(x, y);
	}

	// G3D GFont::draw2D with the OpenGL vertex arrays replaced by one TwoDManager::addQuad per character
	// (outline passes at dx,dy = +-1 when outline.a > 0.05, then the color pass).
	G3D::Vector2 RbxFont::draw2D(VisualEngine* visualEngine, const std::string& s, const G3D::Vector2& pos2D,
	    double size, const G3D::Color4& color, const G3D::Color4& border, XAlign xalign, YAlign yalign,
	    Spacing spacing) const
	{
		float x = pos2D.x;
		float y = pos2D.y;

		float h = size * 1.5f;
		float w = h * charWidth / charHeight;

		switch (xalign)
		{
		case XALIGN_RIGHT:
			x -= get2DStringBounds(s, size, spacing).x;
			break;

		case XALIGN_CENTER:
			x -= get2DStringBounds(s, size, spacing).x / 2;
			break;

		default:
			break;
		}

		// Ogre's 2D space is y-up: Roblox's port shifts by h for YALIGN_TOP and leaves YALIGN_BOTTOM alone.
		switch (yalign)
		{
		case YALIGN_TOP:
			y -= h;
			break;

		case YALIGN_BASELINE:
			y -= baseline * h / static_cast<double>(charHeight);
			break;

		case YALIGN_CENTER:
			y -= h / 2.0;
			break;

		default:
			break;
		}

		int numChars = 0;
		for (unsigned int i = 0; i < s.length(); ++i)
		{
			numChars += ((s[i] % 128) != ' ') ? 1 : 0;
		}
		if (numChars == 0)
		{
			return G3D::Vector2(0, h);
		}

		// Packed vertex array; tex coord and vertex are interlaced, 4 vertices per character.
		G3D::Vector2* array = (G3D::Vector2*)malloc(numChars * 4 * 2 * sizeof(G3D::Vector2));

		G3D::Vector2 bounds;
		bounds = computePackedArray(s, x, y, w, h, spacing, array);

		TwoDManager* twoD = visualEngine->twoD;
		int texWidth = texture->getWidth();
		int texHeight = texture->getHeight();

		if (border.a > 0.05f)
		{
			for (int dy = -1; dy <= 1; dy += 2)
			{
				for (int dx = -1; dx <= 1; dx += 2)
				{
					if ((dx != 0) || (dy != 0))
					{
						const G3D::Vector2* q = array;
						for (int i = 0; i < numChars; ++i, q += 8)
						{
							twoD->addQuad(texture->getName(), border, q[1].x + dx, q[1].y + dy, q[5].x + dx,
							    q[5].y + dy, q[0].x / texWidth, q[4].y / texHeight, q[4].x / texWidth,
							    q[0].y / texHeight);
						}
					}
				}
			}
		}

		// Draw foreground
		for (int i = 0; i < numChars; ++i)
		{
			const G3D::Vector2* q = array + i * 8;
			twoD->addQuad(texture->getName(), color, q[1].x, q[1].y, q[5].x, q[5].y, q[0].x / texWidth,
			    q[4].y / texHeight, q[4].x / texWidth, q[0].y / texHeight);
		}

		free(array);

		return bounds;
	}

	// Loads a font from file, or returns null if it does not exist.
	SharedPtr<RbxFont> RbxFont::fromFile(const std::string& filename)
	{
		if (!G3D::fileExists(filename))
		{
			return SharedPtr<RbxFont>();
		}

		G3D::BinaryInput b(filename, G3D::G3D_LITTLE_ENDIAN, true);
		return SharedPtr<RbxFont>(new RbxFont(filename, b));
	}

	// Sets up the render data for one shadow volume, with an optional separate light cap.
}
