// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP: import thunk, not a source function. 0069fbf4 is `jmp [0x802f60]`, the import-library stub of fmodex.dll
// FMOD::Channel::setUserData(void*). Same pattern as AutoRecover_0069fbd6.cpp: a stdcall member whose body tail-calls the
// stdcall C-API import FMOD_Channel_SetUserData (identical frame: this, userdata), which compiles to one jmp through an IAT slot.
enum FMOD_RESULT { FMOD_OK = 0 };
struct FMOD_CHANNEL;
extern "C" __declspec(dllimport) FMOD_RESULT __stdcall FMOD_Channel_SetUserData(FMOD_CHANNEL* channel, void* userdata);

namespace FMOD
{
	class Channel
	{
	public:
		FMOD_RESULT __stdcall setUserData(void* userdata);
	};

	FMOD_RESULT __stdcall Channel::setUserData(void* userdata)
	{
		return FMOD_Channel_SetUserData((FMOD_CHANNEL*)this, userdata);
	}
}
