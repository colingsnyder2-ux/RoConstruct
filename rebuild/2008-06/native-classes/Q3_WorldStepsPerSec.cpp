// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::Constants::worldStepsPerSec 006492e0 (mov eax, 0xf0; ret). Standalone declaration: the core
// Constants2008.h keeps the donor-only statics commented out. INFERRED: 240 from the binary's immediate.
namespace RBX
{
	class Constants
	{
	public:
		static int worldStepsPerSec();
	};

	int Constants::worldStepsPerSec()
	{
		return 240;
	}
}
