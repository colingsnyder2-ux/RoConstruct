// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App
// W5 STOPGAP: server-exact unit copy of tools/rbxgs/Client/App/roc_espeon_meshcachetemplatenodeadb12afc2a180987.cpp (G3D Table node ctor 004e8b80).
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

