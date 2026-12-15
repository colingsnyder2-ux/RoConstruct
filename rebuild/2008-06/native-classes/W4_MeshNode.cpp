// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/rbxgs/Client/RbxGraphics/include /I{headers}/../../../tools/rbxgs/Client/Network/include /I{headers}/../../../tools/rbxgs/Client/RbxView/include /I{headers}/../../../tools/rbxgs/Client/Rendering/g3d/include /I{headers}/../../../tools/rbxgs/Client/Rendering/g3d/zlib /I{headers}/../../../tools/rbxgs/Client/Rendering/RenderLib/include /I{headers}/../../../tools/rbxgs/Client/Rendering/AppDraw/include /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src /I{headers}/../../../tools/rbxgs/Client/App/lua-5.1.1/src /I{headers}/../../../tools/rbxgs/Client/Rendering/SDL-1.2.6/include /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// STOPGAP W4: server-exact unit copy (004e8880 Node<SurfaceTypes,Table> ctor).
#include <G3D/Table.h>
#include <G3D/Vector3.h>
#include <G3D/ReferenceCount.h>
struct Mesh:G3D::ReferenceCountedObject {char storage[28];};
struct Variations {G3D::ReferenceCountedPointer<Mesh> meshes[4];};
typedef G3D::Table<G3D::Vector3,Variations> Table;
struct SurfaceTypes {unsigned value;SurfaceTypes():value(0){}};
template<class K,class V> struct Entry {K key;V value;};
template<class K,class V> struct Node {unsigned hash;Entry<K,V> entry;Node* next;
Node(K k,V v,unsigned h,Node* n){this->entry.key=k;this->entry.value=v;this->hash=h;this->next=n;}};
template struct Node<SurfaceTypes,Table>;

