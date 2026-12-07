// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Class-name string constants and one tolerance constant that headers declare but no source defined.
// Values read from the 2008-06 exe data; addresses in comments.
namespace RBX {
extern const char sGlobalSettings[]; const char sGlobalSettings[] = "GlobalSettings";   // 0082ef38
extern const char sGlue[];           const char sGlue[] = "Glue";                       // 0083e050
extern const char sRotateV[];        const char sRotateV[] = "RotateV";                 // 0083e068
extern const char sMotor[];          const char sMotor[] = "Motor";                     // 0083e070
extern const char sJointInstance[];  const char sJointInstance[] = "JointInstance";     // 0083e030
extern char sVisit[];                char sVisit[] = "Visit";                           // 0094f6cc
extern char sDataModel[];            char sDataModel[] = "DataModel";                   // 0082fd58
extern const char sLocalBackpack[];  const char sLocalBackpack[] = "LocalBackpack";     // 0084108c
extern char sBodyThrust[]; char sBodyThrust[] = "BodyThrust"; // 0095c734
extern char sServiceProvider[];      char sServiceProvider[] = "ServiceProvider";       // 0082f7d8
}
// INFERRED: sAutoJoint has no string of its own: the exe has no AutoJoint RTTI and both names resolve to 0083e030
// ("JointInstance"), so bind the symbol to sJointInstance rather than add a second string.
#pragma comment(linker, "/alternatename:?sAutoJoint@RBX@@3QBDB=?sJointInstance@RBX@@3QBDB")

extern char sStockSound[]; char sStockSound[] = "StockSound";                           // 0094d304
extern const float toleranceScale; const float toleranceScale = 0.03490658504f;        // 0083f6d4, 2 degrees in radians
