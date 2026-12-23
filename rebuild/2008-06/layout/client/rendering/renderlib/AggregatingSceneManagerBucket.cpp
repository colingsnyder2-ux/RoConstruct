// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "RenderLib/SceneManager2008.h"
#include <G3D/g3dmath.h>
#include <algorithm>
namespace RBX { namespace RenderBase {
		static bool isFinite(const G3D::Matrix3& m)
		{
			for (int i = 0; i < 3; ++i) {
				for (int j = 0; j < 3; ++j) {
					if (!G3D::isFinite(m[i][j])) {
						return false;
					}
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::Vector3& v)
		{
			if (!v.isFinite()) {
				return false;
			}

			for (int i = 0; i < 3; ++i) {
				if (G3D::abs(v[i]) > 1e10) {
					return false;
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::CoordinateFrame& cframe)
		{
			return isReasonable(cframe.translation) && isFinite(cframe.rotation);
		}

	} }
