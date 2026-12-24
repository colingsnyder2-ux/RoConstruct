import json,sys
W=sys.argv[1]; drop='PropDescriptor_Humanoid_ctor RefPropDescriptor_Instances TextureIdValueGenericConvert ServiceProvider_find CleanStage_edgeHandlers Joints ViewRbxGfx_dtor PropertyGridWriteTrial SecureHtmlAdSyndicator XItemBoolColor3 SubchatC shared_ptrTimerService_dtor G3DTypedProperties WorldServiceFactories _Vector_const_iterator_findDescriptor ChangeHistoryService TextureProxyBase Peer ClassStaticsView Color EnumPropertyDescriptor EnumPropDescriptor SignalMap Bridge_on_newindex Creator_create FactoryProduct_getClassName UserInputBaseLifetime VInstance_ctor last_value_operator BoostSlot_SignalDescImpl_BrickColor BoostSlot_SignalDescImpl_Color3 BoostSlot_SignalDescImpl_Vector3 ValueDouble holderMethods Value_ctor Instance_setName WorkspaceClassName BoostPolymorphicCast FactoryProduct_ctor SignalSlotWrapper Lookup PropGrid_rebuild LuaFunctionAggCreator ViewCommandRouting DxUserInputSpecialMode Z3_SharedPtrDeleterInst CRenderSettingsSingleton EnumDescriptors_CRenderSettings EnumPropDescriptorCRenderSettingsMethods ScriptMouseCommandCtor Network_ctor'.split()
r=json.load(open(W+'/plan6.json')); out=[]
for x in r:
    s=x['from'].split('/')[-1][:-4]
    if s in drop: continue
    if s=='ClassStaticsHumanoid': x['homes']=[['client/app/humanoid/Humanoid.cpp','static-member']]
    out.append(x)
json.dump(out,open(W+'/plan7.json','w')); print(len(out))
