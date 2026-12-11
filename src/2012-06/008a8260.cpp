// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace FLog { extern unsigned char Asserts; }
namespace G3D {
class Vector3 { public: float x, y, z; };
class Vector3int16 { public: short x, y, z; };
}
namespace RBX {
void FastLog(unsigned char level, const char* message);
extern bool (*assertionHook)(const char* expr, const char* file, int line);
#define RBXASSERT(expr, text) \
    if (FLog::Asserts != 0 && !(expr)) { \
        if (assertionHook == 0 || !assertionHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\V8World\\Block.cpp", __LINE__)) \
            FastLog(FLog::Asserts, text); \
    }
enum NormalId { NORM_X, NORM_Y, NORM_Z, NORM_X_NEG, NORM_Y_NEG, NORM_Z_NEG };
class Block {
public:
    char pad[0x28];
    const G3D::Vector3* vertices;
    const G3D::Vector3* getEdgePoint(const G3D::Vector3int16& clip, NormalId& normalID) const;
};
const G3D::Vector3* Block::getEdgePoint(const G3D::Vector3int16& clip, NormalId& normalID) const
{
    if (clip.x == 0)
    {
        normalID = NORM_X;
        return &this->vertices[2 * (clip.y <= 0) + 4 + (clip.z <= 0)];
    }
    else if (clip.y == 0)
    {
        normalID = NORM_Y;
        return &this->vertices[4 * (clip.x <= 0) + 2 + (clip.z <= 0)];
    }
    else
    {
#line 274
        RBXASSERT(!clip.z, "!clip.z file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\V8World\\Block.cpp line: 274");
        normalID = NORM_Z;
        return &this->vertices[4 * (clip.x <= 0) + 1 + 2 * (clip.y <= 0)];
    }
}
}