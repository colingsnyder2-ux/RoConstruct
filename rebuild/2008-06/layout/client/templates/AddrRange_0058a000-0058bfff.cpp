// 0058a310 ?_Buynode@?$_Tree@V?$_Tmap_traits@PAVInstance@RBX@@UHistoryItem@2@U?$less@PAVInstance@RBX@@@std@@V?$allocator@: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "v8tree/Instance.h"
#include "v8datamodel/HistoryRecord.h"
#include "util/Object.h"

template class std::_Tree<std::_Tmap_traits<RBX::Instance *,RBX::HistoryItem,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> >,0> >;

// INFERRED: no class headers were provided, so the layout is reconstructed from the disassembly offsets.
// Unwind state numbers and exact byte output have not been checked against the original.

struct type_info;

struct GraphicsModeDesc {
    void* vtbl;          // 0x00 (set after the EnumDescriptor base ctor)
    char  base[0x2c];    // EnumDescriptor base remainder
    char  mapA[0x20];    // 0x30 std::map-like tree
    char  mapB[0x20];    // 0x50 std::map-like tree
    char  lists[5][0x18];// 0x70, 0x88, 0xa0, 0xb8, 0xd0
};

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const type_info* ti);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" char g_00815ed4[];     // vtable
extern "C" const type_info g_00931434; // INFERRED: typeid(GraphicsMode)

// INFERRED: 5 small list-like members, each with a 4-byte sentinel node pointing back at the owner
static inline void initList(char* p)
{
    int* node = (int*)fn_006a0920(4);
    int* head;
    if (node != 0) {
        *node = (int)p;
        head = node;
    } else {
        head = 0;
    }
    int* L = (int*)p;
    L[0]  = (int)head;
    L[3]  = 0;
    L[4]  = 0;
    L[5]  = 0;
}

extern "C" GraphicsModeDesc* __fastcall fn_004471e0(GraphicsModeDesc* self, int unusedEdx)
{
    char t1, t2;
    fn_0056c590(self, 0, "GraphicsMode", &g_00931434);
    self->vtbl = g_00815ed4;
    fn_00446110(self->mapA, 0, &t2, &t1);
    fn_00446110(self->mapB, 0, &t2, &t1);
    for (int i = 0; i < 5; ++i)
        initList(self->lists[i]);
    fn_0064d530(self, 0, 1, "Automatic");
    fn_0064d530(self, 0, 2, "OpenGL stable");
    fn_0064d530(self, 0, 3, "Direct3D experimental");
    fn_0064d530(self, 0, 4, "OpenGL experimental");
    fn_0064d530(self, 0, 5, "No Graphics");
    return self;
}

// INFERRED: callee is Ogre::Quaternion(const Radian&, const Vector3&); no native def, declared as fn_ extern.
// INFERRED: self+0xc holds a pointer to the Radian; self itself is the axis Vector3.
struct Fn540630Self {
    int pad[3];
    void* radian; // +0xc
};

extern "C" void* __fastcall fn_005426f0(void* out, int unusedEdx, void* radian, void* axis);

extern "C" void* __fastcall fn_00540630(Fn540630Self* self, int unusedEdx, void* out)
{
    fn_005426f0(out, 0, self->radian, self);
    return out;
}

extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);

namespace Wml {
template <class Real> class ConvexHull2 {
public:
    struct SortedVertex {
        bool operator!=(const SortedVertex& rhs) const;
    };
};

// INFERRED: operator!= is !(*this == rhs); fn_00540ed0 is operator==.
template <>
bool ConvexHull2<float>::SortedVertex::operator!=(const SortedVertex& rhs) const
{
    return !(fn_00540ed0((void*)this, 0, (int)&rhs) & 0xFF);
}
}

// INFERRED: mangled name puts the class under PlayerNativeMaterial, not RBX::ViewNew; layout follows 004d7460.
// INFERRED: self-contained G3D refcount stand-ins; the header chain needs OgreMaterial.h, which is not on the include path.
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

namespace G3D
{
	class ReferenceCountedObject
	{
	public:
		virtual ~ReferenceCountedObject() {}
		volatile long ReferenceCountedObject_refCount;
		// 0045ad90
		void ReferenceCountedObject_zeroWeakPointers();
	};

	template<class T>
	class ReferenceCountedPointer
	{
		T* m_pointer;
	public:
		~ReferenceCountedPointer()
		{
			if (m_pointer != 0)
			{
				if (InterlockedDecrement(&m_pointer->ReferenceCountedObject_refCount) == 0)
				{
					m_pointer->ReferenceCountedObject_zeroWeakPointers();
					delete m_pointer;
				}
				m_pointer = 0;
			}
		}
	};
}

namespace PlayerNativeMaterial
{
	class MaterialFactory
	{
		// INFERRED: pointee type only affects the shared refcount-release code, so one stand-in covers all four.
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> megaTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> surfacesTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> fileMeshTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> fileMeshMaterial;
	public:
		~MaterialFactory();
	};

	MaterialFactory::~MaterialFactory()
	{
	}
}
