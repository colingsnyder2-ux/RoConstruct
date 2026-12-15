// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 004de250 is std::vector<G3D::Vector3>::push_back (?push_back@?$vector@VVector3@G3D@...), now recovered natively in ViewNewBrickMeshBuild2008.cpp.
// The former fake body here pulled in checked-iterator __invalid_parameter_noinfo, which the original release build does not use.






























