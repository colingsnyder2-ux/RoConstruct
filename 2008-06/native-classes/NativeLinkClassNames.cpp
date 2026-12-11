// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Link-closure data (inactive): class-name constants that the native objects built against the engine-header overlay
// reference as `char const * const` (mangled ...3QBDB). Our native headers declare the same names as `char[]`
// (3PADA, see NativeClassNames.cpp), so the const-pointer form has no definition anywhere.
// The values are the reflection class names: each is the identifier without its leading 's'
// (RenderSettings per the CRenderSettings.h comment, class name at 00815bd4).
// INFERRED: no exe symbol (the originals are string literals), so no byte proof; identifier == class name is the
// DescribedCreatable<Class, Base, sClass> convention used throughout the 2008 reflection descriptors.
namespace RBX
{
	extern const char* const sContentProvider = "ContentProvider";
	extern const char* const sChangeHistoryService = "ChangeHistoryService";
	namespace Network { extern const char* const sPlayer = "Player"; }
	namespace Metadata { extern const char* const sReflection = "Reflection"; }
	namespace Reflection
	{
		namespace Metadata
		{
			extern const char* const sClass = "Class";
			extern const char* const sClasses = "Classes";
			extern const char* const sEvents = "Events";
			extern const char* const sFunctions = "Functions";
			extern const char* const sMember = "Member";
			extern const char* const sProperties = "Properties";
		}
	}
}
extern const char* const sAuthoringSettings = "AuthoringSettings";
extern const char* const sRenderSettings = "RenderSettings";
