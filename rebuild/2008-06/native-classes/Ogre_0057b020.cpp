// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0057b020: Ogre::Resource::setBackgroundLoaded(bool) { mIsBackgroundLoaded = bl; } (byte +0x68, ret 4).
// INFERRED: minimal Resource layout (vptr + 0x64 bytes) so the flag lands at +0x68; the real class is in rgmain.
namespace Ogre {
class Resource {
public:
    virtual void setBackgroundLoaded(bool bl);
    char pad[0x64];
    bool mIsBackgroundLoaded;
};
void Resource::setBackgroundLoaded(bool bl) { mIsBackgroundLoaded = bl; }
}
