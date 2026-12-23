// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" void (__cdecl * _imp___invalid_parameter_noinfo)();

struct Element {
    float x, y, z;
};

struct ElementVector {
    char header[12]; // INFERRED: _Myfirst at +0xc per assembly
    Element* _Myfirst;

    unsigned int size() const;
    Element& at(unsigned int _Pos);
};

Element& ElementVector::at(unsigned int _Pos)
{
    if (_Pos >= size())
        _imp___invalid_parameter_noinfo();

    do {
    } while (false);

    return _Myfirst[_Pos];
}
