// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0041dd60 ??0InsertDecal@@QAE@PAVDataModel@RBX@@PBD@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "InsertDecal.h"
#include "StandardVerbs.h"
template<class T> struct char_traits;
    template<class T> class allocator;
    template<class T, class Traits, class Alloc>
    class __declspec(dllimport) basic_string {
        char storage[28];


        ~basic_string();
    };
    typedef basic_string<char, char_traits<char>, allocator<char> > string;
 InsertDecal::InsertDecal(RBX::DataModel * value, char const * text)
: RBX::EditSelectionVerb(std::string(text), value)
{
}
