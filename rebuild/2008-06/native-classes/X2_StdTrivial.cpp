// native-flags: /Od /Ob0 /GS- /MD
// STOPGAP X2: /Od std instances (wildmagic-style flags): numeric_limits<float>::infinity, std::less<T> (T with out-of-line operator<), map::begin.
#include <map>
#include <limits>
#include <functional>
struct X2Chunk { bool operator<(const X2Chunk&) const; };  // INFERRED: 005424e0 calls an out-of-line compare (WeakReferenceCountedPointer<Chunk> operator<)
bool (std::less<X2Chunk>::*x2_less)(const X2Chunk&, const X2Chunk&) const = &std::less<X2Chunk>::operator();
typedef std::map<unsigned short, int> X2Map;
X2Map::iterator (X2Map::*x2_begin)() = &X2Map::begin;
