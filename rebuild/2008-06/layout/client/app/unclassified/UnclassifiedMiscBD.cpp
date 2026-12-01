// INFERRED: no Ogre header is visible, so the types are declared opaquely here.
namespace Ogre {
    class Radian;
    class Vector3;
    class Quaternion;
}

// INFERRED: the callee is Ogre::Quaternion::Quaternion(const Radian&, const Vector3&),
// a __thiscall constructor that returns nothing the target uses. It is declared with the
// fn_<addr> C-linkage convention.
extern "C" void __fastcall fn_005426f0(Ogre::Quaternion* self, int unusedEdx,
                                       const Ogre::Radian& angle, const Ogre::Vector3& axis);

// INFERRED: the layout of the object is a guess. The Radian is taken as the object itself
// (its address is passed). A pointer to a Vector3 sits at offset 0x10, and the code pushes
// that pointer value as the reference argument.
struct AxisAngleHolder {
    char pad[0x10];
    const Ogre::Vector3* axis;
};

extern "C" Ogre::Quaternion* __fastcall fn_00540660(AxisAngleHolder* self, int unusedEdx,
                                                    Ogre::Quaternion* out)
{
    fn_005426f0(out, 0,
                *reinterpret_cast<const Ogre::Radian*>(self),
                *self->axis);
    return out;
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

// INFERRED: object has an int field at +4; unknown class, so a plain struct stands in.
struct Obj54bf90 {
    int unk0;
    int field4;
};

extern "C" int __fastcall fn_0054d430(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d660(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054bf90(Obj54bf90* self, int unusedEdx)
{
    fn_0054d430(self, 0, self->field4 + 1, 0);
    fn_0054d660(self, 0);
}

// INFERRED: object's first dword is a base pointer to an array of 16-byte elements; returns &base[index].
// The two dead "xor/jne" loops in the original look like a stripped assert/debug macro; not reproduced.
struct Array16 {
    char* base;
};

extern "C" char* __fastcall fn_0054bfc0(Array16* self, int unusedEdx, int index)
{
    return (char*)(index << 4) + (int)self->base;
}

// INFERRED: class unknown; object has an int field at +4 used as count/index.
struct Obj54c000 { int f0; int f4; };

extern "C" int __fastcall fn_0054d6e0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d910(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054c000(Obj54c000* self, int unusedEdx)
{
    fn_0054d6e0(self, 0, self->f4 + 1, 0);
    fn_0054d910(self, 0);
}

// INFERRED: the object's first dword is a pointer to an array of 0x18-byte elements,
// and the function returns the address of element [index].
// The two never-taken self-loops (xor/jne) in the disassembly have no source-level
// equivalent that survives /O2, so they are not reproduced.
struct Elem24 {
    char data[0x18];
};

struct Elem24Array {
    Elem24* items;
};

extern "C" Elem24* __fastcall fn_0054c030(Elem24Array* self, int unusedEdx, int index)
{
    return self->items + index;
}

// INFERRED: class unknown; getter returns byte at offset 0x60.
struct Obj60 {
    char pad[0x60];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_00552690(Obj60* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: unknown class; the function returns the byte at offset 0x61 of this.
struct Fn_005526b0_Obj {
    char pad[0x61];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_005526b0(Fn_005526b0_Obj* self, int unusedEdx)
{
    return self->value;
}

// INFERRED: wrapper calling G3D::Array<const void*>::resize(0) (clear without dealloc); ABI from disassembly.
extern "C" void __fastcall fn_00503100(void* self, int unusedEdx, int newSize);
extern "C" void __fastcall fn_005527b0(void* self, int unusedEdx);

extern "C" void __fastcall fn_005527b0(void* self, int unusedEdx)
{
    fn_00503100(self, 0, 0);
}
