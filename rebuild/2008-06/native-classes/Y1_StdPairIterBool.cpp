// native-flags: /Od /Ob0 /GS- /EHsc /MD
// std::pair<map<unsigned short, unsigned char>::iterator, bool>::pair(const iterator&, const bool&) 00550b20: an unoptimized
// (/Od, ebp frame) instance emitted by the WildMagic ConvexClipper unit (Geometry/WmlConvexClipper.cpp), shared by ICF with the
// other pair<iterator, bool> instances. Inactive.
#include <map>

typedef std::map<unsigned short, unsigned char> Y1Map;
template std::pair<Y1Map::iterator, bool>::pair(const Y1Map::iterator&, const bool&);
