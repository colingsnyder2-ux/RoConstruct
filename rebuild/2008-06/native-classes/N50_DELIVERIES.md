# n50 delivery manifest (bdiff 34 -> 9)

Every row cleared in the n50 batch, with its delivery method. Object-level
deliveries live under `out/one-build/native-sources/cand/n50/` (gitignored) and
are staged through `work/native-client/link/rounds-n50-*.txt`; the tracked
sources/headers that reproduce them are listed here.

## Exact-body deliveries (tracked source reproduces the body)

| Row | Function | Delivery |
|---|---|---|
| 004dc040 | ViewG3D::updateLighting | UpdateLightFix2008.cpp (insert after LuaArguments2008Recovery_005ad380) |
| 00672f50 | AdornRbxGfx quad | QuadFix2008.cpp (insert after Fn_00670780) + AdornRbxGfxShapes strip |
| 00672ba0 | AdornRbxGfx sphere | SphereFix2008.cpp (insert after UnclassifiedMiscCT) |
| 006735a0 | AdornRbxGfx ray | RayFix2008.cpp (insert after UnclassifiedMiscCT) |
| 006726a0 | AdornRbxGfx cylinderAlongX | AdornRbxGfxCylX_006726a0.cpp (suffix fix "c01adorn") |
| 0042db20 | Lua::LuaArguments2008::push | luaargs-shadow (decl-only Value ctor) + LuaArgs.cpp flags |
| 006f5970 | CXTPRibbonControlSystemPopupBarButton::CreateObject | CreateObjFix2008.cpp (minimal TU, /Ob2) + XTP.lib member with definition renamed CreateObjectRemoved |
| 006832b0 | Ogre::TwoDManager::render | TwoDManagerRenderFix2008.cpp + OgreRbxNodeTwoDManager.cpp render stripped |
| 0060ec60 | DragUtilities::unJoinFromOutsiders | Inferred_0060ec60.cpp delivered; empty stopgap body removed from StopgapLuaPush2008.cpp |
| 00451210 | boost::iostreams::detail::copy_impl | copyimpl-shadow/boost/iostreams/copy.hpp + CScriptEditor.cpp flags |
| 0046cf40 | std::_String_const_iterator::operator+= | iterop-shadow/xstring + Fn_00650660.cpp flags |
| 0048ee50 | sp_counted_impl_pd<ArrowButton*, Deleter>::dispose | DisposeFix2008.cpp + dispose-shadow/v8tree/Instance.h (predelete public) |
| 0063bb70 | boost::function0 converting ctor | BindTFix2008.cpp + bindt-shadow/boost/function/function_template.hpp (assign_to by reference) |
| 004649f0 | MarshaledListener::onEvent | util/MarshaledListener.h now uses ATL::CCritSecLock (core header edit) |
| 006a17f0 | __ftol2_sse | Ftol2Fix.obj: CRT ftol2 member with type field cleared on the 3 sibling labels (extent artifact) |
| 00546070 | std::_Allocate<int> | AllocateFix2008.cpp + alloc-exc-shadow/exception (bad_alloc ctors declared-only), /Ot /Oy- |

## Registry relabels (identity-registry.json, gitignored/generated)

Descriptor dtor x6 (0040abc0/004a34e0/004a3d40/005a3410/005da290/00633750 to their
prev_name owners), 0048dba0 placeholder -> holder<shared_ptr<Instance>> dtor,
006a16be BallBall ??_G -> __purecall, 0060ecd0 -> joinToOutsiders, 005eae10 ->
createJointsToWorld, 007d72e8 ehhandler stub -> RobloxAuthenticate stub, 00776720
CFont dtor -> CXTPPropertyGridItemMetrics dtor, 005e9460 placeholder ->
World::onPrimitiveCanCollideChanged, 0044f5a0 ??_E -> ??_G (scalar-deleting body),
0054b070 Array<int> -> Array<Vector3>.

## Obj-level patches (winner copies renamed; same-length symbol substitution)

V3_bevelFull.obj, V3_bevelPlain.obj (_Allocate@H), client_app_v8datamodel_DebrisService.cpp.obj
(bind_t ctor), client_win_SaveToRobloxDialog.cpp.obj (Publish ??_E/??_G),
CreatableSharedCount2008.obj + client_app_gui_arrowpanel.cpp.obj (dispose),
OgreRbxNodeTwoDManager.obj (render stripped), XTP.lib member XTPRibbonSystemButton.obj.
