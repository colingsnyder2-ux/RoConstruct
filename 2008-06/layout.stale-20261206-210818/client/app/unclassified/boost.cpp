// 00596b30: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

typedef boost::detail::tss_adapter<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF), see fix_c2770.py
void c2770_UnclassifiedMiscO_1(F g) { boost::function1<void, void *, std::allocator<boost::function_base> > f(g); }

// 00596bd0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
typedef boost::detail::tss_adapter<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > F;
template boost::thread_specific_ptr<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::thread_specific_ptr();

extern "C" int __fastcall fn_004dd7d0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004dd360(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);
extern "C" int fn_004de1d0(int a1, int a2, int a3);

// INFERRED: builds the 8 corner vertices and 12 triangles (36 indices) of a box
// from half-extents. The disassembly also sets edi (4,1,2,4,5,0) and uses esi
// before each fn_004de1d0 call. That is a register-based convention which cannot
// be reproduced from the declared signature, so those values are not passed.
extern "C" void fn_004e3570(const float* size, void* vertexBuf, void* indexBuf)
{
    float v[3];

    fn_004dd7d0(vertexBuf, 0, 8);
    fn_004dd360(indexBuf, 0, 0x24);

    v[0] = -size[0]; v[1] = -size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = -size[0]; v[1] = -size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = -size[0]; v[1] = size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = -size[0]; v[1] = size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = -size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = -size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = size[1]; v[2] = -size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    v[0] = size[0]; v[1] = size[1]; v[2] = size[2];
    fn_004de250(vertexBuf, 0, (int)v);

    fn_004de1d0(7, 5, 6);
    fn_004de1d0(2, 0, 3);
    fn_004de1d0(7, 6, 3);
    fn_004de1d0(1, 0, 5);
    fn_004de1d0(3, 1, 7);
    fn_004de1d0(6, 4, 2);
}

// INFERRED: no class header was provided, so the types below are local stand-ins.
// Layout and cast types are guessed from the disassembly. Not compiled or diffed.

struct Vector3;
struct Texture { virtual ~Texture() {} };      // INFERRED: ReferenceCountedPointer<Texture> target
struct BrickMeshBase { virtual ~BrickMeshBase() {} };   // INFERRED: RTTI source type at 0x9413f4
struct BrickMeshDerived : BrickMeshBase {};             // INFERRED: RTTI target type at 0x941418

struct TexturePtr {                            // INFERRED: G3D::ReferenceCountedPointer<Texture>
    Texture* p;
    void setPointer(Texture* t);               // 0x598fa0
};

extern "C" void* fn_006a0920(int a1);          // operator new, 0x88 bytes
extern "C" int __fastcall fn_004e3720(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e53c0(void* self, int unusedEdx, const Vector3* v,
                                        int a, int b, int c, int d, int e, float f); // BrickMesh ctor

extern bool g_flagA;     // 0x9413c0
extern float g_scratch;  // 0x972758
extern bool g_scratchB;  // 0x97275c

extern "C" TexturePtr* fn_004e54e0(TexturePtr* out, const Vector3* v,
                                   int a, int b, int c, int d, int e, float f)
{
    out->p = 0;
    g_scratchB = false;
    if (g_flagA) {
        g_scratch = 1.0f;   // INFERRED: constant at 0x826e80
        void* mem = fn_006a0920(0x88);
        void* obj = mem ? fn_004e53c0(mem, 0, v, a, b, c, d, e, f) : 0;
        out->setPointer((Texture*)obj);
        g_scratch = 0.0f;
        g_scratchB = true;
        BrickMeshDerived* d2 = dynamic_cast<BrickMeshDerived*>((BrickMeshBase*)out->p);
        fn_004e3720(d2, 0);
        g_scratchB = false;
        return out;
    }
    g_scratch = 0.0f;
    void* mem = fn_006a0920(0x88);
    void* obj = mem ? fn_004e53c0(mem, 0, v, a, b, c, d, e, f) : 0;
    out->setPointer((Texture*)obj);
    return out;
}

// INFERRED: callee 0x598fa0 is ReferenceCountedPointer<Texture>::setPointer (thiscall, 1 arg, ret void).
// Target is a thiscall wrapper that forwards its arg and returns this.
struct FakeTexturePtr;

extern "C" void __fastcall fn_00598fa0(FakeTexturePtr* self, int unusedEdx, void* tex);

extern "C" FakeTexturePtr* __fastcall fn_004dc4e0(FakeTexturePtr* self, int unusedEdx, void* tex)
{
    fn_00598fa0(self, 0, tex);
    return self;
}

// INFERRED: disassembly shows a cdecl 3-pointer-arg thunk (std::copy_backward<Vector3*,Vector3*>)
// forwarding to _Copy_backward_opt(first, last, dest, dest, dest, tag). Naming follows fn_<addr> convention.
namespace Ogre { class Vector3; }

extern "C" Ogre::Vector3* fn_0067f1d0(Ogre::Vector3* first, Ogre::Vector3* last, Ogre::Vector3* dest,
                                      Ogre::Vector3* destA, Ogre::Vector3* destB, char tag);

extern "C" Ogre::Vector3* fn_004dcd60(Ogre::Vector3* first, Ogre::Vector3* last, Ogre::Vector3* dest)
{
    char tag = 0;
    return fn_0067f1d0(first, last, dest, dest, dest, tag);
}
