// Browser-only name bridge: DataModelEvaluateFix.cpp compiles against the donor v8world/Contact.h, which declares
// the hit-ratio statics on BlockBlockContact; the 2008-06 image has them on Contact (Contact2008.h: 00606bc0 /
// 00606bf0, defined by ContactUnit2008Contact.cpp). The two headers cannot share a unit, so the donor names forward
// to the 2008 statics (the target calls 00606bc0 / 00606bf0 directly from DataModel::evaluate 005760a1).
namespace RBX
{
	class Contact
	{
	public:
		static float contactPairHitRatio();
		static float contactFeatureHitRatio();
	};

	class BlockBlockContact
	{
	public:
		static float contactPairHitRatio();
		static float contactFeatureHitRatio();
	};

	float BlockBlockContact::contactPairHitRatio() { return Contact::contactPairHitRatio(); }
	float BlockBlockContact::contactFeatureHitRatio() { return Contact::contactFeatureHitRatio(); }
}
