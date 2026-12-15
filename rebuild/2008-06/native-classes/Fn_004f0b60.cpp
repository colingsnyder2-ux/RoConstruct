// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 004f0b60 G3D::WeakReferenceCountedPointer<RenderBase::Chunk> deleting destructor as its own unit (hand-written: compiler-generated ??_G; vtable forced by an instantiated factory) // PARKED: extra COMDATs (ctor+make<>) forcing vtable fail thr5
// roc-sym: ??_G?$WeakReferenceCountedPointer@VChunk@RenderBase@RBX@@@G3D@@UAEPAXI@Z
#include "RenderLib/AggregateChunk2008.h"

template<class T> T* make() { return new T; }
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>* make<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >();
