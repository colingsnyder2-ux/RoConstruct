"""Small source rewrites used only in generated browser build copies."""
from pathlib import Path
import re


# Replacement for Part::updateMesh's megatexture branch (004ef930 004efc9b..004eff4e). Tables per call site: torso
# 941568/941448/9415e0, leftArm 941598/941448/941610, rightArm 941580/941448/9415f8, leftLeg 9415c8/941448/941640,
# rightLeg 9415b0/941448/941628; scale 0.0063725486f (00826fd8).
CHARACTER_MEGATEX_BRANCH = """if (usesMegaTexture())
			{
				extern const float characterRects_00941448[72];
				extern const unsigned characterTable_00941568[6], characterTable_00941580[6], characterTable_00941598[6], characterTable_009415b0[6], characterTable_009415c8[6];
				extern const unsigned characterTable_009415e0[6], characterTable_009415f8[6], characterTable_00941610[6], characterTable_00941628[6], characterTable_00941640[6];
				G3D::ReferenceCountedPointer<RenderBase::Mesh> createSpecialBrick(const G3D::Vector3&, RenderSurfaceTypes, BrickColor, int, int, int, float);   // 004e54e0
				Instance* parent = partInstance->getParent();
				ModelInstance* model = parent ? dynamic_cast<ModelInstance*>(parent) : NULL;
				Humanoid* humanoid = (model && model->findModifierOfType<Clothing>()) ? Humanoid::modelIsCharacter(parent) : NULL;
				const unsigned* faces = NULL; const unsigned* flags = NULL;
				if (humanoid)
				{
					ContentId pants, shirt;
					if (parent->children)
					{
						for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = parent->children->begin(); it != parent->children->end(); ++it)
						{
							Clothing* c = dynamic_cast<Clothing*>(it->get());
							if (c)
							{
								if (pants.isNull() && !c->getOutfit1().isNull()) pants = c->getOutfit1();
								if (shirt.isNull() && !c->getOutfit2().isNull()) shirt = c->getOutfit2();
							}
						}
					}
					PartInstance* part = partInstance.get();
					if (part == humanoid->getTorso() && (!pants.isNull() || !shirt.isNull())) { faces = characterTable_00941568; flags = characterTable_009415e0; }
					else if (part == humanoid->getLeftArm() && !shirt.isNull()) { faces = characterTable_00941598; flags = characterTable_00941610; }
					else if (part == humanoid->getRightArm() && !shirt.isNull()) { faces = characterTable_00941580; flags = characterTable_009415f8; }
					else if (part == humanoid->getLeftLeg() && !pants.isNull()) { faces = characterTable_009415c8; flags = characterTable_00941640; }
					else if (part == humanoid->getRightLeg() && !pants.isNull()) { faces = characterTable_009415b0; flags = characterTable_00941628; }
				}
				if (faces)
				{
					RenderSurfaceTypes none; none.data = 0;
					mesh = createSpecialBrick(size, none, partInstance->getColor(), (int)faces, (int)characterRects_00941448, (int)flags, 0.0063725486f);
				}
				else
					mesh = BrickMesh::create(size, surfaces, partInstance->getColor());
			}
			else if (!specialShape)"""



# Closed 24-vertex chamfered box (6 faces, 12 edge strips, 8 corner triangles), wound outward like buildShadowBox.
LIMB_SHADOW = r'''		static void buildLimbShadow(const G3D::Vector3& h, float b, std::vector<G3D::Vector3>& v, std::vector<unsigned short>& ix)
		{
			for (int c = 0; c < 8; ++c)   // vertex c * 3 + a lies on the face normal to axis a at corner c
				for (int a = 0; a < 3; ++a)
				{
					G3D::Vector3 p;
					for (int k = 0; k < 3; ++k)
						p[k] = ((c >> k) & 1 ? 1.0f : -1.0f) * (h[k] - (k == a ? 0.0f : b));
					v.push_back(p);
				}
			struct Tri
			{
				static void add(const std::vector<G3D::Vector3>& v, std::vector<unsigned short>& ix, int i, int j, int k)
				{
					if ((v[j] - v[i]).cross(v[k] - v[i]).dot(v[i] + v[j] + v[k]) < 0.0f) { int t = j; j = k; k = t; }
					ix.push_back((unsigned short)i); ix.push_back((unsigned short)j); ix.push_back((unsigned short)k);
				}
			};
			for (int a = 0; a < 3; ++a)
			{
				const int u = 1 << ((a + 1) % 3), w = 1 << ((a + 2) % 3);
				for (int s = 0; s < 2; ++s)
				{
					const int c = s << a;   // face normal to a
					Tri::add(v, ix, c * 3 + a, (c | u) * 3 + a, (c | u | w) * 3 + a);
					Tri::add(v, ix, c * 3 + a, (c | u | w) * 3 + a, (c | w) * 3 + a);
				}
				for (int s = 0; s < 4; ++s)
				{
					// edge parallel to a, between the faces normal to the other two axes
					const int c = (s & 1 ? u : 0) | (s & 2 ? w : 0), d = c | (1 << a);
					const int f = (a + 1) % 3, g = (a + 2) % 3;
					Tri::add(v, ix, c * 3 + f, d * 3 + f, d * 3 + g);
					Tri::add(v, ix, c * 3 + f, d * 3 + g, c * 3 + g);
				}
			}
			for (int c = 0; c < 8; ++c)
				Tri::add(v, ix, c * 3, c * 3 + 1, c * 3 + 2);
		}

'''


def patch_browser_source(name, text):
    if name == 'ViewNewBrickMeshCtor.cpp':
        # 004e53c0 shrinks the stencil shadow box by the 0.065 bevel on every side, so touching character limbs
        # (torso/arms/legs) leave 0.13-stud slits of lit floor through the shadow. BROWSER: for the limb sizes only, cast
        # from the chamfered brick itself (inset 0.002) instead: contact faces stay flush, the bevel stays outside it.
        old = 'buildShadowBox(G3D::Vector3(halfSize.x - currentBevel, halfSize.y - currentBevel, halfSize.z - currentBevel),'
        if text.count(old) != 1:
            raise SystemExit(name + ' shadow box call changed; review browser source patch')
        text = text.replace(old, 'if (currentBevel > 0.0f && size.y == 2.0f && size.z == 1.0f && (size.x == 1.0f || size.x == 2.0f))\n'
                            '\t\t\t\t\tbuildLimbShadow(halfSize - G3D::Vector3(0.002f, 0.002f, 0.002f), currentBevel, shadowVertices, shadowIndices);\n'
                            '\t\t\t\telse\n\t\t\t\t\t' + old)
        old = '\t\t// 004e53c0\n'
        if text.count(old) != 1:
            raise SystemExit(name + ' constructor marker changed; review browser source patch')
        text = text.replace(old, LIMB_SHADOW + old)
    if name == 'ClassStaticsHumanoid2008.cpp':
        # Exe .rdata row 11 (Dead): all 13 (no transition) and the trailing 1075629261. The recovered table stops at row 10,
        # so Dead's transition scan read unrelated link data and re-entered FallingDown every step (splat sound spam).
        old = '13, 13, 13, 13, 13, 13, 13, 13, 13, 11}};'
        if text.count(old) != 1:
            raise SystemExit(name + ' transition table end changed; review browser source patch')
        text = text.replace(old, '13, 13, 13, 13, 13, 13, 13, 13, 13, 11},\n\t\t\t{13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 1075629261}};')
    if name == 'AppUnit57C_2008Script.cpp':
        # "Source" and "LinkedSource" are LEGACY (functionality 0) in the recovered descriptors, so PropertyDescriptor::write
        # skips them and Instance::clone (an XML write + read round trip) gave every cloned Script the default
        # print("Hello world!") source: StarterPack tools (sword), spawned clones, Tool scripts never ran. The 2008 place
        # files carry both elements per Script, so the real exe streams them: STREAMING (4, not UI so the grid stays short).
        for prop in ('"Source", "Data", &Script::getEmbeddedCode, &Script::setEmbeddedCode, Reflection::PropertyDescriptor::LEGACY',
                     '"LinkedSource", "Data", &Script::getScriptId, &Script::setScriptId, Reflection::PropertyDescriptor::LEGACY'):
            if text.count(prop) != 1:
                raise SystemExit(name + ' Script property descriptors changed; review browser source patch')
            text = text.replace(prop, prop.replace('LEGACY', 'STREAMING'))
    if name == 'NetworkID.cpp' and '_strnicmp' in text:
        text = '#include <strings.h>\n#define _strnicmp strncasecmp\n' + text
    if name == 'AppUnit5B4SoundReflection.cpp':
        old = 'Reflection::EnumDesc<Soundscape::ReverbType>::EnumDesc()'
        if text.count(old) != 1:
            raise SystemExit(name + ' enum descriptor constructor changed; review browser C++ syntax patch')
        text = text.replace(old, 'template<> ' + old)
    if name == 'PhysicsService.cpp':
        lines = text.splitlines(keepends=True)
        removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
        if len(removed) < 2:
            raise SystemExit(name + ' MSVC STL instantiations changed; review browser source patch')
        text = ''.join(line for line in lines if line not in removed)
    if name == 'AppUnit424_2008ScriptContextTemplates.cpp':
        for include in ('#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"   // first: MFC/ATL before windows.h; CLuaFunction\n',
                        '#include "LuaArgs.h"\n'):
            if text.count(include) != 1:
                raise SystemExit(name + ' MFC include changed; review browser-only split')
            text = text.replace(include, '')
        start = 'extern void __cdecl valueToVariant(RBX::Reflection::Value*, VARIANT*);'
        end = '// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).'
        if text.count(start) != 1 or text.count(end) != 1:
            raise SystemExit(name + ' COM method boundary changed; review browser-only split')
        left = text.index(start)
        right = text.index(end, left)
        text = text[:left] + text[right:]
    if name == 'AppUnit418_2008Creators.cpp':
        lines = text.splitlines(keepends=True)
        removed = [line for line in lines if line.startswith('#include ') and 'DHTMLWindowService2008.h' in line
                   or (line.startswith('template ') and 'DHTMLWindowService' in line)]
        if len(removed) != 4:
            raise SystemExit(name + ' DHTML creator block changed; review browser-only split')
        text = ''.join(line for line in lines if line not in removed)
    if name == 'AppLeaves2008DHTMLWindow.cpp':
        # Embedded DHTML: the recovered DHTMLWindow workers/descriptors run against the browser
        # CLuaHtmlView (browser-mfc/BrowserLuaHtmlView.h, implemented in BrowserDhtmlCompat.cpp)
        # instead of the COM/MSHTML LuaHtmlBinder2008.h, which has no browser surface.
        old = '#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"   // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)'
        if text.count(old) != 1:
            raise SystemExit(name + ' LuaHtmlBinder include changed; review browser DHTML split')
        text = text.replace(old, '#include "BrowserLuaHtmlView.h"   // BROWSER: embedded CLuaHtmlView (see BrowserDhtmlCompat.cpp)')
        # The browser reflection.h spells the descriptor security enum FunctionDescriptor::Security
        # (same fix as AppUnit5BC_2008Visit.cpp) and member access in declareSignature needs this->.
        if text.count('\t\t\tSecurity security)') != 3:
            raise SystemExit(name + ' BoundFuncDesc security spellings changed; review browser DHTML split')
        text = text.replace('\t\t\tSecurity security)', '\t\t\tFunctionDescriptor::Security security)')
        old = ('\t\t\tsignature.resultType = &Type::singleton<typename result_type>();\n'
               '\t\t\tsignature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);\n'
               '\t\t\tsignature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);\n'
               '\t\t\tsignature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);')
        if text.count(old) != 1:
            raise SystemExit(name + ' declareSignature body changed; review browser DHTML split')
        text = text.replace(old, old.replace('\t\t\tsignature.', '\t\t\tthis->signature.'))
        # G3D::format is variadic: passing std::string for %s is an error under clang (native MSVC took it).
        old = 'G3D::format("Instance does not have property %s", property)'
        if text.count(old) != 1:
            raise SystemExit(name + ' bind format call changed; review browser DHTML split')
        text = text.replace(old, 'G3D::format("Instance does not have property %s", property.c_str())')
        # The DocumentComplete raiser lived in the unrecovered CLuaHtmlView unit; the browser view
        # (BrowserDhtmlCompat.cpp) fires it from the embedded frame's load event.
        anchor = 'event_DocumentComplete("DocumentComplete", "url")'
        if text.count(anchor) != 1:
            raise SystemExit(name + ' DocumentComplete descriptor changed; review browser DHTML split')
        text += ('\n// BROWSER ONLY: raised by BrowserDhtmlCompat when the embedded iframe fires load\n'
                 '// (original: CLuaHtmlView::OnDocumentComplete in the unrecovered view unit).\n'
                 'void browserRaiseDocumentComplete(DHTMLWindow* window, const char* url)\n'
                 '{\n'
                 '\tevent_DocumentComplete.fire(window, std::string(url ? url : ""));\n'
                 '}\n')
    if name == 'AppLeaves2008Marshaller.cpp':
        # Single-threaded WASM: no hidden ATL window or message pump, so the Marshaller constructor
        # creates nothing and post() runs the function inline exactly like onExecute (0041a410).
        old = '    Create(NULL, NULL, NULL, WS_POPUP);'
        if text.count(old) != 1:
            raise SystemExit(name + ' window creation changed; review browser Marshaller split')
        text = text.replace(old, '    // BROWSER: no hidden ATL window - post() runs inline (see below).')
        old = ('void Marshaller::post(boost::function0<void> function)\n'
               '{\n'
               '    {\n'
               '        boost::mutex::scoped_lock lock(mutex);\n'
               '        queue.push_back(function);\n'
               '    }\n'
               '    ::PostMessage(m_hWnd, 0x465, 0, 0);\n'
               '}')
        if text.count(old) != 1:
            raise SystemExit(name + ' post body changed; review browser Marshaller split')
        text = text.replace(old, 'void Marshaller::post(boost::function0<void> function)\n'
                                 '{\n'
                                 '    // BROWSER: inline, like onExecute, instead of queue + PostMessage(0x465).\n'
                                 '    try\n'
                                 '    {\n'
                                 '        function();\n'
                                 '    }\n'
                                 '    catch (std::exception& e)\n'
                                 '    {\n'
                                 '        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);\n'
                                 '    }\n'
                                 '}')
    if name == 'BoundFuncDescDHTMLBind2008.cpp':
        # Arguments is inherited through the dependent base FuncDesc<Class>; clang's two-phase
        # lookup does not find it and picks the namespace-scope typedef std::vector<boost::any>
        # Arguments of reflection/signal.h instead (MSVC delayed lookup found the base member).
        old = 'void BoundFuncDesc<Class, Function, 3>::execute(DescribedBase* instance, Arguments& arguments) const'
        if text.count(old) != 1:
            raise SystemExit(name + ' execute signature changed; review browser syntax patch')
        text = text.replace(old, 'void BoundFuncDesc<Class, Function, 3>::execute(DescribedBase* instance, FunctionDescriptor::Arguments& arguments) const')
    if name == 'Inferred_005aed40.cpp':
        # ScriptContext.h declares the closures as function1<size_t,...>/function2<void,size_t,...>
        # (PushArgumentsClosure/ReadResultsClosure); the unit spells them unsigned int (same on wasm32).
        old = 'boost::function1<unsigned int, lua_State*, std::allocator<boost::function_base> > pushArguments, boost::function2<void, lua_State*, unsigned int, std::allocator<boost::function_base> > readResults'
        if text.count(old) != 1:
            raise SystemExit(name + ' call closure signature changed; review browser syntax patch')
        text = text.replace(old, old.replace('unsigned int', 'size_t'))
    if name == 'AppUnit5BC_2008Visit.cpp':
        old = 'const char* arg1Name, const char* arg2Name, Security security)'
        if text.count(old) != 1:
            raise SystemExit(name + ' bound descriptor signature changed; review browser syntax patch')
        text = text.replace(old, 'const char* arg1Name, const char* arg2Name, FunctionDescriptor::Security security)')
    if name == 'ScriptApp2008SoundType.cpp':
        old = 'Reflection::EnumDesc<SoundType>::EnumDesc()'
        if text.count(old) != 1:
            raise SystemExit(name + ' enum descriptor constructor changed; review browser syntax patch')
        text = text.replace(old, 'template<> ' + old)
    if name == 'NetworkSettings.cpp':
        old = 'setName(ClassName);'
        if text.count(old) != 1:
            raise SystemExit(name + ' dependent setName call changed; review browser syntax patch')
        text = text.replace(old, 'this->setName(ClassName);')
        for cls in ('NetworkSettings::PhysicsSendMethod', 'NetworkSettings::PhysicsReceiveMethod'):
            old = 'Reflection::EnumDesc<' + cls + '>::EnumDesc()'
            if text.count(old) != 1:
                raise SystemExit(name + ' enum descriptor constructor changed; review browser syntax patch')
            text = text.replace(old, 'template<> ' + old)
    if name == 'BlockBlockContactStep.cpp':
        old = '\t\t\t\tif (crossAxis.unitize() <= 0.001f)\n\t\t\t\t\treturn planeContact;'
        if text.count(old) != 1 or text.count(', -crossAxis)') != 2:
            raise SystemExit(name + ' cross-axis edge calls changed; review browser ref patch')
        text = text.replace(old, old + '\n\t\t\t\tG3D::Vector3 negativeCrossAxis = -crossAxis;')
        text = text.replace(', -crossAxis)', ', negativeCrossAxis)')
    if name == 'EnumDescriptorRegistry.cpp':
        text = text.replace('const type_info& type', 'const std::type_info& type')
    if name == 'DebugSettings.cpp':
        text = text.replace('\t\tsetName(ClassName);', '\t\tthis->setName(ClassName);')
        text = text.replace('\tReflection::EnumDesc<', '\ttemplate<> Reflection::EnumDesc<')
    if name == 'AppUnit668TreeStage2.cpp':
        old_loop = (
            '\t\t\tstd::set<Assembly*>::iterator it;\n'
            '\t\t\tfor (it = assemblies.begin(); it != assemblies.end(); ++it)\n'
            '\t\t\t{\n'
            '\t\t\t\tcleanAssembly(*it);\n'
            '\t\t\t}\n'
            '\t\t\tassemblies.clear();\n\n'
            '\t\t\twhile (edges.size() != 0)\n'
            '\t\t\t{\n'
            '\t\t\t\tstd::set<Edge*>::iterator e = edges.begin();\n'
            '\t\t\t\tcleanEdge(*e);\n'
            '\t\t\t\t(*e)->setInEdgeList(false);\n'
            '\t\t\t\tedges.erase(e);\n'
            '\t\t\t}'
        )
        new_loop = (
            '\t\t\twhile (!assemblies.empty())\n'
            '\t\t\t{\n'
            '\t\t\t\tAssembly* a = *assemblies.begin();\n'
            '\t\t\t\tassemblies.erase(assemblies.begin());\n'
            '\t\t\t\tcleanAssembly(a);\n'
            '\t\t\t}\n\n'
            '\t\t\twhile (!edges.empty())\n'
            '\t\t\t{\n'
            '\t\t\t\tEdge* edge = *edges.begin();\n'
            '\t\t\t\tedges.erase(edges.begin());\n'
            '\t\t\t\tedge->setInEdgeList(false);\n'
            '\t\t\t\tcleanEdge(edge);\n'
            '\t\t\t}'
        )
        text = text.replace(old_loop.replace('\n', '\r\n'), new_loop).replace(old_loop, new_loop)
    if name == 'SnapWeldCtors.cpp':
        prefix = (
            '#define IJointOwner IJointOwnerDonor\n'
            '#define Edge EdgeDonor\n'
            '#define EdgeState EdgeStateDonor\n'
            '#define UNDEFINED UNDEFINED_DONOR\n'
            '#define STEPPING STEPPING_DONOR\n'
            '#define SLEEPING SLEEPING_DONOR\n'
            '#define TOUCHING TOUCHING_DONOR\n'
            '#define TOUCHING_SLEEPING TOUCHING_SLEEPING_DONOR\n'
            '#define Joint JointDonor\n'
            '#define RigidJoint RigidJointDonor\n'
            '#include "v8world/Joint.h"\n'
            '#include "v8world/RigidJoint.h"\n'
            '#undef RigidJoint\n'
            '#undef Edge\n'
            '#undef EdgeState\n'
            '#undef UNDEFINED\n'
            '#undef STEPPING\n'
            '#undef SLEEPING\n'
            '#undef TOUCHING\n'
            '#undef TOUCHING_SLEEPING\n'
            '#undef Joint\n'
            '#define NATIVE_IPIPELINED2008_DONOR\n'
            '#include "v8world/Joints2008.h"\n'
        )
        text = text.replace('#include "v8world/SnapJoint.h"\n', '').replace('#include "v8world/WeldJoint.h"\n', '')
        text = text.replace('#include "v8world/SnapJoint.h"\r\n', '').replace('#include "v8world/WeldJoint.h"\r\n', '')
        text = text.replace('#include "v8datamodel/JointInstance.h"', prefix + '#include "v8datamodel/JointInstance.h"')
    if name == 'Kernel2008.cpp':
        text = text.replace('#include "v8kernel/KernelData.h"', '#define NATIVE_PRIMITIVE_NATIVE_BODY\n#include "v8kernel/Connector2008.h"\n#include "v8kernel/KernelData2008.h"')
    if name == 'WorkspaceStep005a2580.cpp':
        text = text.replace('/I{headers}/_scratch_wsstep', '/I{headers}/engine-world').replace('/I{headers}/variants/wsstep', '/I{headers}/engine-world')
        text = text.replace('world->step(timeInterval, n, GameSettings::singleton().funnyPhysics)', 'world->step(timeInterval)')
    if name == 'AppUnit5E4PrimitiveParts.cpp':
        text = text.replace('// native-flags:', '// native-flags: /I{headers}/variants/part-embedded /I{headers}/engine-world')
    if name == 'AppUnit5E4Primitive.cpp':
        text = text.replace(
            'if (touch->getOwner()->reportTouches() && (clumpIsMoving(clumpTouch) || clumpIsMoving(clumpOTouch)))',
            'if (touch->getOwner() && clumpTouch && clumpOTouch && touch->getOwner()->reportTouches() && (clumpIsMoving(clumpTouch) || clumpIsMoving(clumpOTouch)))'
        )
    if name == 'SleepStage2008.cpp':
        text = text.replace(
            '\t\t\t\tEdge* edge = edges[i];\n\t\t\t\tif (edgeIsAwake(edge))',
            '\t\t\t\tEdge* edge = edges[i];\n\t\t\t\tif (!edge || !edge->inPipeline()) continue;\n\t\t\t\tif (edgeIsAwake(edge))'
        ).replace(
            '\t\t\t\t\t\tAssembly* other = a->otherAssembly(edge);',
            '\t\t\t\t\t\tAssembly* other = a->otherAssembly(edge);\n\t\t\t\t\t\tif (!other) continue;'
        ).replace(
            'void SleepStage::wakeEvent(Assembly* a)\n\t{',
            'void SleepStage::wakeEvent(Assembly* a)\n\t{\n\t\tif (!a) return;'
        ).replace(
            'void SleepStage::recursiveWakeEvent(Assembly* a)\n\t{',
            'void SleepStage::recursiveWakeEvent(Assembly* a)\n\t{\n\t\tif (!a) return;'
        )
    if name == 'AppUnit5E8_2008World.cpp':
        text = 'namespace RBX { class Edge; void removeEdgeFromPrimitives(Edge* e); }\n' + text.replace(
            '\t\tjointStage->onEdgeRemoving(c);\n\t\tdelete c;',
            '\t\tjointStage->onEdgeRemoving(c);\n\t\tif (c) removeEdgeFromPrimitives(c);\n\t\tdelete c;'
        )
    if name == 'ScriptContextRecovery_005affa0.cpp':
        text = '#include <cstdio>\nextern "C" int emmalloc_validate_memory_regions(void);\n' + text.replace(
            'openState();',
            'std::fprintf(stderr, "[startScript] %s heap=%d\\n", script->getName().c_str(), emmalloc_validate_memory_regions()); openState();'
        )
    if name == 'YieldingThreadsResume2008.cpp':
        text = '#include <cstdio>\nextern "C" int emmalloc_validate_memory_regions(void);\n' + text.replace(
            'RobloxExtraSpace::get(L)->yieldCaptured = true;',
            'std::fprintf(stderr, "[qw] before yieldCap L=%p heap=%d\\n", (void*)L, emmalloc_validate_memory_regions()); RobloxExtraSpace::get(L)->yieldCaptured = true; std::fprintf(stderr, "[qw] after yieldCap heap=%d\\n", emmalloc_validate_memory_regions());'
        ).replace(
            'waitingThreads.push_back(WaitingThread(L, delay));',
            'waitingThreads.push_back(WaitingThread(L, delay)); std::fprintf(stderr, "[qw] after push_back heap=%d\\n", emmalloc_validate_memory_regions());'
        )
    if name == 'Lighting2008.cpp':
        lines = text.splitlines(keepends=True)
        removed = [line for line in lines if line.startswith('template class std::_String_const_iterator')
                   or 'std::_String_const_iterator<' in line]
        if len(removed) < 2:
            raise SystemExit(name + ' MSVC string iterator instantiations changed; review browser source patch')
        text = ''.join(line for line in lines if line not in removed)
    if name == 'SimJob2008.cpp':
        lines = text.splitlines(keepends=True)
        removed = [line for line in lines if line.startswith('template class std::_Container_base_aux_alloc_real')]
        if len(removed) != 1:
            raise SystemExit(name + ' MSVC allocator instantiation changed; review browser source patch')
        text = ''.join(line for line in lines if line not in removed)
    if name == 'ReplicatorBases.cpp':
        lines = text.splitlines(keepends=True)
        removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
        if len(removed) < 2:
            raise SystemExit(name + ' MSVC STL instantiations changed; review browser source patch')
        text = ''.join(line for line in lines if line not in removed)
    if name == 'NetworkPhysicsSenders2008.cpp':
        lines = text.splitlines(keepends=True)
        removed = [line for line in lines if line.startswith('template class std::') and 'std::_' in line]
        if not removed:
            raise SystemExit(name + ' MSVC STL instantiations changed; review browser source patch')
        text = ''.join(line for line in lines if line not in removed)
    if 'fn_00540e20' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_00540e20\()', r'int\1', text)
    if 'fn_004125d0' in text:
        text = re.sub(r'(fn_004125d0\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_004125d0\(([^,\n()]+),\s*0\)', r'fn_004125d0(\1)', text)
    if name == 'AutoRecover_00541c70.cpp':
        old_decl = 'extern "C" void __fastcall fn_0054e320(TreeOut* self, int unusedEdx, void* arg1);'
        old = 'fn_0054e320(out, 0, fn_00543580(self, 0, self, key));'
        if text.count(old_decl) != 1 or text.count(old) != 1:
            raise SystemExit(name + ' tree iterator construction changed; review browser ABI patch')
        text = text.replace(old_decl, old_decl.replace('void* arg1);', 'void* arg1, void* tree);'))
        text = text.replace(old, 'fn_0054e320(out, 0, fn_00543580(self, 0, self, key), self);')
    if 'fn_0054e320' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_0054e320\()', r'void*\1', text)
        text = re.sub(r'(fn_0054e320\([^,\n]+),\s*int unusedEdx,', r'\1,', text)
        text = re.sub(r'fn_0054e320\(([^,\n]+),\s*0,\s*', r'fn_0054e320(\1, ', text)
    if 'fn_00596470' in text:
        text = re.sub(r'(fn_00596470\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_00596470\(([^,\n()]+),\s*0\)', r'fn_00596470(\1)', text)
    if 'fn_00481520' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_00481520\()', r'void*\1', text)
    if 'fn_00502a70' in text:
        text = re.sub(r'\bint(\s+__fastcall fn_00502a70\()', r'void\1', text)
        text = re.sub(r'(fn_00502a70\([^,\n]+),\s*int(?:\s+\w+)?\)', r'\1)', text)
        text = re.sub(r'fn_00502a70\(([^;\n]*?),\s*0\)', r'fn_00502a70(\1)', text)
    if 'fn_00555350' in text:
        text = re.sub(r'(fn_00555350\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_00555350\(([^,\n()]+),\s*0\)', r'fn_00555350(\1)', text)
    if 'extern "C" void fn_00568d40();' in text:
        offset = re.search(r'sub ecx,\s*0x([0-9a-fA-F]+).*?jmp 0x0*568d40', text, re.S)
        wrapper_name = 'fn_' + Path(name).stem.removeprefix('AutoRecover_')
        wrapper = re.search(r'extern "C" void(?: __cdecl)? (' + wrapper_name + r')\(\)', text)
        if not offset or not wrapper:
            raise SystemExit(name + ' adjustor thunk evidence changed; review browser ABI patch')
        text = text.replace('extern "C" void fn_00568d40();',
                            'extern "C" int __fastcall fn_00568d40(void* self);')
        text = text.replace(wrapper.group(0),
                            'extern "C" int __cdecl ' + wrapper.group(1) + '(void* self)')
        text = re.sub(r'fn_00568d40\(\);',
                      'return fn_00568d40((char*)self - 0x' + offset.group(1) + ');', text)
    if name == 'AutoRecover_00568e70.cpp':
        old = ('extern "C" void fn_00568d40();\n\n'
               'extern "C" void fn_00568e70()\n{\n'
               '    fn_00568d40();\n}')
        new = ('extern "C" int __fastcall fn_00568d40(void* self);\n\n'
               'extern "C" int fn_00568e70(void* self)\n{\n'
               '    return fn_00568d40((char*)self - 0xa4);\n}')
        if text.count(old) != 1:
            raise SystemExit(name + ' adjustor thunk changed; review browser ABI patch')
        text = text.replace(old, new)
    if 'fn_00568d40' in text:
        text = re.sub(r'\bvoid((?:\s+__(?:fastcall|cdecl))?\s+fn_00568d40\()', r'int\1', text)
        text = re.sub(r'(fn_00568d40\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_00568d40\(([^;\n]*?),\s*0\)', r'fn_00568d40(\1)', text)
    if name == 'AutoRecover_00553380.cpp':
        old = 'extern "C" char* fn_005534c0(EdgeIter* it);'
        if text.count(old) != 1:
            raise SystemExit(name + ' edge iterator helper declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" char* fn_005534c0(EdgeIter* it, int extra);')
        text = text.replace('fn_005534c0(&first)', 'fn_005534c0(&first, 0)').replace(
            'fn_005534c0(&last)', 'fn_005534c0(&last, 0)')
    if 'fn_00446110' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_00446110\()', r'void*\1', text)
    if 'fn_0041ad40' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_0041ad40\()', r'int\1', text)
        text = re.sub(r'(fn_0041ad40\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_0041ad40\(([^,\n()]+),\s*0\)', r'fn_0041ad40(\1)', text)
    if 'fn_004d8320' in text:
        text = re.sub(r'\bint(\s+__fastcall fn_004d8320\()', r'void\1', text)
    if 'fn_004dc6a0' in text:
        text = re.sub(r'(fn_004dc6a0\([^,\n]+),\s*int(?:\s+\w+)?\s*,', r'\1,', text)
        text = re.sub(r'fn_004dc6a0\(([^,\n]+),\s*0,\s*', r'fn_004dc6a0(\1, ', text)
    if 'fn_00541180' in text:
        text = re.sub(r'(fn_00541180\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_00541180\(([^,\n()]+),\s*0\)', r'fn_00541180(\1)', text)
    if 'fn_00409f60' in text:
        text = re.sub(r'(fn_00409f60\([^,\n]+),\s*int unusedEdx\)', r'\1)', text)
        text = re.sub(r'fn_00409f60\(([^,\n()]+),\s*0\)', r'fn_00409f60(\1)', text)
    if 'fn_004d7db0' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_004d7db0\()', r'int\1', text)
    if 'fn_005428f0' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_005428f0\()', r'int\1', text)
        text = re.sub(r'(fn_005428f0\([^,\n]+),\s*int unusedEdx', r'\1', text)
        text = re.sub(r'fn_005428f0\(([^,\n()]+),\s*0\)', r'fn_005428f0(\1)', text)
    if 'fn_0041b0f0' in text:
        text = re.sub(r'\bint(\s+__fastcall fn_0041b0f0\()', r'void\1', text)
    if 'fn_0056c650' in text:
        text = re.sub(r'\bvoid(\s+__fastcall fn_0056c650\()', r'void*\1', text)
    if name == 'AutoRecover_005e1d30.cpp':
        old = 'extern "C" void __fastcall fn_005e1de0(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' return-this thunk changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);')
    if name == 'AutoRecover_005e1d40.cpp':
        old = 'extern "C" void __fastcall fn_005e1de0(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tail-call target changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);')
    if 'fn_00540f50' in text:
        text = re.sub(r'\bint(\s+__fastcall fn_00540f50\()', r'void\1', text)
    if 'fn_00550900' in text:
        text = re.sub(r'\bint(\s+__fastcall fn_00550900\()', r'void\1', text)
        text = text.replace('int(__thiscall*)(void*, NodePtr)',
                            'void(__thiscall*)(void*, NodePtr)')
    if name == 'AutoRecover_00547610.cpp':
        old = 'void* __fastcall fn_00548570(void* self, int edx);'
        call = 'void* mesh = raw ? fn_00548570(raw, 0) : 0;'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' mesh constructor call changed; review browser ABI patch')
        text = text.replace(old, 'void __fastcall fn_00548570(void* self, int edx);').replace(
            call, 'if (raw) fn_00548570(raw, 0);\n    void* mesh = raw;')
    if name == 'AutoRecover_004af270.cpp':
        old = 'extern "C" TreeIter* __fastcall fn_004ae370('
        if text.count(old) != 1:
            raise SystemExit(name + ' tree insert declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_004ae370(')
        for add_left in ('true', 'addLeft'):
            call = 'TreeIter* r = fn_004ae370(self, 0, &where, ' + add_left + ', y, val);'
            if text.count(call) != 1:
                raise SystemExit(name + ' tree insert call changed; review browser ABI patch')
            text = text.replace(call, 'fn_004ae370(self, 0, &where, ' + add_left + ', y, val);')
        text = text.replace('r->node', 'where.node').replace('r->inserted', 'true').replace('r->proxy', 'where.proxy')
    if 'fn_00543610' in text:
        text = re.sub(r'\bint(\s+__fastcall fn_00543610\()', r'void\1', text)
    if 'fn_0056c590' in text:
        text = re.sub(r'(extern "C" )void (__fastcall fn_0056c590\()', r'\1void* \2', text)
    if name == 'AutoRecover_0069fc5a.cpp':
        old_decl = 'extern "C" __declspec(dllimport) int FMOD_Memory_GetStats(void);'
        old_call = 'return FMOD_Memory_GetStats();'
        if text.count(old_decl) != 1 or text.count(old_call) != 1:
            raise SystemExit(name + ' FMOD import thunk changed; review browser ABI patch')
        text = text.replace(old_decl,
                            'extern "C" __declspec(dllimport) int FMOD_Memory_GetStats(int*, int*);')
        text = text.replace(old_call, 'return FMOD_Memory_GetStats(current, maximum);')
        old_sig = 'extern "C" int fn_0069fc5a(void)'
        if text.count(old_sig) != 1:
            raise SystemExit(name + ' FMOD thunk signature changed; review browser ABI patch')
        text = text.replace(old_sig, 'extern "C" int fn_0069fc5a(int* current, int* maximum)')
        return text
    if name == 'AutoRecover_0053f340.cpp':
        old = 'void __fastcall fn_005410b0(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' helper declaration changed; review browser ABI patch')
        return text.replace(old, 'int __fastcall fn_005410b0(void* self, int unusedEdx);')
    vector_hash = {
        'AutoRecover_004e5c70.cpp': (
            'extern "C" unsigned __fastcall fn_005183a0(const float* v, int unusedEdx);',
            'fn_005183a0(v, 0)', 'fn_005183a0(v)'),
        'AutoRecover_004e7630.cpp': (
            'extern "C" unsigned __fastcall fn_005183a0(const void* vec, int unusedEdx);',
            'fn_005183a0(key, 0)', 'fn_005183a0(key)'),
    }.get(name)
    if vector_hash:
        declaration, call, replacement = vector_hash
        if text.count(declaration) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' Vector3 hashCode declaration changed; review browser ABI patch')
        text = text.replace(declaration, declaration.replace(', int unusedEdx', ''))
        text = text.replace(call, replacement)
    if name == 'StaticInitX5.cpp':
        old = 'void sub_005c8b00();'
        if text.count(old) != 1:
            raise SystemExit(name + ' singleton getter declaration changed; review browser ABI patch')
        text = text.replace(old, 'void* sub_005c8b00();')
    if name == 'AutoRecover_004e9890.cpp':
        old = 'extern "C" int __fastcall fn_004e5e10(void* self, int unusedEdx, int newSize);'
        if text.count(old) != 1:
            raise SystemExit(name + ' Table::resize declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int __fastcall', 'void __fastcall'))
    ref_copy = {
        'AutoRecover_00547610.cpp': ('void* __fastcall fn_004f0820(void* self, int edx, void* other);',
                                     'void __fastcall fn_004f0820(void* self, int edx, void* other);'),
        'AutoRecover_00551400.cpp': ('extern "C" void* __fastcall fn_004f0820(void* self, int unusedEdx, void* src);',
                                     'extern "C" void __fastcall fn_004f0820(void* self, int unusedEdx, void* src);'),
        'AutoRecover_005526e0.cpp': ('extern "C" TexturePtr* __fastcall fn_004f0820(TexturePtr* self, int unusedEdx, const TexturePtr* other);',
                                     'extern "C" void __fastcall fn_004f0820(TexturePtr* self, int unusedEdx, const TexturePtr* other);'),
        'AutoRecover_00552720.cpp': ('extern "C" TexPtr* __fastcall fn_004f0820(TexPtr* self, int unusedEdx, const TexPtr* src);',
                                     'extern "C" void __fastcall fn_004f0820(TexPtr* self, int unusedEdx, const TexPtr* src);'),
        'AutoRecover_00548cb0.cpp': ('extern "C" RefPtr* __fastcall fn_004f0820(RefPtr* self, int unusedEdx, const RefPtr* src);',
                                     'extern "C" void __fastcall fn_004f0820(RefPtr* self, int unusedEdx, const RefPtr* src);'),
    }.get(name)
    if ref_copy:
        old, new = ref_copy
        if text.count(old) != 1:
            raise SystemExit(name + ' reference pointer copy constructor changed; review browser ABI patch')
        text = text.replace(old, new)
    iterator_next = {
        'AutoRecover_0053fe10.cpp': ('extern "C" int __fastcall fn_00541160(void* self, int unusedEdx);',
                                     'extern "C" void __fastcall fn_00541160(void* self);',
                                     [('fn_00541160(&cur, 0)', 'fn_00541160(&cur)', 1)]),
        'AutoRecover_00552a60.cpp': ('extern "C" void __fastcall fn_00541160(void* self, int unusedEdx);',
                                     'extern "C" void __fastcall fn_00541160(void* self);',
                                     [('fn_00541160(&it, 0)', 'fn_00541160(&it)', 1),
                                      ('fn_00541160(&it2, 0)', 'fn_00541160(&it2)', 1)]),
        'AutoRecover_00552bb0.cpp': ('extern "C" void __fastcall fn_00541160(void* self, int unusedEdx);',
                                     'extern "C" void __fastcall fn_00541160(void* self);',
                                     [('fn_00541160(cur, 0)', 'fn_00541160(cur)', 1)]),
    }.get(name)
    if iterator_next:
        old, new, calls = iterator_next
        if text.count(old) != 1:
            raise SystemExit(name + ' iterator increment changed; review browser ABI patch')
        text = text.replace(old, new)
        for call, replacement, count in calls:
            if text.count(call) != count:
                raise SystemExit(name + ' iterator increment call changed; review browser ABI patch')
            text = text.replace(call, replacement)
    default_ref = {
        'AutoRecover_0054a9f0.cpp': ('extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);',
                                    'extern "C" void __fastcall fn_004f0810(void* self);',
                                    [('fn_004f0810(p + 0x30, 0)', 'fn_004f0810(p + 0x30)', 1)]),
        'AutoRecover_00551f30.cpp': ('void* __fastcall fn_004f0810(void* self, int unusedEdx);',
                                    'void __fastcall fn_004f0810(void* self);',
                                    [('fn_004f0810(p + 0x28, 0)', 'fn_004f0810(p + 0x28)', 1),
                                     ('fn_004f0810(p + 0x2c, 0)', 'fn_004f0810(p + 0x2c)', 1)]),
        'AutoRecover_00551400.cpp': ('extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);',
                                    'extern "C" void __fastcall fn_004f0810(void* self);',
                                    [('fn_004f0810(self, 0)', 'fn_004f0810(self)', 1)]),
    }.get(name)
    if default_ref:
        old, new, calls = default_ref
        if text.count(old) != 1:
            raise SystemExit(name + ' reference pointer default constructor changed; review browser ABI patch')
        text = text.replace(old, new)
        for call, replacement, count in calls:
            if text.count(call) != count:
                raise SystemExit(name + ' reference pointer default constructor call changed; review browser ABI patch')
            text = text.replace(call, replacement)
    if name == 'AutoRecover_00552160.cpp':
        old = 'int __fastcall fn_005405d0(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' chunk destructor declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int __fastcall', 'void __fastcall'))
    if name == 'AutoRecover_00547f60.cpp':
        old = 'extern "C" int __fastcall fn_00503100(void* self, int unusedEdx, int a1);'
        if text.count(old) != 1:
            raise SystemExit(name + ' G3D Array resize declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int __fastcall', 'void __fastcall'))
    if name == 'AutoRecover_00540560.cpp':
        old = 'extern "C" void __fastcall fn_0054da40(void* self, int unusedEdx, FakeAllocator a);'
        if text.count(old) != 1:
            raise SystemExit(name + ' allocator constructor declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('void __fastcall', 'void* __fastcall'))
    if name == 'AutoRecover_00450860.cpp':
        old = 'extern "C" void fn_0044f3c0();'
        if text.count(old) != 1:
            raise SystemExit(name + ' class index helper declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" unsigned fn_0044f3c0();')
    if name == 'AutoRecover_0045ecc0.cpp':
        old = 'extern "C" void __fastcall fn_0045ebe0(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' stats item base constructor declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('void __fastcall', 'void* __fastcall'))
    if name == 'AutoRecover_0061f050.cpp':
        old = 'extern "C" int fn_00612280(int a1, int a2, int a3);'
        call = 'fn_00612280(state, ((int)&g_00844590), 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' state update call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" int fn_00612280(int a1, int a2);').replace(
            call, 'fn_00612280(state, ((int)&g_00844590));')
    if name == 'AutoRecover_0063c430.cpp':
        old = 'extern "C" void __fastcall fn_0059b970(Local_0063c430* self, int unusedEdx);'
        call = 'fn_0059b970(self, unusedEdx);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' base destructor call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0059b970(Local_0063c430* self);').replace(
            call, 'fn_0059b970(self);')
    if name == 'AutoRecover_005d31b0.cpp':
        old = 'extern "C" int __stdcall fn_005d1fa0(int a1);'
        call = 'fn_005d1fa0(0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' spawn product constructor call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __fastcall fn_005d1fa0(void* self, int complete);').replace(
            call, 'fn_005d1fa0(p->data, 0);')
    if name == 'AutoRecover_004edeb0.cpp':
        old = 'extern "C" void* __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'
        call = 'fn_006a0920(0, 0, 0x8c)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' allocation call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __cdecl fn_006a0920(int size);').replace(
            call, 'fn_006a0920(0x8c)')
    if name == 'AutoRecover_004ee250.cpp':
        old = 'extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'
        call = 'fn_006a0920(0, 0, 0x8c)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' allocation call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" int __cdecl fn_006a0920(int size);').replace(
            call, 'fn_006a0920(0x8c)')
    if name == 'AutoRecover_004ef650.cpp':
        old = 'void* __fastcall fn_006a0920(void* self, int unusedEdx, int a1);'
        call = 'fn_006a0920(0, 0, 0x8c)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' allocation call changed; review browser ABI patch')
        text = text.replace(old, 'void* __cdecl fn_006a0920(int size);').replace(
            call, 'fn_006a0920(0x8c)')
    if name == 'AutoRecover_006798b0.cpp':
        old = 'extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5);'
        call = 'fn_006a0920(4, 0, 0, 0, 0)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' allocation call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" int fn_006a0920(int size);').replace(
            call, 'fn_006a0920(4)')
    if name == 'AutoRecover_00596f90.cpp':
        old = 'extern "C" void __fastcall fn_0049f710(void* self, int unusedEdx);'
        call = 'fn_0049f710(&arg3, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' slot destructor call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0049f710(void* self);').replace(
            call, 'fn_0049f710(&arg3);')
    if name == 'AutoRecover_005965c0.cpp':
        old = 'extern "C" int __fastcall fn_0049f710(void* self);'
        function = ('extern "C" int __fastcall fn_005965c0(void* self)\n{\n'
                    '    return fn_0049f710(static_cast<char*>(self) + 8);\n}')
        if text.count(old) != 1 or text.count(function) != 1:
            raise SystemExit(name + ' slot destructor thunk changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0049f710(void* self);')
        text = text.replace(function, 'extern "C" void __fastcall fn_005965c0(void* self)\n{\n'
                                      '    fn_0049f710(static_cast<char*>(self) + 8);\n}')
    if name == 'AutoRecover_0042b400.cpp':
        old = 'extern "C" void  __cdecl fn_0047d410(void* sp, void* a, void* b);'
        call = 'fn_0047d410(&nameSp, raw, raw);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' empty helper call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void  __cdecl fn_0047d410(void);').replace(
            call, 'fn_0047d410();')
    if name == 'AutoRecover_00552160.cpp':
        old = 'void __fastcall fn_0047d410(void* self, int unusedEdx);'
        call = 'fn_0047d410(p + 0x30, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' empty native thunk call changed; review browser ABI patch')
        text = text.replace(old, 'void __cdecl fn_0047d410(void);').replace(
            call, 'fn_0047d410();')
    if name == 'AutoRecover_00540440.cpp':
        old = 'extern "C" void __fastcall fn_0047d410(void* self, int unusedEdx);'
        call = 'fn_0047d410(p + 0xc, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' empty helper call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __cdecl fn_0047d410(void);').replace(
            call, 'fn_0047d410();')
    if name == 'AutoRecover_007f6450.cpp':
        old = 'extern "C" void __fastcall fn_005da640('
        if text.count(old) != 1:
            raise SystemExit(name + ' property registration constructor changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __fastcall fn_005da640(')
    if name == 'AutoRecover_00540d60.cpp':
        old = 'extern "C" void** __fastcall fn_005508e0(void* self, int unusedEdx);'
        call = 'fn_005508e0(self, 0)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' tree head accessor changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void** __fastcall fn_005508e0(void* self);').replace(
            call, 'fn_005508e0(self)')
    if name == 'AutoRecover_00543100.cpp':
        old = 'extern "C" TreeNode** __fastcall fn_005508e0(void* self, int unusedEdx);'
        call = 'fn_005508e0(self, 0)'
        if text.count(old) != 1 or text.count(call) != 3:
            raise SystemExit(name + ' tree head accessor changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" TreeNode** __fastcall fn_005508e0(void* self);').replace(
            call, 'fn_005508e0(self)')
    if name == 'AutoRecover_00543670.cpp':
        old = 'extern "C" int __fastcall fn_005508e0(void* self, int unusedEdx);'
        call = 'fn_005508e0(self, 0)'
        if text.count(old) != 1 or text.count(call) != 2:
            raise SystemExit(name + ' tree head accessor changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" int __fastcall fn_005508e0(void* self);').replace(
            call, 'fn_005508e0(self)')
    if name == 'AutoRecover_0049ecf0.cpp':
        old = 'extern "C" void fn_0049ec80();'
        if text.count(old) != 1:
            raise SystemExit(name + ' class descriptor declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* fn_0049ec80();')
    if name == 'AutoRecover_0048d0a0.cpp':
        old = 'extern "C" int __fastcall fn_00422c60(void* self);'
        function = 'extern "C" int __fastcall fn_0048d0a0(char* self)\n{\n    return fn_00422c60(self + 4);\n}'
        if text.count(old) != 1 or text.count(function) != 1:
            raise SystemExit(name + ' destructor thunk changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_00422c60(void* self);')
        text = text.replace(function, 'extern "C" void __fastcall fn_0048d0a0(char* self)\n{\n    fn_00422c60(self + 4);\n}')
    if name == 'AutoRecover_00449060.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(void* self, int unusedEdx, const void* descriptor);'
        call = 'fn_0040db00(self, 0, (const void*)0x96d480);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(void* self, const void* descriptor);').replace(
            call, 'fn_0040db00(self, (const void*)0x96d480);')
    if name == 'AutoRecover_004490c0.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(ClampedFloatObject* self, int unusedEdx, const void* desc);'
        call = 'fn_0040db00(self, 0, g_desc_0096d49c);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(ClampedFloatObject* self, const void* desc);').replace(
            call, 'fn_0040db00(self, g_desc_0096d49c);')
    if name == 'AutoRecover_0049d450.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(Fn0049d450Self* self, int unusedEdx, void* arg);'
        call = 'fn_0040db00(self, unusedEdx, reinterpret_cast<void*>(0x97029c));'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(Fn0049d450Self* self, void* arg);').replace(
            call, 'fn_0040db00(self, reinterpret_cast<void*>(0x97029c));')
    if name == 'AutoRecover_0049d480.cpp':
        old = 'void __fastcall fn_0040db00(void* self, int unusedEdx, const void* desc);'
        call = 'fn_0040db00(self, unusedEdx, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'void __fastcall fn_0040db00(void* self, const void* desc);').replace(
            call, 'fn_0040db00(self, 0);')
    if name == 'AutoRecover_00598710.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(Local_00598710* self, int unusedEdx, const void* property);'
        call = 'fn_0040db00(self, unusedEdx, (const void*)(unsigned)g_00975f68);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(Local_00598710* self, const void* property);').replace(
            call, 'fn_0040db00(self, (const void*)(unsigned)g_00975f68);')
    if name == 'AutoRecover_005571b0.cpp':
        old = 'extern "C" void* __fastcall fn_0056b620(void* descriptor, int unusedEdx, const void* source);'
        call = 'fn_0056b620((void*)0x973bb8, 0, self + 0x14)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' signal lookup call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __fastcall fn_0056b620(void* descriptor, const void* source);').replace(
            call, 'fn_0056b620((void*)0x973bb8, self + 0x14)')
    if name == 'AutoRecover_004db130.cpp':
        old = 'void __fastcall fn_00563090(void* mutex, int unusedEdx);'
        call = 'fn_00563090(m, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' mutex adapter declaration changed; review browser ABI patch')
        text = text.replace(old, 'void __cdecl fn_00563090(void* mutex);').replace(
            call, 'fn_00563090(m);')
    if name == 'AutoRecover_004edb20.cpp':
        old = 'int __fastcall fn_00563090(void* mutex, int unusedEdx);'
        call = 'fn_00563090(r->mutex, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' mutex adapter declaration changed; review browser ABI patch')
        text = text.replace(old, 'void __cdecl fn_00563090(void* mutex);').replace(
            call, 'fn_00563090(r->mutex);')
    if name == 'AutoRecover_004ee030.cpp':
        old = 'extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);'
        call = 'fn_00563090(r->mutex, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' mutex adapter declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __cdecl fn_00563090(void* self);').replace(
            call, 'fn_00563090(r->mutex);')
    if name == 'AutoRecover_0054b520.cpp':
        old = 'int       __fastcall fn_0054cd10(void* self, int unusedEdx, NodePtr n);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tree rotation declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int       __fastcall', 'void      __fastcall'))
        old = 'int       __fastcall fn_0054cee0(void* self, int unusedEdx, NodePtr n);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tree rotation declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int       __fastcall', 'void      __fastcall'))
    if name == 'AutoRecover_005500a0.cpp':
        old = 'int       __fastcall fn_0054f900(void* self, int unusedEdx, NodePtr n);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tree node operation declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int       __fastcall', 'void      __fastcall'))
    quat_ctor = {
        'AutoRecover_00540630.cpp': ('extern "C" void* __fastcall fn_005426f0(void* out, int unusedEdx, void* radian, void* axis);',
                                     'extern "C" void __fastcall fn_005426f0(void* out, int unusedEdx, void* radian, void* axis);'),
        'AutoRecover_00541360.cpp': ('extern "C" OgreQuaternion* __fastcall fn_005426f0(OgreQuaternion* self, int unusedEdx,',
                                     'extern "C" void __fastcall fn_005426f0(OgreQuaternion* self, int unusedEdx,'),
    }.get(name)
    if quat_ctor:
        old, new = quat_ctor
        if text.count(old) != 1:
            raise SystemExit(name + ' quaternion constructor declaration changed; review browser ABI patch')
        text = text.replace(old, new)
    if name == 'AutoRecover_00540eb0.cpp':
        old = 'extern "C" void __fastcall fn_00542660(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tree iterator increment declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('void __fastcall', 'void* __fastcall'))
    if name == 'AutoRecover_00544780.cpp':
        old = 'int       __fastcall fn_00542660(TreeIter* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tree iterator increment declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int       __fastcall', 'TreeIter* __fastcall'))
        old = 'NodePtr*  __fastcall fn_005508e0(void* self, int unusedEdx);'
        if text.count(old) != 1:
            raise SystemExit(name + ' tree head accessor changed; review browser ABI patch')
        text = text.replace(old, 'NodePtr*  __fastcall fn_005508e0(void* self);')
        old = 'int       __fastcall fn_00544fc0(void* self, int unusedEdx, NodePtr n);'
        cast = '((int(__thiscall*)(void*, NodePtr))fn_00544fc0)'
        if text.count(old) != 1 or text.count(cast) != 3:
            raise SystemExit(name + ' tree rotation declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int       __fastcall', 'void      __fastcall'))
        text = text.replace(cast, '((void(__thiscall*)(void*, NodePtr))fn_00544fc0)')
        old = 'int       __fastcall fn_00545130(void* self, int unusedEdx, NodePtr n);'
        cast = '((int(__thiscall*)(void*, NodePtr))fn_00545130)'
        if text.count(old) != 1 or text.count(cast) != 3:
            raise SystemExit(name + ' tree rotation declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('int       __fastcall', 'void      __fastcall'))
        text = text.replace(cast, '((void(__thiscall*)(void*, NodePtr))fn_00545130)')
    signal_call = {
        'AutoRecover_005e2030.cpp': ('void __fastcall fn_005e1f00(void* sig, int unusedEdx, bool* arg, int extra);',
                                    'void __fastcall fn_005e1f00(void* sig, bool* arg, int extra);',
                                    'fn_005e1f00((char*)sig + 0x10, 0, &flag, 0);',
                                    'fn_005e1f00((char*)sig + 0x10, &flag, 0);'),
        'AutoRecover_005e2420.cpp': ('void __fastcall fn_005e1f00(void* self, int unusedEdx, const float* value, int flags);',
                                    'void __fastcall fn_005e1f00(void* self, const float* value, int flags);',
                                    'fn_005e1f00((char*)entry + 0x10, 0, &v, 0);',
                                    'fn_005e1f00((char*)entry + 0x10, &v, 0);'),
        'AutoRecover_005e22c0.cpp': ('void __fastcall fn_005e1f00(void* signal, int unusedEdx, void* retBuf, bool arg);',
                                    'void __fastcall fn_005e1f00(void* signal, void* retBuf, bool arg);',
                                    'fn_005e1f00((char*)inst + 0x10, 0, &retBuf, false);',
                                    'fn_005e1f00((char*)inst + 0x10, &retBuf, false);'),
    }.get(name)
    if signal_call:
        old, new, call, replacement = signal_call
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' signal call ABI changed; review browser ABI patch')
        text = text.replace(old, new).replace(call, replacement)
    if name == 'AutoRecover_005e2030.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(Self* self, int unusedEdx, void* propertyDescriptor);'
        call = 'fn_0040db00(self, 0, g_0097aa58);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(Self* self, void* propertyDescriptor);').replace(
            call, 'fn_0040db00(self, g_0097aa58);')
        old = 'extern "C" void* __fastcall fn_0056b620(void* sigDesc, int unusedEdx, SignalSource* signalSource);'
        call = 'fn_0056b620(g_0097a88c, 0, src)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' signal lookup call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __fastcall fn_0056b620(void* sigDesc, SignalSource* signalSource);').replace(
            call, 'fn_0056b620(g_0097a88c, src)')
    if name == 'AutoRecover_005e2420.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(Local_005e2420_Instance* self, int unusedEdx, void* descriptor);'
        call = 'fn_0040db00(self, 0, (void*)(unsigned)g_0097a980);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(Local_005e2420_Instance* self, void* descriptor);').replace(
            call, 'fn_0040db00(self, (void*)(unsigned)g_0097a980);')
        old = 'extern "C" void* __fastcall fn_0056b620(void* self, int unusedEdx, void* source);'
        call = 'fn_0056b620((void*)(unsigned)g_0097a88c, 0, self->padding + 0x14)'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' signal lookup call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __fastcall fn_0056b620(void* self, void* source);').replace(
            call, 'fn_0056b620((void*)(unsigned)g_0097a88c, self->padding + 0x14)')
    if name == 'AutoRecover_0062b5c0.cpp':
        old = 'extern "C" void __fastcall fn_0040db00(Explosion* self, int unusedEdx, const void* property);'
        call = 'fn_0040db00(self, unusedEdx, &g_0097bfd4);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' property change signal call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __fastcall fn_0040db00(Explosion* self, const void* property);').replace(
            call, 'fn_0040db00(self, &g_0097bfd4);')
    if name == 'AutoRecover_00667ec0.cpp':
        old = 'extern "C" void __cdecl fn_005e1f00();'
        if text.count(old) != 1:
            raise SystemExit(name + ' signal function pointer declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __cdecl fn_005e1f00(void*, char*, int);')
        old = 'extern "C" void __cdecl fn_0056b620();'
        if text.count(old) != 1:
            raise SystemExit(name + ' signal lookup function pointer declaration changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void* __cdecl fn_0056b620(void*, void*);')
    if name == 'AutoRecover_004fd960.cpp':
        old = 'const V2* __fastcall fn_005185d0(const V3* self, int unusedEdx);'
        call = 'const V2* o = fn_005185d0(&uvw, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' Vector2 hidden-return call changed; review browser ABI patch')
        text = text.replace(old, 'const V2* __fastcall fn_005185d0(const V3* self, int unusedEdx, V2* ret);')
        text = text.replace(call, 'V2 oBuf;\n    const V2* o = fn_005185d0(&uvw, 0, &oBuf);')
        old = 'void __fastcall fn_004dd2e0(void* self, int unusedEdx, int prim);'
        if text.count(old) != 1:
            raise SystemExit(name + ' placement constructor declaration changed; review browser ABI patch')
        text = text.replace(old, old.replace('void __fastcall', 'void* __fastcall'))
    getter = {
        'AutoRecover_0053f580.cpp': ('extern "C" int __fastcall fn_0071f210(int self, int unusedEdx, void* out);',
                                    'extern "C" int __fastcall fn_0071f210(int self);',
                                    'fn_0071f210(arg, 0, ptr)', 'fn_0071f210(arg)'),
        'AutoRecover_0053fe10.cpp': ('extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);',
                                    'extern "C" int __fastcall fn_0071f210(void* self);',
                                    'fn_0071f210(item, 0)', 'fn_0071f210(item)'),
        'AutoRecover_00547440.cpp': ('extern "C" void** __fastcall fn_0071f210(void* self, int unusedEdx);',
                                    'extern "C" void** __fastcall fn_0071f210(void* self);',
                                    [('fn_0071f210(elem, 0)', 'fn_0071f210(elem)', 2),
                                     ('fn_0071f210(ref1, 0)', 'fn_0071f210(ref1)', 1),
                                     ('fn_0071f210(ref2, 0)', 'fn_0071f210(ref2)', 1)]),
        'AutoRecover_00551f30.cpp': ('void* __fastcall fn_0071f210(void* self, int unusedEdx);',
                                    'void* __fastcall fn_0071f210(void* self);',
                                    [('fn_0071f210(arg1, 0)', 'fn_0071f210(arg1)', 4),
                                     ('fn_0071f210(p + 0x28, 0)', 'fn_0071f210(p + 0x28)', 1)]),
        'AutoRecover_00552830.cpp': ('extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);',
                                    'extern "C" int __fastcall fn_0071f210(void* self);',
                                    [('fn_0071f210(arg2, 0)', 'fn_0071f210(arg2)', 1)]),
    }.get(name)
    if getter:
        if name in ('AutoRecover_00547440.cpp', 'AutoRecover_00551f30.cpp', 'AutoRecover_00552830.cpp'):
            old, new, calls = getter
            if text.count(old) != 1:
                raise SystemExit(name + ' 0071f210 getter declaration changed; review browser ABI patch')
            text = text.replace(old, new)
            for call, replacement, count in calls:
                if text.count(call) != count:
                    raise SystemExit(name + ' 0071f210 getter call changed; review browser ABI patch')
                text = text.replace(call, replacement)
            return text
        old, new, call, replacement = getter
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' 0071f210 getter call changed; review browser ABI patch')
        text = text.replace(old, new).replace(call, replacement)
    if name == 'AutoRecover_00588240.cpp':
        old = 'extern "C" void __fastcall fn_005b7250(void* self, int unusedEdx);'
        call = 'fn_005b7250(&it, 0);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' tree iterator increment changed; review browser ABI patch')
        text = text.replace(old, old.replace(', int unusedEdx', '')).replace(
            call, 'fn_005b7250(&it);')
    allocator_ctor = {
        'AutoRecover_00540a80.cpp': ('extern "C" void* __fastcall fn_0054e310(void* self, int unusedEdx);',
                                     'extern "C" void __fastcall fn_0054e310(void* self, int unusedEdx);',
                                     [('void* allocRef = fn_0054e310(&allocObj, 0);',
                                       'fn_0054e310(&allocObj, 0);\n    void* allocRef = &allocObj;', 1)]),
        'AutoRecover_00552f10.cpp': ('extern "C" int __fastcall fn_0054e310(void* self, int unusedEdx);',
                                     'extern "C" void __fastcall fn_0054e310(void* self, int unusedEdx);',
                                     [('fn_0054e310(self, 0)', 'fn_0054e310(self, 0)', 1)]),
    }.get(name)
    if allocator_ctor:
        old, new, calls = allocator_ctor
        if text.count(old) != 1:
            raise SystemExit(name + ' allocator constructor declaration changed; review browser ABI patch')
        text = text.replace(old, new)
        for call, replacement, count in calls:
            if text.count(call) != count:
                raise SystemExit(name + ' allocator constructor call changed; review browser ABI patch')
            text = text.replace(call, replacement)
    if name == 'AutoRecover_0048e170.cpp':
        old_get_data = 'extern "C" SharedPtrPair* __fastcall fn_004915b0(SlotType* self, int unusedEdx, SharedPtrPair* ret);'
        if text.count(old_get_data) != 1:
            raise SystemExit(name + ' shared_ptr hidden-return declaration changed; review browser ABI patch')
        text = text.replace(old_get_data, old_get_data.replace('SharedPtrPair* __fastcall', 'void __fastcall'))
        head = ('extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, '
                'ConnectionRet* ret,')
        tail = 'void* groupArg, StoredGroup* group);'
        call = 'fn_0056a900(self->impl, 0, ret, &in_slot, &group);'
        if text.count(head) != 1 or text.count(tail) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' Boost connect_slot call changed; review browser ABI patch')
        new_tail = ('void* slot, StoredGroup* group, void* dataPx, '
                    'void* dataPn, int at);')
        text = text.replace(tail, new_tail).replace(
            call, 'fn_0056a900(self->impl, 0, ret, &slotFunction, &group, data.px, data.pn, at);')
    if name == 'AutoRecover_004d81c0.cpp':
        old_get_data = 'extern "C" void __fastcall fn_004915b0(SlotBase* self, int unusedEdx, void* outSharedPtr, void* a);'
        old_get_call = 'fn_004915b0(slot, 0, &sharedData, &sharedData);'
        if text.count(old_get_data) != 1 or text.count(old_get_call) != 1:
            raise SystemExit(name + ' shared_ptr getter call changed; review browser ABI patch')
        text = text.replace(old_get_data,
                            'extern "C" void __fastcall fn_004915b0(SlotBase* self, int unusedEdx, void* outSharedPtr);')
        text = text.replace(old_get_call, 'fn_004915b0(slot, 0, &sharedData);')
        old = ('extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, '
               'void* ret, void* slotData, void* any);')
        call = 'fn_0056a900(self->signal, 0, ret, sharedData.a, &sc);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' Boost group connect_slot call changed; review browser ABI patch')
        new = ('extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, '
               'void* ret, void* slotAny, void* name, void* dataPx, void* dataPn, int at);')
        text = text.replace(old, new).replace(
            call, 'fn_0056a900(self->signal, 0, ret, any, &sc, sharedData.a, '
                              'sharedData.b, (int)unused4);')
        old = 'extern "C" void __cdecl fn_0047d410(SharedCount* a, int* b, int* c);'
        call = 'fn_0047d410(&tmp, p, p);'
        if text.count(old) != 1 or text.count(call) != 1:
            raise SystemExit(name + ' empty native thunk call changed; review browser ABI patch')
        text = text.replace(old, 'extern "C" void __cdecl fn_0047d410(void);').replace(
            call, 'fn_0047d410();')
    tree_iterator = {
        'AutoRecover_00540b10.cpp': (
            'extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);',
            [('fn_0054bf70(&iter, 0)', 'fn_0054bf70(&iter)', 1)]),
        'AutoRecover_00542e10.cpp': (
            'extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);',
            [('fn_0054bf70(it, 0)', 'fn_0054bf70(it)', 1)]),
        'AutoRecover_00540830.cpp': (
            'extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);',
            [('fn_0054bf70(&it, 0)', 'fn_0054bf70(&it)', 1)]),
        'AutoRecover_00543670.cpp': (
            'extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);',
            [('fn_0054bf70(&where, 0)', 'fn_0054bf70(&where)', 3)]),
        'AutoRecover_00549050.cpp': (
            'extern "C" int  __fastcall fn_0054bf70(void* self, int unusedEdx);',
            [('fn_0054bf70(&facing, 0)', 'fn_0054bf70(&facing)', 1),
             ('fn_0054bf70(edges, 0)', 'fn_0054bf70(edges)', 1)]),
        'AutoRecover_00551400.cpp': (
            'extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);',
            [('fn_0054bf70(arg1, 0)', 'fn_0054bf70(arg1)', 1)]),
        'AutoRecover_00544780.cpp': (
            'NodePtr   __fastcall fn_0054bf70(TreeIter* self, int unusedEdx);',
            [('fn_0054bf70(WHERE, 0)', 'fn_0054bf70(WHERE)', 3)]),
    }.get(name)
    if tree_iterator:
        declaration, calls = tree_iterator
        if text.count(declaration) != 1:
            raise SystemExit(name + ' tree iterator declaration changed; review browser ABI patch')
        text = text.replace(declaration,
                            declaration.replace(', int unusedEdx', '').replace('  __fastcall', ' __fastcall'))
        for call, replacement, count in calls:
            if text.count(call) != count:
                raise SystemExit(name + ' tree iterator call changed; review browser ABI patch')
            text = text.replace(call, replacement)
    if 'fn_00563090' in text:
        text = re.sub(
            r'(?m)^(\s*(?:extern "C"\s+)?)(?:int|void)\s+__(?:fastcall|cdecl)\s+fn_00563090\(([^,\n]+),\s*int unusedEdx\);',
            r'\1void __fastcall fn_00563090(\2);', text)
        text = re.sub(r'fn_00563090\(([^,\n()]+),\s*0\)', r'fn_00563090(\1)', text)
    if 'fn_005630e0' in text:
        text = re.sub(
            r'(?m)^(\s*(?:extern "C"\s+)?)(?:int|void)\s+__(?:fastcall|cdecl)\s+fn_005630e0\(([^,\n]+),\s*int unusedEdx\);',
            r'\1void __fastcall fn_005630e0(\2);', text)
        text = re.sub(r'fn_005630e0\(([^,\n()]+),\s*0\)', r'fn_005630e0(\1)', text)
    if name == 'ClumpStage2008.cpp':
        text = text.replace('onEdgeRemoving(freeJoint);', 'if (freeJoint) onEdgeRemoving(freeJoint);')
        text = text.replace('onEdgeRemoving(anchorJoint);', 'if (anchorJoint) onEdgeRemoving(anchorJoint);')
        text += '\nextern "C" void _ZN3RBX10ClumpStage25onPrimitiveRemovingAnchorEPNS_9PrimitiveE(RBX::ClumpStage* self, RBX::Primitive* p) { self->onPrimitiveRemovedAnchor(p); }\n'
    if name == 'ClumpStageRecovery_0064cf10.cpp':
        text = text.replace('if (e->getEdgeType() == Edge::JOINT)', 'if (!e) return;\n\t\tif (e->getEdgeType() == Edge::JOINT)')
    if name in ('RenderSceneNew2008.cpp', 'RenderSceneBase2008.cpp', 'AdornRbxGfx.cpp',
                'AdornRbxGfxCtor.cpp', 'AdornRbxGfx2d.cpp', 'AdornRbxGfx3.cpp', 'AdornRbxGfxShapes.cpp',
                'MegaTextureProxyResolve2008.cpp', 'RenderMaterialNew.cpp', 'TextureProxyResolve2008.cpp',
                'ViewNewMaterialFactorySurfaces.cpp', 'ViewNewFileMesh.cpp', 'ViewNewPartMaterial.cpp',
                'ViewNewSurfaceMaterial2008.cpp', 'ViewRbxGfxLighting2008.cpp', 'ViewRbxGfxSkybox2008.cpp',
                'AppUnit550AggregateChunk.cpp', 'RenderBaseMeshAccessors.cpp', 'ViewNewPartMesh2008.cpp',
                'ViewNewPartUpdateMesh.cpp', 'V2_bevelPlain.cpp', 'RenderBaseMeshLevelLifetime2008.cpp'):
        text = '#include <stdexcept>\n#include <cstdio>\n' + text
        if name == 'ViewNewPartMesh2008.cpp':
            text = 'namespace RBX { namespace ViewNew { struct RenderSurfaceTypes; } }\nunsigned int hashCode(const RBX::ViewNew::RenderSurfaceTypes&);\n' + text
        if name == 'V2_bevelPlain.cpp':
            text = text.replace('void recoveredMeshFace(', 'static void recoveredMeshFace(')
            text = text.replace('rand()*(0.1f/32767)', '(rand()&32767)*(0.1f/32767)')
            text = text.replace('rand()*(1.0f/32767)', '(rand()&32767)*(1.0f/32767)')
            text = text.replace('extern bool buildingShadowMesh;\nextern const G3D::Vector2 flatTextureOrigin;', 'namespace RBX { namespace ViewNew { extern float currentBevel; } namespace RenderBase { struct Mesh { static unsigned int allocVertex(const G3D::Vector3&, const G3D::Vector3&, const G3D::Vector2&, bool); static unsigned int allocVertex(unsigned int, unsigned int); const G3D::Vector3& getVertex(int) const; const G3D::Vector3& getNormal(int) const; }; } }\nbool buildingShadowMesh = false;\nconst G3D::Vector2 flatTextureOrigin(0.015625f, 0.005f);')
            text = text.replace('extern float meshBevel;\nextern Array<Vector3> meshPositions;\nextern Array<Vector3> meshNormals;', '#define meshBevel (::RBX::ViewNew::currentBevel)')
            text = text.replace('meshPositions[face[i]],(&meshPositions)[1][face[i]]', 'reinterpret_cast<const ::RBX::RenderBase::Mesh*>(this)->getVertex((int)face[i]),reinterpret_cast<const ::RBX::RenderBase::Mesh*>(this)->getNormal((int)face[i])')
            text = re.sub(r'(?:RBX::Render::)?Mesh::allocVertex\(', '::RBX::RenderBase::Mesh::allocVertex(', text)
            text = text.replace('Level2008(RenderDevice::Primitive);\n    virtual ~Level2008();', 'Level2008(RenderDevice::Primitive p) : Mesh::Level(p), state(true), slot(-1), count(0) {}\n    virtual ~Level2008() { indexArray.clear(); }')
            text = text.replace('if(!(meshBevel>0)) goto done;', 'if(meshBevel>0) {')
            text = text.replace(' done:;\n}', ' }\n}\nextern "C" void _ZN3RBX7ViewNew9BrickMesh10buildBevelERKN3G3D7Vector3ENS0_18RenderSurfaceTypesENS_10BrickColorE(void* self, const G3D::Vector3& s, RBX::View::RenderSurfaceTypes st, RBX::BrickColor c) { reinterpret_cast<BrickMeshPlainRecovery*>(self)->populate(s, st, c); }')
        if name == 'ViewNewPartUpdateMesh.cpp':
            text = text.replace('static inline RenderSurfaceType toRenderSurfaceType(SurfaceType surfaceType)', 'static inline unsigned toRenderSurfaceType(int surfaceType)')
            text = text.replace('case 1: return STUDS;\n\t\t\tcase 2: return INLET;\n\t\t\tcase 3: return WELD;\n\t\t\tcase 4: return GLUE;\n\t\t\tdefault: return FLAT;', 'case 1: return 1u;\n\t\t\tcase 2: return 2u;\n\t\t\tcase 3: return 3u;\n\t\t\tcase 4: return 4u;\n\t\t\tdefault: return 0u;')
            text = text.replace(
                'surfaces.setSurfaceType((NormalId)face, toRenderSurfaceType(partInstance->getSurfaces()[(NormalId)face].getSurfaceType()));',
                '{ unsigned st = toRenderSurfaceType((int)partInstance->getSurfaces()[(NormalId)face].getSurfaceType()); surfaces.data = (surfaces.data & ~(7u << (face * 3))) | ((st & 7u) << (face * 3)); }'
            )
            # 004ef930 megatexture branch: a Humanoid limb wearing a Shirt/Pants is built by the seven-argument limb factory 004e54e0
            # (createSpecialBrick, ViewNewBrickCacheRecovery2008.cpp) with the .rdata atlas tables 00941448..00941640
            # (ViewNewCharacterMeshTablesBrowserCompat.cpp), so every face samples its region of the composed 408x408 clothing
            # atlas. The recovered draft names createCharacter / torsoFaces, which no unit defines; a plain BrickMesh::create here
            # gave the limbs 0..1 box UVs over the whole atlas (torso showed the atlas's top-left panel, arms a flat blue).
            text = re.sub(r'if \(usesMegaTexture\(\)\)[\s\S]*?else if \(!specialShape\)', lambda m: CHARACTER_MEGATEX_BRANCH, text)
            # 004ef930 case 5 (4f01d4..4f01f9): the original passes &specialShape->scale (+0x134) to FileMesh::create 00500b90,
            # not the part-size-multiplied local; the recovered draft passes `size`, stretching file meshes by the part size.
            text = text.replace('FileMesh::create(ServiceProvider::create<ContentProvider>(partInstance.get()), size, specialShape->getMeshId())',
                                'FileMesh::create(ServiceProvider::create<ContentProvider>(partInstance.get()), specialShape->getScale(), specialShape->getMeshId())')
        if name in ('ViewRbxGfxSkybox2008.cpp', 'RenderSceneNew2008.cpp'):
            text = text.replace('LDraw2Lua::originalAssetFolder()+"Sky\\\\"', 'std::string("")')
            text = text.replace('LDraw2Lua::originalAssetFolder() + "Sky\\\\" + ', 'std::string("") + ')
        if name == 'ViewNewMaterialFactorySurfaces.cpp':
            text = 'static inline void Sleep(unsigned long) {}\nstatic inline long InterlockedCompareExchange(volatile long* p, long ex, long cmp) { long old = *p; if (old == cmp) *p = ex; return old; }\nstatic inline long InterlockedDecrement(volatile long* p) { return --(*p); }\n' + text
        text = re.sub(r'throw\s+std::exception\(([^)]+)\)', r'throw std::runtime_error(\1)', text)
        text = re.sub(r'(#\s*include\s*[<"][^>"]+[>"])', '\\1\n#undef Status\n#undef None', text)
        text = re.sub(r'template class std::_Tree<[^;]+;\s*\n?', '', text)
    if name in ('OgreVRbxFont.cpp', 'AdornRbxGfxBounds_0066fe30.cpp', 'AdornRbxGfxCylX_006726a0.cpp'):
        text = '#include <cstdio>\n#define _snprintf snprintf\n' + text
        text = re.sub(r'(#\s*include\s*[<"][^>"]+[>"])', '\\1\n#undef Status\n#undef None', text)
    lines = text.splitlines(keepends=True)
    text = ''.join(line for line in lines
                   if not (line.startswith('template class std::') and 'std::_' in line))
    return text


def stage_browser_source(name, source, output_dir):
    source = Path(source)
    staged = Path(output_dir) / name
    staged.parent.mkdir(parents=True, exist_ok=True)
    staged.write_text(patch_browser_source(name, source.read_text()))
    return staged
