// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/GeometryCreate2008.h"
#include <OgreHardwareBufferManager.h>
#include "OgreRbx/GeometryBuilder2008.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include "OgreRbx/RbxSubMesh2008.h"
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include <OgreAxisAlignedBox.h>
#include <OgreMeshManager.h>
#include "reflection/property.h"
#include "util/LDrawMapRoot.h"
#include <algorithm>
#include "reflection/Metadata.h"

namespace Ogre
{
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

#undef OGRE_NONCLIENT_BUILD

namespace RBX
{
	// INFERRED: source analog 00679ae0; actual receiver/signature identity still requires proof.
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

#undef OGRE_NONCLIENT_BUILD

namespace Ogre
{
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
}

#undef OGRE_NONCLIENT_BUILD

// INFERRED: 0067c130 inlines box construction but imports Vector3::length (unlike 0067bcc0).
#pragma push_macro("inline")
#define inline __forceinline
#pragma pop_macro("inline")

namespace Ogre
{
	// INFERRED: method/signature from 0067c130 analog; fields from original allocation and stores.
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
}

#undef OGRE_NONCLIENT_BUILD

namespace Ogre
{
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
}

// ---- merged from OgreGeometryContext.cpp ----
namespace Ogre
{
	GeometryContext* geometryContext;
	boost::once_flag geometryOnce = BOOST_ONCE_INIT;

	void initializeGeometryContext()
	{
		geometryContext = new GeometryContext;
	}
}

#undef OGRE_NONCLIENT_BUILD
// INFERRED: target inlines explicit math methods but imports AxisAlignedBox destructor; test historical inline policy.
#pragma push_macro("inline")
#define inline __forceinline
#pragma pop_macro("inline")

namespace Ogre
{
	// INFERRED: create identity from 0067bcc0; real Ogre classes replace analog views.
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
			// INFERRED: target evaluates subtraction z/y/x (0067be44); analog operator- stores in this order.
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
			radius = difference.length();
		}
		mesh->_setBoundingSphereRadius(radius * 0.5f);
		mesh->load(false);
		return mesh;
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

template std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
    std::less<RBX::Reflection::PropertyDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >, 0> >::_Node*
std::_Tree<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
    std::less<RBX::Reflection::PropertyDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >, 0> >::
    _Copy(std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
              std::less<RBX::Reflection::PropertyDescriptor const*>,
              std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >,
              0> >::_Node*,
        std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
            std::less<RBX::Reflection::PropertyDescriptor const*>,
            std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >,
            0> >::_Node*);

template std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
    std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*
std::_Tree<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
    std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::
    _Buynode(std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
                 std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*,
        std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
            std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*,
        std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
            std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*,
        std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> const&, char);

namespace RBX
{
	struct HistoryRecord;
}

typedef std::map<unsigned short, unsigned char> M1;
typedef std::map<unsigned char, std::string> M2;

bool rbx_sg_less(int a, int b)
{
	return std::less<int>()(a, b);
}

M1::iterator rbx_sg_begin(M1& m)
{
	return m.begin();
}

void rbx_sg_inc(M2::const_iterator& i)
{
	++i;
}

bool rbx_sg_leq(
    const std::list<RBX::HistoryRecord*>::const_iterator& a, const std::list<RBX::HistoryRecord*>::const_iterator& b)
{
	return a != b;
}
#pragma float_control(pop)

#pragma float_control(except, off)
#pragma float_control(precise, off)

// INFERRED: func_00678880 is std::_Median(first, mid, last) on float*; the
// 7-arg signature in the prompt is replaced by the 3 args the call site pushes.
extern "C" int fn_00678880(float* a, float* b, float* c);

// INFERRED: this is VS2008 std::_Unguarded_partition<float*>. The pair is
// returned through a hidden first pointer argument (out), then _First, _Last.
extern "C" void fn_006789e0(std::pair<float*, float*>* out, float* _First, float* _Last)
{
	float* _Mid = _First + (_Last - _First) / 2;
	fn_00678880(_First, _Mid, _Last - 1);
	float* _Pfirst = _Mid;
	float* _Plast = _Pfirst + 1;

	while (_First < _Pfirst && !(*(_Pfirst - 1) < *_Pfirst) && !(*_Pfirst < *(_Pfirst - 1)))
		--_Pfirst;
	while (_Plast < _Last && !(*_Plast < *_Pfirst) && !(*_Pfirst < *_Plast))
		++_Plast;

	float* _Gfirst = _Plast;
	float* _Glast = _Pfirst;

	for (;;)
	{
		for (; _Gfirst < _Last; ++_Gfirst)
		{
			if (*_Pfirst < *_Gfirst)
				;
			else if (*_Gfirst < *_Pfirst)
				break;
			else
				std::iter_swap(_Plast++, _Gfirst);
		}
		for (; _First < _Glast; --_Glast)
		{
			if (*(_Glast - 1) < *_Pfirst)
				;
			else if (*_Pfirst < *(_Glast - 1))
				break;
			else
				std::iter_swap(--_Pfirst, _Glast - 1);
		}
		if (_Glast == _First && _Gfirst == _Last)
		{
			out->first = _Pfirst;
			out->second = _Plast;
			return;
		}

		if (_Glast == _First)
		{
			if (_Plast != _Gfirst)
				std::iter_swap(_Pfirst, _Plast);
			++_Plast;
			std::iter_swap(_Pfirst++, _Gfirst++);
		}
		else if (_Gfirst == _Last)
		{
			if (--_Glast != --_Pfirst)
				std::iter_swap(_Glast, _Pfirst);
			std::iter_swap(_Pfirst, --_Plast);
		}
		else
			std::iter_swap(_Gfirst++, --_Glast);
	}
}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct T;
typedef T* E;

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: layout of the checked std::vector<T*> (secure-SCL iterators hold container ptr + element ptr)
struct VecLayout
{
	VecLayout* cont; // +0x00 : container proxy / self reference used by checked iterators
	int pad[2];      // +0x04
	E* first;        // +0x0c
	E* last;         // +0x10
};

struct IterLayout
{
	VecLayout* cont;
	E* ptr;
};

// INFERRED: std::vector<T*>::insert(const_iterator where, const value_type& val)
// returning an 8-byte checked iterator through a hidden return pointer; the
// inner insert(where, 1, val) (_Insert_n) is the out-of-line fn_004c7a90.
extern "C" IterLayout* __fastcall fn_00679120(
    VecLayout* self, int unusedEdx, IterLayout* ret, VecLayout* whereCont, E* wherePtr, const E* val)
{
	E* first = self->first;
	E* last = self->last;
	int off;
	if ((((char*)last - (char*)first) & 0xfffffffc) == 0)
	{
		off = 0;
	}
	else
	{
		if (first > last)
			_invalid_parameter_noinfo();
		if (!whereCont || whereCont != self->cont)
			_invalid_parameter_noinfo();
		off = (int)((char*)wherePtr - (char*)first) >> 2;
	}

	fn_004c7a90(self, 0, (int)whereCont, (int)wherePtr, 1, (int)val);

	E* nfirst = self->first;
	if (nfirst > self->last)
		_invalid_parameter_noinfo();
	VecLayout* cont = self->cont;
	VecLayout* c = cont;
	if (!c)
		_invalid_parameter_noinfo();
	E* p = nfirst + off;
	if (p > c->last || p < (c ? c->first : ((VecLayout*)0)->first))
		_invalid_parameter_noinfo();

	ret->ptr = p;
	ret->cont = cont;
	return ret;
}

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			static BoundProp<bool, 1> prop_Browsable(
			    "Browsable", "Reflection", &Item::unknown_130, PropertyDescriptor::STANDARD); // 0096d2ac
			static BoundProp<bool, 1> prop_Deprecated(
			    "Deprecated", "Reflection", &Item::unknown_131, PropertyDescriptor::STANDARD); // 0096d2c8
			static BoundProp<bool, 1> prop_Preliminary(
			    "Preliminary", "Reflection", &Item::unknown_132, PropertyDescriptor::STANDARD); // 0096d2e4
			static BoundProp<std::string, 1> prop_summary(
			    "summary", "Reflection", &Item::unknown_134, PropertyDescriptor::STANDARD); // 0096d300
			static BoundProp<int, 1> prop_ExplorerOrder(
			    "ExplorerOrder", "Reflection", &Class::unknown_150, PropertyDescriptor::STANDARD); // 0096d31c
			static BoundProp<int, 1> prop_ExplorerImageIndex(
			    "ExplorerImageIndex", "Reflection", &Class::unknown_154, PropertyDescriptor::STANDARD); // 0096d338

			void initMetadataStatics()
			{
				(void)&prop_Browsable;
				(void)&prop_Deprecated;
				(void)&prop_Preliminary;
				(void)&prop_summary;
				(void)&prop_ExplorerOrder;
				(void)&prop_ExplorerImageIndex;
			}
		}
	}
}
