// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"

static int orderedCompare(const G3D::Vector3& a, const G3D::Vector3& b) // 004dc360
{
	if (a.x < b.x)
		return -1;
	if (a.x > b.x)
		return 1;

	if (a.y < b.y)
		return -1;
	if (a.y > b.y)
		return 1;

	if (a.z < b.z)
		return -1;
	if (a.z > b.z)
		return 1;

	return 0;
}

inline bool Lookup::operator<(const Lookup& other) const
{
	int c = orderedCompare(size, other.size);
	if (c < 0)
		return true;
	if (c > 0)
		return false;
	if (surfaceTypes.data < other.surfaceTypes.data)
		return true;
	if (surfaceTypes.data > other.surfaceTypes.data)
		return false;
	if (color < other.color) // an if statement: `return color < other.color` materializes the bool (setl)
		return true;
	return false;
}

template Variations& std::map<Lookup, Variations>::operator[](const Lookup&);

template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<Lookup const, Variations> > >;

template class std::_Tmap_traits<Lookup, Variations, std::less<Lookup>,
    std::allocator<std::pair<Lookup const, Variations> >, 0>;

template class std::_Tree<
    std::_Tmap_traits<Lookup, Variations, std::less<Lookup>, std::allocator<std::pair<Lookup const, Variations> >, 0> >;

template class std::allocator<std::_Tree_nod<std::_Tmap_traits<Lookup, Variations, std::less<Lookup>,
    std::allocator<std::pair<Lookup const, Variations> >, 0> >::_Node*>;

template class std::allocator<std::pair<Lookup const, Variations> >;
