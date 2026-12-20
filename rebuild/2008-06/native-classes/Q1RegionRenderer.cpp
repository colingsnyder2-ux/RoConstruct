// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// NOT BYTE-EXACT 177 vs 184 B: target loads the Vector4 into x87 before the Color4 constants and keeps the array offset in a stack slot; ~10 spellings tried.
// Q1 (inactive): RegionRenderer::render(Adorn*) 00608890 (184 B). Identity: registry name only; the class is a debug
// painter that sets an identity object-to-world frame (Adorn vtable +0x38 setObjectToWorldMatrix) and draws one
// translucent box per Vector4 region (Adorn vtable +0x40 box), solid Color4(1, 0.2, 0.2, 0.5) (.rdata 008249f8 / 00819bac),
// wire Color4::clear() 007baf10, height 20.0 (.rdata 008222f0).
#include "RbxGraphics/Adorn.h"
#include "G3D/Array.h"
#include "G3D/Vector4.h"
#include "G3D/AABox.h"
#include "G3D/Color4.h"
#include "G3D/CoordinateFrame.h"

// INFERRED: Vector4 = (minX, minZ, maxX, maxZ) of a region (asm builds AABox((x,0,y),(z,20,w))).
class RegionRenderer
{
public:
	G3D::Array<G3D::Vector4> regions;
	void render(RBX::Adorn* adorn);
};

void RegionRenderer::render(RBX::Adorn* adorn)
{
	adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
	for (int i = 0; i < regions.size(); ++i)
	{
		const G3D::Vector4& r = regions[i];
		adorn->box(G3D::AABox(G3D::Vector3(r.x, 0.0f, r.y), G3D::Vector3(r.z, 20.0f, r.w)),
			G3D::Color4(1.0f, 0.2f, 0.2f, 0.5f), G3D::Color4::clear());
	}
}
