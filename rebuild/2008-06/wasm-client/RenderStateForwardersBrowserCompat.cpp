// DataModel::renderPass3dAdorn (0057a6c0) was recovered with an analog helper type, Fn0057a6c0Array, standing for the
// debug region painter at 00608890, which is recovered elsewhere under its real name (native-classes/Q1RegionRenderer.cpp:
// RegionRenderer::render(Adorn*), object = the G3D::Array of regions, data at +0 / num at +4 / numAllocated at +8 as
// Fn0057a6c0Array lays it out). This binds the analog symbol to the real member; same this/argument ABI.
namespace RBX { class Adorn; }

class RegionRenderer { public: void render(RBX::Adorn* adorn); };   // 00608890

struct Fn0057a6c0Array { void consume(RBX::Adorn* a); };
void Fn0057a6c0Array::consume(RBX::Adorn* a)
{
	((RegionRenderer*)this)->render(a);
}
