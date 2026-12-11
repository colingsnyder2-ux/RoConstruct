// native-flags: /Od /Ob0 /GS /EHsc /MD
#include <map>
// INFERRED: the Mesh::Level::makeSWSubMesh caller uses an unsigned vertex index and stores its unsigned remapped index.
template class std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, unsigned int> >, false> >;
