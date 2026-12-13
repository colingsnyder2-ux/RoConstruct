// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0065ac20 / 0065b430: out-of-line std::vector members for the BallBallContact unit.
#include <vector>
#include <utility>
namespace Ogre { struct RankedSubIndex { unsigned a, b; }; } // INFERRED: 8-byte element (size >>3 in the disassembly)
typedef std::pair<unsigned, unsigned> UU;
template UU* std::vector<UU>::_Ufill(UU*, size_t, const UU&);
template void std::vector<Ogre::RankedSubIndex>::resize(size_t, Ogre::RankedSubIndex);
