// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/_scratch_sky /I{headers}/../../../tools/libs/g3d-6.09/source/include
// NOT BYTE-EXACT (157 B, register allocation differs: target keeps ecx/edx swapped; 10 variants tried), never census. Same behaviour.
// G3D::Sky::setNumStars(int) 007b45e0: not in the 6.09 source (exe G3D is later). INFERRED from the asm: resize star (+0x38) and
// starIntensity (+0x44) to n when n differs, refill from the back with Vector4(Vector3::random(), 0) and square(uniformRandom()) + c.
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
