# Owner items (read-only core headers / pinned layout re-export)

Collected 2026-12-07 from GOAL_1TO1 Stage 5 data-scan and bodydiff work. Each needs a core-header edit
(rebuild/2008-06/native-headers/**) or a layout pin re-export; agents must not work around them.
After the edits: re-export the pin, rebuild the listed units (link/layoutobj.sh), gate.

## Data scan (RTTI type-descriptor names, link/datascan.py rows ??_R0 bytes-differ)
- Class-name strings, original `const char sX[]` (mangled 3QBDB), ours `char`: sDataModel (v8datamodel/DataModel.h:27),
  sPVInstance (v8datamodel/PVInstance.h:20), sFaceInstance (v8datamodel/FaceInstance.h:10), sSelection (v8datamodel/Selection.h:16),
  sAuthoringSettings (AuthoringSettings.h:10), sRunService (util/RunStateOwner.h:17), sServiceProvider (v8tree/Service.h:22),
  sRenderSettings (CRenderSettings.h:27). Definitions follow in DataModelClassName.cpp, NameConstants2008.cpp,
  NativeWorkspaceClassNames.cpp, AppUnit5E8_2008FaceInstance.cpp, FaceInstanceLifetime.cpp, NativeClassNames.cpp,
  AuthoringSettings.cpp, CRenderSettingsBase.cpp. Cleanup: `extern char* sRunService/sRenderSettings` in AutoRecover_00401a00,
  _004029f0, _00412d50; pointer defs of sRenderSettings/sAuthoringSettings in NativeLinkClassNames.cpp.
- Reverse, original non-const `char sX[]` (3PADA): sSparkles (Sparkles.h:29), sMessage + sHint (Message.h:21,54),
  sToolMouseCommand (ToolMouseCommand.h:7); defs in Sparkles.cpp, Message.cpp, ToolMouseCommand.cpp.
- util/LDrawEntities.h: LDraw2Lua::LDrawItem -> LuaObjectWriter, LDrawPart -> LDrawCommand (from RTTI pairs; verify vtables).
- reflection/Metadata.h:89-110: class Reflection + sReflection belong in RBX::Reflection::Metadata (orig `VReflection@Metadata@1RBX@@`).
- DONE gate mr: util/MarshalWindow.h: CMarshalWindow needs DECLARE_WND_CLASS("Roblox.MarshalWindow") (orig string 0x811c60).
- DONE gate mr: CRobloxView.h: CRobloxWnd needs DECLARE_DYNAMIC + IMPLEMENT_DYNAMIC(CRobloxWnd, CWnd) in CRobloxWndCtor2008.cpp
  (orig GetRuntimeClass 0045afd0 -> CRuntimeClass 0x819730).
- Layout unit splits: IMPLEMENT_DYNCREATE(CBrowserDoc) out of win/NullDoc.cpp, CSettingsExplorer out of win/CInstanceExplorer.cpp
  (same-TU base GetThisClass inlines; orig jmp thunks 0040df90 / 00466b70).
- InsertObject.h: `virtual bool isEnabled() const` (orig slot 2 0041f9a0); source ready, uncommitted: native-classes/InsertObjectAction.cpp,
  DocumentInitialize.cpp, native-headers/_scratch_dsfix2/InsertObject.h; needs win/InstanceExplorer.cpp re-export (merged layout unit: compile_layout keeps the committed snapshot text, native overlay does not apply; checked 12-07, isEnabled unresolved).

- DONE gate 185: native-headers/Network/Replicator2008.h:184: `class __declspec(novtable) Item : private boost::noncopyable` (orig R1 attr 0x4d;
  layout replicator.h:93 already private); rebuild NetworkReplicator2008Items.
- DONE gate cc2: native-headers/CContent.h:11-14 base order: CComObjectRootEx<CComSingleThreadModel>, CComCoClass<CContent,&CLSID_Content>,
  ISupportErrorInfoImpl<&IID_IContent>, IDispatchImpl<IContent,...>; re-export app/win/CContentRegistration.
- XItem<TextureId> vtable: original slot = real function 0043cc20 (SEH), ours the ICF-folded Notifier `ret 4` stub; declaring override not found.
- native-classes/WorkspaceStatsNativeUnit.cpp uses unit-local stand-in classes (Instance etc.) instead of the real headers:
  replace with the real v8tree/Instance.h when the unit is re-homed.

## Layout pin re-export (flags / sources)
- AppUnit5ECSurfaces.cpp switch case order (committed) not in the pinned unit.
- V8kernelMiscC (AggregatingSceneManagerBucket2008.cpp) pinned at /Od; original optimized (isFinite 004a5940/004a59e0 exact at /O2 /Ob1 /Oy /GF /GS-).

## Registry
- 55 relabel rows awaiting approval: link/rounds/relabel-proposal.tsv.
- G3D Table::remove 0047e1d0: assert __LINE__ values 1 higher than original (0x216/0x22e vs 0x215/0x22d): g3d-6.09-rbx2008 Table.h recipe patch drops one line above ~533 (roc/libs.py); check other Table instances.
- StandardOut dtor 00569590: donor header declares a user dtor (extra vtable store); needs 2008 header with implicit dtor (NATIVE_STANDARDOUT_PENDING in Leaves2008StandardOut.cpp).
- 00602770 buildMenu: registry bounds cut at 64 instructions; real function is 399 and our body is exact to its end. Fix bounds (bounds_proof.py / BOUNDS: hint).
- 005708f0 ClassDescriptor copy ctor: exact via Q1Stop_ClassDescriptor.obj but it pulls a stub unit (Name::compare unresolved); needs a non-stub Name::compare.
- 005187f0 lookVector: winning obj V2_pan_005df0c0.obj compiled /fp:fast; original precise. Rebuild that unit without /fp:fast.
- DONE gate 186 (native; pinned layout copies still use flags_88_8b): CRobloxWnd ctor 0045c730: native-headers/CRobloxView.h ByteFlags -> four members `unsigned char f88,f89,f8a,f8b;` init f88(static_cast<unsigned char>(arg)), f89(0), f8a(0), f8b(1) gives an identical body with CRobloxWndCtor2008.cpp; rename flags_88_8b[i] users (AutoRecover_0045e6c0, CRobloxWndCreateRenderDeviceV3, CRobloxWndDraw, CRobloxWndInitG3DRenderer, CRobloxWndPaint).
- Client::OnReceive 004a1070: catches end in `return RR_CONTINUE_PROCESSING;` not `break;` (exact), but the only source is a stub/volatile server unit; needs a clean native unit.
- AdornRbxGfx::sparkle 00674790: original calls dllimport Ogre::Quaternion(Real x4) out of line (import missing in ours); real OgreQuaternion.h ctor is inline. Draft AdornRbxGfxBounds_0066fe30.cpp near miss (frame 0x1a4 vs 0x164).
- Humanoid.cpp layout unit: drop native-classes/AutoRecover_0069fd20.cpp (fake Ogre::Node::getLights) from its sources in layout/evidence.json, re-export; RbxSceneNode vtable slot then resolves to the rgmain getLights import (orig thunk 0069fd20).
- mfc90 #3726 = CSimpleStringT<char>::GetString, called by CDllIsolationWrapperBase::GetModuleHandle 00412f40 out of line; ours inlines it. Find the original TU that instantiates afxcomctl32.h wrappers and its flags.
- UnclassifiedMiscAR layout unit: drop the duplicate prop_Test3 E/F (007f1f10/007fbdd0; NetworkSettings.cpp copy already exact, registers Test3 twice).
- UnclassifiedMiscFV: __ehhandler 007d72e8 (Ogre SubMesh map _Tree ctor) is the /GS form in ours, plain in original; unit needs /GS- (unverified).
- ImageList_GetImageCount/GetIcon 006ba1c0/006ba410 exact in XTPImageManager_fr.obj, but inserting it early makes its CDllIsolationWrapper copies win (004111a0 00412f40 00412fc0 004130d0 break): needs XTPImageManager_fr compiled so its wrapper COMDATs match, or ordering per symbol.
- DONE gate binder: LuaHtmlBinder2008.h:125: CLuaHtmlView::Binder : public boost::noncopyable (orig R1 attr 0x40, ours 0x4d).
- DONE gate cc2: util/NativeContentProvider.h: ContentProvider lacks `, public Service` (util/ContentProvider.h:35 has it; R3 count 21 vs 22).
- WorkspaceStatsItem R3 18 vs 22 bases: stopgap unit lacks DescribedNonCreatable/Described/NonFactoryProduct<StatsItem>, Described<Instance>; DescendentRemoving -> DescendantRemoving.
- CRbxChildFrame message map placement (orig 80e648 before vtable); CRobloxReportDocView vtable 111 vs 110 slots (extra GetMessageMap@CRobloxReportView); AbstractFactoryProduct<Instance> sub-vtable 18 vs 2 slots (005e92b0.obj).
- 004b8c20.obj defines RBX::Network::MarkerItem; original Replicator::MarkerItem (rebuild from native Replicator source).
- CRobloxView primary vtable slot 23 (+0x5c, orig 00819398): orig = 00760640 `jmp CWnd::Create`, the ICF-folded body shared with the
  XTP private `Create` forwarders (CXTPToolBar, CXTPPropertyGrid, CXTCaption...). Ours = CWnd::Create import. So the original
  CRobloxView (or VerbBinder<CRobloxView,CView>) overrides `BOOL Create(LPCTSTR, LPCTSTR, DWORD, const RECT&, CWnd*, UINT, CCreateContext*)
  { return CView::Create(...); }`. win/RobloxView.cpp is a merged layout unit (canonical obj cand/stdinl/rv168.obj): needs re-export.
- Data relabels 12-07: sLaserTool -> 00961a44, sArrowTool -> 0095a9b0 (registry addresses 009333dc/009333e0 lie inside another
  string, 0 refs); rows in link/rounds/relabel-proposal.tsv.
- Replicator::OnReceive 004b8c20: native ReplicatorOnReceive2008.cpp is exact (scratch header _scratch_onrecv/Network/Replicator2008.h;
  emits MarkerItem as Replicator::MarkerItem). Not linked: needs core Replicator2008.h changes (DescriptorDictionary<D>::Receiver
  {descriptors, receiveBits, reserved; receive()} at +0x24 and send(); Replicator private OnReceive_ID_TIMESTAMP 004abc00 (returns
  PluginReceiveResult) and receiveData 004b8b60 (ID_DATA branch; ReplicatorOnReceiveTimestamp.cpp binds 004b8b60 wrongly)), plus native
  bodies for send 004addb0/004adec0 and Receiver::receive 004b1710/004b17f0 (only stand-in S::f units exist today).
- WorkspaceStatsNativeUnit.cpp now uses the real Instance/Stats headers (R3 22 bases exact, gate pending); ctor still takes unit-local
  views (StatsWorkspaceView...) because World2008.h / RunService / Workspace.h lack the members it reads (environmentSpeed, numPrimitives,
  getMetric, physicsCPU..., file/sync/xml/join time getters, statsFPS): add those, then drop the view types and the sname alias.
