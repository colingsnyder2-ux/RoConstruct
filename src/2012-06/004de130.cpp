// from server: 90% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace Ogre {
class __declspec(dllimport) TexturePtr
{
public:
    TexturePtr &operator=(const TexturePtr &);
    void *vt; void *rep; unsigned *use; int method;
};
}
struct Elem { float a, b; Ogre::TexturePtr tex; };
void __cdecl fill(Elem *first, Elem *last, const Elem &val){ Elem *p = first; while (p != last) { *p = val; p++; } }
