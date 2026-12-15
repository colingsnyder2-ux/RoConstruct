// native-flags: /Od /Ob0 /GS /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 RenderBase (compiled /Od) instance of G3D::WeakReferenceCountedPointer<Chunk>'s copy constructor (inactive):
// 00545bd0 (114 B). _WeakPtr base 004e5c00 (vtable 00826e94), own vtable 0082cf04, pointer +4 cleared, then assign
// 00542770 (registers the pointer in the referent's weak-pointer map).
#include "RenderLib/AggregateChunk2008.h"

template G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>::WeakReferenceCountedPointer(const G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>&);
