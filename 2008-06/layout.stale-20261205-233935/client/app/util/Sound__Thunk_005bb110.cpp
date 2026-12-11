// =============================================================================
// Sound__Thunk_005bb110.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Sound__Thunk_005bb110.cpp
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

#include "../../../../native-classes/OgreAuto_RBX_Soundscape_SoundService.cpp"
// INFERRED: 005bb110 is a 5-byte jump to std::_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> >::~_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> >: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_005bb110 : std::_Tree<class std::_Tmap_traits<class RBX::Soundscape::SoundId,class boost::shared_ptr<class RBX::Soundscape::Sound>,struct std::less<class RBX::Soundscape::SoundId>,class std::allocator<struct std::pair<class RBX::Soundscape::SoundId const ,class boost::shared_ptr<class RBX::Soundscape::Sound> > >,0> > { ~Thunk_005bb110(); };
Thunk_005bb110::~Thunk_005bb110() {}
