// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 007fa03c (18 B): dynamic initializer of a one-byte global in the MFC library range: the result of the
// 007bca0b code-page helper (HttpRecovery_007bca0b.cpp) called with (0, 0x900). Names INFERRED from the body.
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage);   // 007bca0b
unsigned char g_mfcCodePageResult = (unsigned char)Fn007bca0bSetCodePage(0, 0x900);   // 0097f6f0
