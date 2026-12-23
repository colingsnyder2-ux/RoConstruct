// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include <list>
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreRenderOperation.h>
#include <OgreVertexIndexData.h>
#include <OgreHardwareBufferManager.h>
#include <OgreHardwareVertexBuffer.h>
#include <OgreTextureManager.h>
#include <OgreTexture.h>
#include <OgreCommon.h>
#include <OgreLogManager.h>
using namespace Ogre;

struct Command
{
	float x1, y1, x2, y2, u1, v1, u2, v2;
	unsigned colour;
	ResourceHandle texture;
	RenderOperation::OperationType points;
	int mode;
};

struct Batch
{
	ResourceHandle texture;
	RenderOperation::OperationType points;
	int mode;
	unsigned count;
};

template<>
template<>
__declspec(noinline) std::list<Batch>::_Iterator<true> std::list<Batch>::_Iterator<true>::operator++(int)
{
	_Myt_iter result = *this;
	++*this;
	return result;
}

struct CmdIt : std::list<Command>::iterator
{
	__declspec(noinline) Command& get() const { return **this; }
};

struct BatchIt : std::list<Batch>::iterator
{
	__declspec(noinline) Batch& get() const { return **this; }
};

class TwoDManager
{
public:
	void draw();
	void allocate(unsigned);
	void setup();
};

void TwoDManager::draw()
{
	RenderSystem* rs = Root::getSingleton().getRenderSystem();
	std::list<Command>::iterator i, end;
	std::list<Batch> batches;
	if ((*reinterpret_cast<std::list<Command>*>(reinterpret_cast<char*>(this) + 0x3c)).empty())
		return;
	end = (*reinterpret_cast<std::list<Command>*>(reinterpret_cast<char*>(this) + 0x3c)).end();
	i = (*reinterpret_cast<std::list<Command>*>(reinterpret_cast<char*>(this) + 0x3c)).begin();
	unsigned need = 0;
	for (; i != end; i++)
	{
		if (i->points == 4)
			need += 6;
		else if (i->mode == 0)
			need += 8;
		else
			need += 2;
	}
	unsigned capacity = need;
	if (capacity < 120)
		capacity = 120;
	if ((*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24)).isNull() ||
	    (*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24))->getNumVertices() <
	        capacity)
	{
		if (!(*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24)).isNull())
		{
			delete (*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)).vertexData;
			(*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)).vertexData = 0;
			(*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24)).setNull();
		}
		allocate(capacity);
		if ((*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24)).isNull())
		{
			LogManager::getSingleton().logMessage("TwoDManager: failed to create hardware buffer\n", LML_NORMAL, false);
			return;
		}
	}
	float* buffer =
	    static_cast<float*>((*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24))
	            ->lock(HardwareBuffer::HBL_DISCARD));
	RGBA* col;
	i = (*reinterpret_cast<std::list<Command>*>(reinterpret_cast<char*>(this) + 0x3c)).begin();
	Batch batch;
	batch.texture = i->texture;
	batch.points = i->points;
	batch.mode = i->mode;
	batch.count = 0;
	while (i != end)
	{
		unsigned n;
		float* out = buffer;
		if (batch.points == 4)
		{
			*out++ = i->x1;
			*out++ = i->y2;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u1;
			*out++ = i->v2;
			*out++ = i->x2;
			*out++ = i->y1;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u2;
			*out++ = i->v1;
			*out++ = i->x1;
			*out++ = i->y1;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u1;
			*out++ = i->v1;
			*out++ = i->x1;
			*out++ = i->y2;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u1;
			*out++ = i->v2;
			*out++ = i->x2;
			*out++ = i->y1;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u2;
			*out++ = i->v1;
			*out++ = i->x2;
			*out++ = i->y2;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u2;
			*out++ = i->v2;
			n = 6;
		}
		else
		{
			*out++ = i->x1;
			*out++ = i->y1;
			*out++ = -1.0f;
			col = static_cast<RGBA*>(static_cast<void*>(out));
			*col++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(col));
			*out++ = i->u1;
			*out = i->v1;
			if (batch.mode == 0)
			{
				out[1] = i->x2;
				out += 2;
				*out++ = i->y1;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = i->u1;
				*out++ = i->v1;
				*out++ = i->x2;
				*out++ = i->y1;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = i->u1;
				*out++ = i->v1;
				*out++ = i->x2;
				*out++ = i->y2;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = i->u1;
				*out++ = i->v1;
				*out++ = i->x2;
				*out++ = i->y2;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = i->u1;
				*out++ = i->v1;
				*out++ = i->x1;
				*out++ = i->y2;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = i->u1;
				*out++ = i->v1;
				*out++ = i->x1;
				*out++ = i->y2;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = i->u1;
				*out++ = i->v1;
				*out++ = static_cast<const CmdIt&>(i).get().x1;
				*out++ = static_cast<const CmdIt&>(i).get().y1;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = static_cast<const CmdIt&>(i).get().colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = static_cast<const CmdIt&>(i).get().u1;
				*out++ = static_cast<const CmdIt&>(i).get().v1;
				n = 8;
			}
			else
			{
				out[1] = static_cast<const CmdIt&>(i).get().x2;
				out += 2;
				*out++ = static_cast<const CmdIt&>(i).get().y2;
				*out++ = -1.0f;
				col = static_cast<RGBA*>(static_cast<void*>(out));
				*col++ = static_cast<const CmdIt&>(i).get().colour;
				out = static_cast<float*>(static_cast<void*>(col));
				*out++ = static_cast<const CmdIt&>(i).get().u1;
				*out++ = static_cast<const CmdIt&>(i).get().v1;
				n = 2;
			}
		}
		batch.count += n;
		buffer = out;
		i++;
		if (i == end || batch.texture != i->texture || batch.points != static_cast<const CmdIt&>(i).get().points)
		{
			batches.push_back(batch);
			if (i != end)
			{
				batch.texture = i->texture;
				batch.points = i->points;
				batch.mode = i->mode;
				batch.count = 0;
			}
		}
	}
	(*reinterpret_cast<HardwareVertexBufferSharedPtr*>(reinterpret_cast<char*>(this) + 0x24))->unlock();
	setup();
	TexturePtr current;
	std::list<Batch>::iterator last = batches.end();
	(*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)).vertexData->vertexStart = 0;
	TexturePtr previous;
	std::list<Batch>::iterator b;
	for (b = batches.begin(); b != last; b++)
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
		(*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)).vertexData->vertexCount = b->count;
		(*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)).operationType = b->points;
		rs->_render((*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)));
		(*reinterpret_cast<RenderOperation*>(reinterpret_cast<char*>(this) + 0x10)).vertexData->vertexStart += b->count;
	}
	(*reinterpret_cast<std::list<Command>*>(reinterpret_cast<char*>(this) + 0x3c)).clear();
}
