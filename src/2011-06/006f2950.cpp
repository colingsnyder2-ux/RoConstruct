// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Coordinates {
    float x;
    float y;
    Coordinates(float x, float y) : x(x), y(y) {}
};

struct CoordinateSource {
    float prefix[0x23c / sizeof(float)];
    float x;
    float y;
    Coordinates coordinates() const;
};

Coordinates CoordinateSource::coordinates() const {
    return Coordinates(x, y);
}

