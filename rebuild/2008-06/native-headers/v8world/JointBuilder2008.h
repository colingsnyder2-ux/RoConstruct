#pragma once

namespace RBX
{
	class Joint;
	class Primitive;

	// v8world/JointBuilder.h without its includes: that header brings in the 2007 Primitive.h and Joint.h, which cannot be
	// combined with Primitive2008.h and Joints2008.h.
	class JointBuilder
	{
	public:
		static Joint* canJoin(Primitive* p0, Primitive* p1);
	};
}
