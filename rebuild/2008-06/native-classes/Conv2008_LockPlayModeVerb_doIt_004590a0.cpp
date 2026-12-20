// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// Retired shard (batch 33). It held the 004590a0 body under the name LockPlayModeVerb::doIt, but the identity registry
// names 004590a0 ?doIt@ToggleIDEModeVerb@@UAEXPAVIDataState@RBX@@@Z (LockPlayModeVerb::doIt is 004590d0), so the body
// was never credited. Both bodies now live in their original unit, native-classes/ViewVerbs.cpp. Kept empty so the
// file is not deleted.
