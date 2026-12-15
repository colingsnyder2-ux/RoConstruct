// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Inactive native 2008-06 recovery: the out-of-line RBX::ContentId comparison operator of the original ContentId /
// ContentProvider unit (0055bd10 ContentProvider::isUrl, 0055bd50 operator<, 0055bd60 operator!=, 0055bd80
// ContentId::fromAssets(const char*)). Flags copied from ContentIdAssets.cpp / ContentIdAssetsPath.cpp without their
// slingshot-load include variant (this unit needs only the donor util/ContentProvider.h declarations).
// util/ContentProvider.h declares 'bool operator!=(const ContentId&, const ContentId&)' out of line; callers
// 00642750 (GuiDrawImage, GuiDrawImageSize.cpp), 005bd360 (SoundChannel.cpp) and 005d11e0 (HopperBin TextureId
// setter, HopperBinSelect.cpp) call 0055bd60.
#include "util/ContentProvider.h"

namespace RBX {
// 0055bd50: ??MRBX@@YA_NABVContentId@0@0@Z (identity-registry decorated signature, 10 reference votes).
// Body is one 'jmp [0x80235c]', the MSVCP90 import std::operator<(const string&, const string&): same tail-jump
// shape as operator!= below (ContentId::id is the first member).
// dsw 12-13: inline, as in the content-cache-inline util/NativeContentProvider.h of the original ContentProvider owner
// (std::less<ContentId> and the map members inline it): the 0055bd50 copy is a select-any COMDAT, so this unit no longer
// emits a strong copy; the identical COMDAT of ContentProviderLoadContent.obj supplies it (dup row gone).
inline bool operator<(const ContentId& a, const ContentId& b)
{
	return a.toString() < b.toString();
}

// 0055bd60: ??9RBX@@YA_NABVContentId@0@0@Z (identity-registry decorated signature, 8 reference votes).
// Body is one 'jmp [0x8023d8]', the MSVCP90 import std::operator!=(const string&, const string&): ContentId::id is
// the first member, so toString() passes both references through unchanged and /O2 turns the call into a tail jump.
bool operator!=(const ContentId& a, const ContentId& b)
{
	return a.toString() != b.toString();
}

// INFERRED: no exe function exists for ContentId operator== (the neighbours < 0055bd50 and != 0055bd60 are the only out-of-line
// comparisons), yet util/ContentId.h declares it and TypedPropertyDescriptor<ContentId>::equalValues (Script.cpp vtable) calls it:
// one-build link left it unresolved. Same shape as the two operators above.
bool operator==(const ContentId& a, const ContentId& b)
{
	return a.toString() == b.toString();
}
}
