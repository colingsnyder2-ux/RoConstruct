// 00596b30: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

typedef boost::detail::tss_adapter<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > F;
template boost::function1<void, void *, std::allocator<boost::function_base> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

// 00596bd0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
typedef boost::detail::tss_adapter<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > F;
template boost::thread_specific_ptr<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::thread_specific_ptr();

// 004e3570 (shadow box + appendQuad 004de1d0) and 004e54e0 (BrickMesh::create) are recovered natively in
// ViewNewBrickMeshBuild2008.cpp / ViewNewBrickCacheRecovery2008.cpp; the stand-in bodies that lived here are removed.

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
