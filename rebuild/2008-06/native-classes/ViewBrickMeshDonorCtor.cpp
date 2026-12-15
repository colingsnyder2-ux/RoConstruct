// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// RBX::View::BrickMesh::BrickMesh(size, surfaceTypes, color) (private ctor, donor rbxgs namespace View). Only the donor copy of
// BrickMesh::create inside the STOPGAP V2_bevelPlain unit calls it (that unit #includes the donor BrickMesh.cpp). The 2008-06 exe has
// no RBX::View::BrickMesh: the original class is RBX::ViewNew::BrickMesh with the 7-arg ctor (004e58b0 callers pass 0,0,0,0.0f), so
// that create() copy is dead code. INFERRED: a thiscall stub with the same stack shape (ret 0xc, returns this) closes the link
// without adding Render::Mesh/vtable symbols the exe never had.
struct DeadDonorCtor {
    DeadDonorCtor* ctor(const void* size, int surfaceTypes, int color) { return this; }
};
#pragma comment(linker, "/alternatename:??0BrickMesh@View@RBX@@AAE@ABVVector3@G3D@@VRenderSurfaceTypes@12@VBrickColor@2@@Z=?ctor@DeadDonorCtor@@QAEPAU1@PBXHH@Z")
// keep the stub emitted
DeadDonorCtor* (DeadDonorCtor::*keepDeadDonorCtor)(const void*, int, int) = &DeadDonorCtor::ctor;
