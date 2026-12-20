// native-flags: /I{headers}/variants/kernel-stages /I{headers}/variants/part-embedded /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT /I{headers}/variants/boost-function-pod-vtable
// lm 2026-12-13: 2008-06 native RBX::Feature::computeLocalCoordinateFrame 00609da0 alone. Replaces the n55 LocalMimic.obj
// extract (whole rbxgs roc_trial_5f2510aaf1d0b5ed .i TU compiled without _DLL, plus .CRT$XC reloc zeroing and a
// getRenderCoord -> getRenderCoorx symbol rename), whose static-STL std::string members and Feature/descriptor copies
// were dup rows. Flags and headers as Feature.cpp (the unit's other rows); /MD defines _DLL, so the STL is msvcp90 imports.
// Body: the roc_trial shape (INSET as a two-iteration loop over uv[i] with the 2016 sign helper), which compiled to the
// 625 B the n55 extract supplied; Feature.cpp's two-statement spelling is the 627 B near miss documented there.
#include "v8datamodel/Feature.h"
#include "v8datamodel/PartInstance.h"
#include "util/NormalId.h"
#include "util/Math.h"

namespace { inline float sign2016(float value) { return (value > 0.0f) ? 1.0f : (value < 0.0f ? -1.0f : 0.0f); } }

namespace RBX
{
	G3D::CoordinateFrame Feature::computeLocalCoordinateFrame() const
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());

		if (!part)
			return G3D::CoordinateFrame();

		Extents extents = part->getPrimitive()->getExtentsLocal();

		G3D::Vector3 corner = extents.max();
		G3D::Vector3 uv = Math::vector3Abs(RBX::objectToUvw(corner, faceId));

		uv.z = 0.0f;

		switch (leftRight)
		{
			case LEFT:
				uv.x = -uv.x;
				break;

			case CENTER_LR:
				uv.x = 0.0f;
				break;
		}

		switch (topBottom)
		{
			case CENTER_TB:
				uv.y = 0.0f;
				break;

			case BOTTOM:
				uv.y = -uv.y;
				break;
		}

		switch (inOut)
		{
		case INSET:
			for (int i = 0; i < 2; ++i)
			{
				uv[i] = sign2016(uv[i]) * std::max(0.0f, static_cast<float>(fabs(uv[i]) - 1.0f));
			}
			break;

		case CENTER_IO:
			uv.x = 0.0f;
			uv.y = 0.0f;
			break;
		}

		G3D::Vector3 uvInObject = RBX::uvwToObject(uv, faceId);
		G3D::Vector3 ptInObject = extents.faceCenter(faceId) + uvInObject;

		RBX::NormalId face = getCoordOrientation() == Z_OUT
							     ? faceId
							     : RBX::intToNormalId((faceId + NORM_X_NEG) % NORM_UNDEFINED);

		return G3D::CoordinateFrame(RBX::normalIdToMatrix3(face), ptInObject);
	}
}
