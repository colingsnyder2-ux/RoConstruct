// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/rbxgs/Client/RbxGraphics/include /I{headers}/../../../tools/rbxgs/Client/Network/include /I{headers}/../../../tools/rbxgs/Client/RbxView/include /I{headers}/../../../tools/rbxgs/Client/Rendering/g3d/include /I{headers}/../../../tools/rbxgs/Client/Rendering/g3d/zlib /I{headers}/../../../tools/rbxgs/Client/Rendering/RenderLib/include /I{headers}/../../../tools/rbxgs/Client/Rendering/AppDraw/include /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src /I{headers}/../../../tools/rbxgs/Client/App/lua-5.1.1/src /I{headers}/../../../tools/rbxgs/Client/Rendering/SDL-1.2.6/include /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /DNDEBUG /D_MBCS /fp:fast
// STOPGAP: G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>::operator=(Mesh*) 004dc4e0 (19 B; calls setPointer 00598fa0)
#include <G3D/ReferenceCount.h>
namespace RBX{namespace RenderBase{class Mesh:public G3D::ReferenceCountedObject{public:virtual ~Mesh(){}};}}
using namespace G3D;
typedef ReferenceCountedPointer<RBX::RenderBase::Mesh> P;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh>;
