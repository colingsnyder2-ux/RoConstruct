// =============================================================================
// Vector3__V7_node_004e8880.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__V7_node_004e8880.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
