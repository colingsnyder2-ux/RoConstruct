"""themed plan: small units of one kind, grouped with a file that names the kind"""
import json,re,sys,glob
from pathlib import Path
sys.path[:0]=['C:/Users/colin/RoConstruct/work/native-client/layout']; import fold
W=sys.argv[1]; us=[u for u in fold.units() if '/g3d/' not in u and 'raknet' not in u]; st=lambda u:Path(u).stem; size=lambda u:(fold.L/u).stat().st_size
T=[('client/win/ComGuids.cpp',r'(Guids$|IObjectSafety)'),
('Notifier',r'^Notifier_raise|^NMX_Notifier'),
('RefPropDescriptor',r'^RefPropDescriptor'),
('ServiceProvider',r'(ServiceFind|ServiceFinds|ServiceCreate|ServiceProvider|^ServiceCreate|RBX_find|RunServiceCreate|_findPlayers)'),
('ClassNames',r'(ClassNames?$|^NameConstants|nativeRegisterNames|ModelToolNames|compareNames|XmlTagNames)'),
('SmartPointers',r'^(shared_ptr|sp_counted|Boost(Slot|Poly|Signals)|holder|Z3_|SignalSlot|last_value)'),
('StlInstances',r'^(Std(Map|Vector|List)|_Vector|list_|_Tree|R3_Stl|FloatVec|W5_)'),
('EnumDescriptors',r'^(Enum(Desc|Prop)|TypedProp|PropDescriptor|G3DTyped|MemberDesc|Descriptor|BoundFuncDesc|ReflectionDesc|RootDesc|[MN_]*_?genericConvert|.*ValueGenericConvert|.*GenericConvert|.*StringConverter)'),
('FactoryProducts',r'^(FactoryProduct|Creat(or|able)|DescribedCreatable|FactoryDtors|W2_Factory|.*Factory$|.*Factories$|ClassRegistration|RegistrationMode)'),
('SelectionVerbs',r'(SelectionVerb|StandardVerbs|^ToolVerbChecked|VerbFactories|ViewVerbs|ClipboardVerbs)'),
('ControllerCommands',r'ControllerCommand|ControllerActions|ControllerApply'),
('Unidentified',r'(^func_|^fn_|__00|_00[4-9a][0-9a-f]{5}|^AutoRecover|^AddrRange|^S_func|DataGaps|dead_trap)')]
bad={}
for d in glob.glob(W+'/fold*/fail.json'):
    for f,(h,w,r) in json.load(open(d)).items(): bad[f,h]=r
rows=[]; used=set()
for name,pat in T:
    q=[u for u in us if u not in used and st(u) not in ('MaterialFactory','ThreadLogFactory','AggregatingSceneManager') and re.search(pat,st(u)) and size(u)<12000 and u.count('LinkerAliases')==0]
    if len(q)<2: continue
    used|=set(q)
    home=name if name.endswith('.cpp') else max(q,key=size)
    if home not in q and not (fold.L/home).exists(): home=max(q,key=size)
    m=[u for u in q if u!=home and (u,home) not in bad]; rows+=[{'from':u,'class':'','n':0,'homes':[[home,'theme '+name]]} for u in m]; print(name,len(q),'home',home[7:])
json.dump(rows,open(W+'/theme.json','w')); print(len(rows))
