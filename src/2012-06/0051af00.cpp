// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
#include <istream>
struct DS {
    char pad[0x28];
    std::istream* s;
    void seek(unsigned pos);
    void skip(long c);
};
void DS::seek(unsigned pos)
{
    s->clear();
    s->seekg((std::streamoff)pos, std::ios::beg);
}
