// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: this looks like a destructor body. It destroys a Wml ConvexHull3<float>::Triangle
// member at offset 0xc, then runs the base/cleanup helper fn_00540370 on the object.
// The original SEH frame (try level 0 then -1) comes from the member's unwind registration.
// This file does not reproduce that frame.

namespace Wml {
template <class Real>
class ConvexHull3 {
public:
    class Triangle {
    public:
        virtual ~Triangle();
    };
};
}

namespace G3D {
class VertexAndPixelShader;
template <class T> class ReferenceCountedPointer {
public:
    ~ReferenceCountedPointer();
};
}

extern "C" void __fastcall fn_005411e0(void* self, int unusedEdx)
{
    reinterpret_cast<Wml::ConvexHull3<float>::Triangle*>(static_cast<char*>(self) + 0xc)->Wml::ConvexHull3<float>::Triangle::~Triangle(); // 00540e20 ??1Triangle@?$ConvexHull3@M@Wml@@UAE@XZ
    reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>((char*)self + 8)->~ReferenceCountedPointer(); // 00540370 -> zeroPointer at this+8 (AutoRecover_00540370.cpp)
}
