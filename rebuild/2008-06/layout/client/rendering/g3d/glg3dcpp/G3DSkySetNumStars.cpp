// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// G3D::Sky::setNumStars(int) 007b45e0: not in the 6.09 source (exe G3D is later). INFERRED from the asm: resize star (+0x38) and
#include <GLG3D/Sky.h>
#include <G3D/g3dmath.h>
#include <G3D/Vector3.h>
#include <G3D/Vector4.h>

namespace G3D
{
	void Sky::setNumStars(int n)
	{
		if (n != star.size())
		{
			star.resize(n);
			starIntensity.resize(n);
			for (int i = star.size() - 1; i >= 0; --i)
			{
				star[i] = Vector4(Vector3::random(), 0.0f);
				float u = uniformRandom();
				starIntensity[i] = square(u) + .1f;
			}
		}
	}
}
