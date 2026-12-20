# n57 deliveries: last 4 bdiff rows byte-exact (2026-12-13)

Gate n57 on top of n56 (`c91f0e525e`). Rows cleared: sparkle 00674790, OnGetExternal 0040fff0 (+ creator 0040fbf0
stays exact), render3dAdorn 00641040, processSelectionQueue 00426900. qd n57: rows gone 4, rows new 0,
unresolved 0, data nonexact 133 -> 131. Remaining bodydiff line 004138f0 is the listed flapper (rounds/flappers.txt).
Round files: work/native-client/link/rounds-n57-{swaps,objs,remove}.txt. Candidate objs: out/one-build/native-sources/cand/n57/.

Found with a preprocess-once variant harness (scratch) and 4 parallel subagent lanes.

## sparkle 00674790 (99 -> 100)
- `Ogre::VisualEngine::getSceneManager() const` added to `native-headers/OgreRbx/VisualEngine2008.h` (authentic:
  openrbx appdraw/VisualEngine.h:94 has the same accessor at +0x04; openrbx AdornRbxGfx.cpp uses
  `m_unk0x04->getSceneManager()->getName() + ...`). sparkle reads the scene manager only through it (both
  createChildSceneNode and createParticleSystem sites). Raw member reads give the wrong receiver/argument order.
- Sparkle body in `AdornRbxGfxBounds_0066fe30.cpp` updated to the 99-shape from the prior lane (scoped
  orientation, early return, explicit iterator) plus the accessor.
- Per-unit shadow `native-headers/variants/sparkle-quat-import/` (codegen analog, see provenance.json): Ogre Quaternion
  4-float ctor out of line (target calls the import); the other files are unmodified copies of quoted includers.
  Without it 77.

## OnGetExternal 0040fff0 (93 -> 100)
- `createBrowserViewExternal` (0040fbf0) is defined in CBrowserView.cpp above OnGetExternal (moved out of
  BrowserViewExternalFactory.cpp, which keeps its template instantiations). With the non-static body visible the
  `object->isIDE` store is known not to alias the address-taken `object` local (target loads it once).
  Static definition: 95. openrbx BrowserView.cpp also defines the creator right above OnGetExternal.
- Link: layout-snapshot BrowserView.cpp / BrowserViewExternalFactory.cpp with the same move (patch below),
  compiled with the compile_layout.py path (PCH, overlay); unmodified copies reproduce the staged objs exactly.

## render3dAdorn 00641040 (94 -> 100)
- New `native-classes/AxisMoveRender3dFix2008.cpp`: render3dAdorn alone with the existing
  `axis-vector-negation` profile (codegen analog: Extents() `high(-inf())` per component). End-appended obj.
- Linked ToolsSurface (layout unsplit unit) loses its render3dAdorn copy (patch below); all other functions
  byte-identical to n21's obj. In the ToolsSurface TU the direct form gives frame 0x78 (78), the named copy 94.

## processSelectionQueue 00426900 (57 -> 100)
- Original unit: CSelectionTreeCtrl functions were compiled in the same TU as CRobloxTreeCtrlNode::addChild
  (00426100) / addChildren (00426450), contiguous addresses. With addChild's body visible, findNode(instance)
  is proven not to escape `instance`, giving the short shared_count assignment and frame 0x2c. Adding an
  escape to addChild in the merged TU drops back to 57.
- Link: merged obj = layout-snapshot CRobloxTreeCtrl.cpp + CSelectionTreeCtrl.cpp (second copy of the anonymous
  ScopedAssign template dropped), replaces client_win_CRobloxTreeCtrl.cpp.obj; client_win_CSelectionTreeCtrl.cpp.obj
  removed. Union of functions unchanged except processSelectionQueue and CSelectionTreeCtrl::_GetBaseClass
  (`jmp` thunk -> `mov eax, &class; ret`, now that GetThisClass is visible). Layout merge is an owner/layout-lane
  decision; native-classes files are unchanged for this row.

## Layout-snapshot patch (pin 2b9a0f11d1) for the BrowserView / Factory / ToolsSurface candidates
```diff
--- a/client/win/BrowserView.cpp
+++ b/client/win/BrowserView.cpp
@@ -241,6 +241,27 @@
 //  2. `CIDEBrowserView* ide = dynamic_cast...` + `created` copy, store `ide ? VARIANT_TRUE : VARIANT_FALSE`:
 //     closest (169 bytes), only the eax/ecx role swap and the missing `mov ecx,eax` differ.
 //  3. `ide` pointer local with the store through `object`: same reload as this body (173 bytes).
+// 0040fbf0 createBrowserViewExternal, defined in this unit (its address sits just before OnGetExternal 0040fff0;
+// openrbx BrowserView.cpp also defines the creator right above OnGetExternal). OnGetExternal 0040fff0 is exact only
+// with this non-static definition visible: the isIDE store then cannot alias the address-taken object local.
+HRESULT __cdecl createBrowserViewExternal(ATL::CComObjectNoLock<CBrowserViewExternal>** result, int)
+{
+    HRESULT status = E_OUTOFMEMORY;
+    ATL::CComObjectNoLock<CBrowserViewExternal>* object = NULL;
+    try {
+        object = new ATL::CComObjectNoLock<CBrowserViewExternal>;
+    } catch (CException* exception) {
+        exception->Delete();
+    }
+    if (object) {
+        object->InternalAddRef();
+        status = S_OK;
+        object->InternalRelease();
+    }
+    *result = object;
+    return status;
+}
+
 HRESULT CBrowserView::OnGetExternal(LPDISPATCH* dispatch)
 {
     if (!external) {
--- a/client/win/BrowserViewExternalFactory.cpp
+++ b/client/win/BrowserViewExternalFactory.cpp
@@ -19,23 +19,6 @@
 #include <afxwin.h>
 #include "CBrowserViewExternal.h"
 
-HRESULT __cdecl createBrowserViewExternal(ATL::CComObjectNoLock<CBrowserViewExternal>** result, int)
-{
-    HRESULT status = E_OUTOFMEMORY;
-    ATL::CComObjectNoLock<CBrowserViewExternal>* object = NULL;
-    try {
-        object = new ATL::CComObjectNoLock<CBrowserViewExternal>;
-    } catch (CException* exception) {
-        exception->Delete();
-    }
-    if (object) {
-        object->InternalAddRef();
-        status = S_OK;
-        object->InternalRelease();
-    }
-    *result = object;
-    return status;
-}
 
 template class ATL::CComPtrBase<ITypeInfo2>;
 template class ATL::CComPtrBase<IUnknown>;
--- a/client/app/tool/ToolsSurface.cpp
+++ b/client/app/tool/ToolsSurface.cpp
@@ -103,15 +103,7 @@
 // plus 0x24 ('add eax, 0x24'), this pushes the local's address. Rejected (batch 40): const CoordinateFrame& binding
 // (same 287 B), const Vector3& bound to .translation (314 B, frame 0x84). The inactive lifetime trial
 // (tests/NativeAxisRenderTrial.cpp) is exact only with a non-Extents box struct (float high[3]) reinterpreted.
-void AxisMoveTool::render3dAdorn(Adorn* adorn) {
-	Extents box;
-	if (bounds(box)) {
-		G3D::CoordinateFrame frame(box.center());
-		G3D::Vector3 size = box.size();
-		G3D::CoordinateFrame cameraFrame = workspace->getGCamera().getCoordinateFrame();
-		DrawAdorn::handles3d(size, frame, adorn, HANDLE_MOVE, cameraFrame.translation);
-	}
-}
+// render3dAdorn 00641040 defined in AxisMoveRender3dFix2008.cpp
 
 MouseCommand* AxisMoveTool::isSticky() const { return new AxisMoveTool(workspace); }
 // dedup: RBX::AxisMoveTool::onMouseUp defined in Fn_006406a0.obj
```

## n58: 004138f0 ??_ECopyVerb (former flapper) exact
`virtual ~CopyVerb() {}` in native-headers/ClipboardVerbs.h: the original deleting dtor stores ??_7CopyVerb before
calling ~EditSelectionVerb (user-declared inline dtor). Without it the body ICF-folded with ~64 verb dtors and
bodydiff paired it nondeterministically. Swap cand/ins3b/DocumentInitialize.obj -> cand/n58/. Gate n58 bdiff=0.
(First n58 gate run: probe line empty under load; probe re-run by hand 2/2 steps=45, second gate PASS.)
