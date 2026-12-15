// native-flags: /O2 /GS- /EHsc /MD /D_MBCS
// STOPGAP: fallback IAT slots for the FMOD import thunks (StopgapFmodSet3D.cpp 0069fbee, Y1_FmodChannelSetUserData.cpp 0069fbf4). If the link has no fmodex import library the thunks'
// `jmp [__imp_...]` would be a null call; /alternatename points the unresolved import names at no-op FMOD_OK stubs (functional: audio calls do nothing). A real fmodex import definition wins.
enum FMOD_RESULT { FMOD_OK = 0 };
static FMOD_RESULT __stdcall fmodSet3DSettingsNoop(void*, float, float, float) { return FMOD_OK; }
static FMOD_RESULT __stdcall fmodSetUserDataNoop(void*, void*) { return FMOD_OK; }
extern "C" void* fmod_slot_set3D = (void*)&fmodSet3DSettingsNoop;
extern "C" void* fmod_slot_setUserData = (void*)&fmodSetUserDataNoop;
#pragma comment(linker, "/alternatename:__imp_?set3DSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@MMM@Z=_fmod_slot_set3D")
#pragma comment(linker, "/alternatename:__imp_?setUserData@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAX@Z=_fmod_slot_setUserData")
#pragma comment(linker, "/alternatename:__imp__FMOD_Channel_SetUserData@8=_fmod_slot_setUserData")
