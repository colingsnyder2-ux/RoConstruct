// 2008-06 clothed-character mesh tables read from Roblox.exe .rdata 0x941448..0x941658 (original data, byte for byte).
// Part::updateMesh 004ef930 passes them to the seven-argument limb factory 004e54e0 (ViewNewBrickCacheRecovery2008.cpp
// createSpecialBrick) for a Humanoid torso/arm/leg wearing a Shirt/Pants, so BrickMesh::buildBevel 004e3720 maps each face to
// its region of the 408x408 clothing atlas that migrateAtlas 005ef840 composes. Names are addresses: native-classes/
// ViewNewCharacterMeshTables2008.cpp (not in the browser link) carries the same data under inferred names, with the
// right/left labels swapped relative to the call sites (004efe04 leftArm=941598, 004efe55 rightArm=941580,
// 004efebc leftLeg=9415c8, 004eff27 rightLeg=9415b0).
namespace RBX { namespace ViewNew {
// 00941448: 18 atlas rectangles (x, y, w, h) in 1/6 units of the 408x408 atlas
extern const float characterRects_00941448[72];
const float characterRects_00941448[72] = {
	0.333333343f, 0.0f, 0.166666672f, 0.333333343f,
	0.0f, 0.333333343f, 0.333333343f, 0.333333343f,
	0.5f, 0.0f, 0.166666672f, 0.333333343f,
	0.666666687f, 0.0f, 0.333333343f, 0.333333343f,
	0.0f, 0.166666672f, 0.333333343f, 0.166666672f,
	0.0f, 0.0f, 0.333333343f, 0.166666672f,
	0.333333343f, 0.333333343f, 0.166666672f, 0.333333343f,
	0.5f, 0.333333343f, 0.166666672f, 0.333333343f,
	0.666666687f, 0.333333343f, 0.166666672f, 0.333333343f,
	0.833333313f, 0.333333343f, 0.166666672f, 0.333333343f,
	0.0f, 0.666666687f, 0.166666672f, 0.166666672f,
	0.0f, 0.833333313f, 0.166666672f, 0.166666672f,
	0.333333343f, 0.666666687f, 0.166666672f, 0.333333343f,
	0.5f, 0.666666687f, 0.166666672f, 0.333333343f,
	0.666666687f, 0.666666687f, 0.166666672f, 0.333333343f,
	0.833333313f, 0.666666687f, 0.166666672f, 0.333333343f,
	0.166666672f, 0.666666687f, 0.166666672f, 0.166666672f,
	0.166666672f, 0.833333313f, 0.166666672f, 0.166666672f
};
extern const unsigned characterTable_00941568[6];
const unsigned characterTable_00941568[6] = { 3, 1, 2, 0, 4, 5 };
extern const unsigned characterTable_00941580[6];
const unsigned characterTable_00941580[6] = { 7, 9, 6, 8, 10, 11 };
extern const unsigned characterTable_00941598[6];
const unsigned characterTable_00941598[6] = { 14, 12, 13, 15, 16, 17 };
extern const unsigned characterTable_009415b0[6];
const unsigned characterTable_009415b0[6] = { 7, 9, 6, 8, 10, 11 };
extern const unsigned characterTable_009415c8[6];
const unsigned characterTable_009415c8[6] = { 14, 12, 13, 15, 16, 17 };
extern const unsigned characterTable_009415e0[6];
const unsigned characterTable_009415e0[6] = { 2, 2, 2, 2, 2, 1 };
extern const unsigned characterTable_009415f8[6];
const unsigned characterTable_009415f8[6] = { 2, 2, 2, 2, 2, 1 };
extern const unsigned characterTable_00941610[6];
const unsigned characterTable_00941610[6] = { 2, 2, 2, 2, 2, 1 };
extern const unsigned characterTable_00941628[6];
const unsigned characterTable_00941628[6] = { 2, 2, 2, 2, 2, 1 };
extern const unsigned characterTable_00941640[6];
const unsigned characterTable_00941640[6] = { 2, 2, 2, 2, 2, 1 };
}}
