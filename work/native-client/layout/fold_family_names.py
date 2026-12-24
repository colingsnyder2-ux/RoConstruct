import json,os,sys
W,src,dst=sys.argv[1:]; L='rebuild/2008-06/layout/'; veto=('RbxSceneManager.cpp',)
o=[x for x in json.load(open(W+'/%s/ops.json'%src)) if x['into'].split('/')[-1] not in veto]
N={'CRbxDocTemplate_dtor':'CRbxDocTemplate','TwoDManager_render':'TwoDManager','ServiceProviderStaticFind':'ServiceProviderMethods','FilteredSelectionFactory':'FilteredSelection','BoundProp_setValue':'BoundProp','GuidRegistryMutex':'GuidRegistry','ContentIdMap_dtor':'ContentId','BackpackItem_render2d':'BackpackItem','NavKeys_hasASDW':'NavKeys','RenderNew_stringify':'RenderNew','InstanceTreeSignals':'InstanceTree','PhysicsSenderWriteSnapshot':'PhysicsSenderSnapshot','ViewNewPartSurfaceUpdate':'ViewNewSurface','StdUninitFillN_FunctionRequestResult':'StdUninitFillN','XItemBoolColor3':'XItem','ScriptMouseCommandBodies':'ScriptMouseCommandMethods','Instance_setName':'InstanceProperties','AdornRbxGfxBounds':'AdornRbxGfxShapes','ViewNewQuadVolume':'ViewNewVolumes','BoostSlot_SignalDescImpl_Vector3':'BoostSlots','MeshFactory_WedgeMesh_initCache':'MeshFactoryWedge'}
froms={f for x in o for f in x['from']}
for x in list(o):
    d,s=x['into'].rsplit('/',1); s=s[:-4]; t='%s/%s.cpp'%(d,N.get(s,s))
    if s in N and (not os.path.exists(L+t) or t in froms): o.append({'op':'move','from':x['into'],'to':t})
json.dump(o,open(W+'/'+dst,'w')); print(len(o),sum(len(x['from']) for x in o if x['op']=='fold'))
