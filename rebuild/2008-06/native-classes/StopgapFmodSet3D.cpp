// native-flags: /O2 /GS- /EHsc /MD /D_MBCS
// STOPGAP 0069fbee: FMOD::System::set3DSettings import thunk (original: `jmp dword ptr [IAT 0x802f64]`, i.e. the fmodex import-lib thunk). Reproduced as a naked jmp through a
// dllimport slot mapped onto the real import name with /alternatename. STOPGAP marker: only fills the name if the import lib does not provide it.
// RETIRED (dls 2026-12-13): this member sits before fmodex.lib in the link order, so it always won over the
// import-lib thunk (LNK4006 fmodex.lib row) instead of only filling a gap. fmodex.lib provides the authentic thunk;
// the unit now defines nothing. Former body:
//   enum FMOD_RESULT { FMOD_OK = 0 };
//   extern "C" void* imp_fmodSet3D;
//   #pragma comment(linker, "/alternatename:_imp_fmodSet3D=__imp_?set3DSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@MMM@Z")
//   namespace FMOD {
//   struct System { FMOD_RESULT __stdcall set3DSettings(float dopplerscale, float distancefactor, float rolloffscale); };
//   __declspec(naked) FMOD_RESULT __stdcall System::set3DSettings(float, float, float)
//   {
//       __asm jmp dword ptr [imp_fmodSet3D]
//   }
//   }
