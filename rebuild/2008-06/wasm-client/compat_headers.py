from pathlib import Path
import re
root=Path(__import__('sys').argv[1])
def change(path,changes):
 p=root/path; s=p.read_text()
 for old,new in changes:
  if old not in s: raise RuntimeError(f'missing {path}: {old[:70]}')
  s=s.replace(old,new)
 p.write_text(s)
change('util/Utilities.h', [('template<typename Class>\n\t\tfriend class Parent;', 'template<typename ParentClass>\n\t\tfriend class Parent;')])
for relative in ('cow-noinline-read/util/Utilities.h',):
 p=root/relative
 if p.exists():
  p.write_text(p.read_text().replace('template<typename Class>\n\t\tfriend class Parent;',
                                     'template<typename ParentClass>\n\t\tfriend class Parent;'))
change('util/Association.h', [('std::vector<Item*>::iterator', 'typename std::vector<Item*>::iterator')])
assembly=root.parents[3]/'tools/rbxgs/Client/App/include/v8world/Assembly.h'
assembly_text=assembly.read_text()
old='enum AssemblyState\n'
if assembly_text.count(old)!=1: raise RuntimeError('AssemblyState definition changed; review browser header patch')
shadow=root/'v8world/Assembly.h'; shadow.parent.mkdir(parents=True,exist_ok=True)
shadow.write_text(assembly_text.replace(old,'enum AssemblyState : int\n'))
change('util/StlExtra.h', [('std::vector<T>::iterator', 'typename std::vector<T>::iterator')])
change('reflection/member.h', [('CollectionType::iterator bound', 'typename CollectionType::iterator bound'),('std::vector<MemberDescriptorContainer*>::iterator iter','typename std::vector<MemberDescriptorContainer*>::iterator iter'),('for (CollectionType::const_iterator iter','for (typename CollectionType::const_iterator iter')])
change('reflection/type.h', [('const type_info&','const std::type_info&')])
file=root/'util/Events.h'; s=file.read_text().replace('std::vector<Listener<Class, Event>*>::iterator iter','typename std::vector<Listener<Class, Event>*>::iterator iter')
for relative in ('variants/famA/util/Events.h', 'variants/nm2/util/Events.h', '_scratch_famA/util/Events.h', '_scratch_nm2/util/Events.h'):
 p=root/relative
 if p.exists():
  variant_text=p.read_text()
  variant_text=re.sub(r'(?<!typename )std::vector<Listener<Class, Event>\s*\*>::iterator',
                      'typename std::vector<Listener<Class, Event>*>::iterator', variant_text)
  start='\t\tvoid raise(Event event, Listener<Class, Event>* listener) const\n\t\t{'
  end=re.compile(r'\n\t\t(?:__declspec\(noinline\) )?void raise\(Event event\) const throw\(\)')
  end_match=end.search(variant_text)
  if variant_text.count(start) != 1 or not end_match:
   raise RuntimeError(f'unexpected listener body in {p}')
  first=variant_text.index(start)
  variant_text=variant_text[:first]+'\t\tvoid raise(Event event, Listener<Class, Event>* listener) const;'+variant_text[end_match.start():]
  p.write_text(variant_text)
start=s.index('\t\tvoid raise(Event event, Listener<Class, Event>* listener) const\n\t\t{'); end=s.index('\n\t\tvoid raise(Event event) const throw()',start)
body=s[start:end]; s=s[:start]+'\t\tvoid raise(Event event, Listener<Class, Event>* listener) const;\n'+s[end:]; file.write_text(s)
body=body.replace('\t\tvoid raise(Event event, Listener<Class, Event>* listener) const','\ttemplate<typename Class, typename Event>\n\tvoid Notifier<Class, Event>::raise(Event event, Listener<Class, Event>* listener) const')
p=root/'util/standardout.h'; s=p.read_text().replace('__time64_t time;', 'time_t time;').replace('_time64(&time);', '::time(&time);'); s += '\nnamespace RBX {\n'+body+'\n}\n';p.write_text(s)
signal_path=root/'reflection/signal.h';s=signal_path.read_text().replace('\t\tclass GenericSlotWrapper\n','\t\ttemplate<typename T> class TGenericSlotWrapper;\n\t\tclass GenericSlotWrapper\n',1)
for relative in ('variants/signal-any-direct/reflection/signal.h', 'variants/signal/reflection/signal.h', 'signal-any-direct/reflection/signal.h', '_scratch_signal/reflection/signal.h'):
 p=root/relative
 if p.exists():
  variant_text=p.read_text()
  variant_text=variant_text.replace('\t\tclass GenericSlotWrapper\n',
                                   '\t\ttemplate<typename T> class TGenericSlotWrapper;\n\t\tclass GenericSlotWrapper\n', 1)
  variant_text=variant_text.replace('typename const boost::function_traits',
                                   'const typename boost::function_traits')
  p.write_text(variant_text)
def fix_signal(s):
 start=s.index('\t\t\ttemplate<typename T>\n\t\t\tboost::signals::connection connectGeneric(T slot,'); end=s.index('\n\t\t};',start)
 body=s[start:end];s=s[:start]+'\t\t\ttemplate<typename T>\n\t\t\tboost::signals::connection connectGeneric(T slot, boost::signals::connect_position pos);\n'+s[end:]
 body=body.replace('boost::signals::connection connectGeneric(', 'boost::signals::connection SignalInstance::connectGeneric(')
 needle='\n\t\tclass Signal\n\t\t{';pos=s.index(needle);s=s[:pos]+'\n'+body+'\n'+s[pos:]
 s=s.replace(': TSignalDesc(classDescriptor, name)',': TSignalDesc<CallbackSignature>(classDescriptor, name)').replace('TSignalInstance* instance = findSig(source);','typename TSignalDesc<CallbackSignature>::TSignalInstance* instance = this->findSig(source);')
 s=s.replace(': SignalDescImpl(Class::classDescriptor(), name)',': SignalDescImpl<boost::function_traits<CallbackSignature>::arity, CallbackSignature>(Class::classDescriptor(), name)').replace('signature.arguments.push_back','this->signature.arguments.push_back')
 for old,new in (('boost::function_traits<typename CallbackSignature>::arg1_type', 'typename boost::function_traits<CallbackSignature>::arg1_type'),
                 ('boost::function_traits<typename CallbackSignature>::arg2_type', 'typename boost::function_traits<CallbackSignature>::arg2_type'),
                 ('typename const boost::function_traits', 'const typename boost::function_traits')):
  s=s.replace(old,new)
 return s
signal_path.write_text(fix_signal(s))
# _scratch_onrecv (ReplicatorOnReceive2008) is the canonical signal.h plus an arity-3 fire decl: same clang fixes.
p=root/'variants/onrecv/reflection/signal.h'   # was _scratch_onrecv/ before the variants/ rename (9dce67d2af)
if not p.is_file():
 p=root/'_scratch_onrecv/reflection/signal.h'
# Its Client::event_ConnectionFailed (00970bb4, void(string,int,string)) needs the three-name SignalDesc constructor
# the 2008 header had (binary strings 'ConnectionFailed' 'peer' 'code' 'reason'); same body as the two-name one.
ctor3=('\t\t\tSignalDesc(const char* name, const char* arg1name, const char* arg2name, const char* arg3name)\n\t\t\t\t: SignalDescImpl(Class::classDescriptor(), name)\n\t\t\t{\n'
 + ''.join('\t\t\t\t{ SignatureDescriptor::Item arg = {&Name::declare(arg%dname, -1), &Type::singleton<typename boost::function_traits<CallbackSignature>::arg%d_type>()}; signature.arguments.push_back(arg); }\n' % (i, i) for i in (1, 2, 3))
 + '\t\t\t}\n')
anchor3='\t\t\tSignalDesc(const char* name, const char* arg1name, const char* arg2name)\n'
if p.exists():
 text=p.read_text()
 if text.count(anchor3)!=1: raise RuntimeError('_scratch_onrecv SignalDesc constructors changed; review browser header patch')
 p.write_text(text.replace(anchor3, ctor3+anchor3))
if p.exists(): p.write_text(fix_signal(p.read_text().replace('\t\tclass GenericSlotWrapper\n','\t\ttemplate<typename T> class TGenericSlotWrapper;\n\t\tclass GenericSlotWrapper\n',1)))
change('reflection/enumconverter.h', [('const type_info&', 'const std::type_info&'),
    ('std::map<const Name*, Enum>::const_iterator', 'typename std::map<const Name*, Enum>::const_iterator')])
change('reflection/reflection.h', [
    ('const type_info&', 'const std::type_info&'),
    (': Described(arg0)   // INFERRED', ': Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName> >(arg0)   // INFERRED'),
    (': Described()', ': Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName> >()'),
    (': Described(arg0)\n', ': Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName> >(arg0)\n'),
    ('class BoundProp : public TypedPropertyDescriptor<PropType>\n\t\t{', 'class BoundProp : public TypedPropertyDescriptor<PropType>\n\t\t{\n            typedef typename TypedPropertyDescriptor<PropType>::GetSet GetSet;'),
    ('class PropDescriptor : public TypedPropertyDescriptor<ReturnType>\n\t\t{', 'class PropDescriptor : public TypedPropertyDescriptor<ReturnType>\n\t\t{\n            typedef typename TypedPropertyDescriptor<ReturnType>::GetSet GetSet;'),
    ('Functionality flags', 'PropertyDescriptor::Functionality flags'),
    (': TypedPropertyDescriptor(Class::classDescriptor(), name, category, std::auto_ptr<GetSet>(), flags)', ': TypedPropertyDescriptor<PropType>(Class::classDescriptor(), name, category, std::auto_ptr<GetSet>(), flags)'),
    (': TypedPropertyDescriptor(Class::classDescriptor(), name, category, getset(get, set), flags)', ': TypedPropertyDescriptor<ReturnType>(Class::classDescriptor(), name, category, getset(get, set), flags)'),
    ('\n\t\t\t\tgetset.reset(', '\n\t\t\t\tthis->getset.reset('),
    ('typename GetFunction get', 'GetFunction get'), ('typename SetFunction set', 'SetFunction set'),
    ('::getset<GetFunction, SetFunction>', '::template getset<GetFunction, SetFunction>')])
change('reflection/reflection.h', [
    ('virtual size_t getIndexValue(', 'virtual unsigned getIndexValue('),
    ('typename result_type', 'result_type'), ('typename FunctionSig', 'FunctionSig'),
    ('typename Arg1', 'Arg1'), ('typename Arg2', 'Arg2'),
    ('typename Arg3', 'Arg3'), ('typename Arg4', 'Arg4'),
    ('Arguments& arguments', 'FunctionDescriptor::Arguments& arguments'),
    ('signature.resultType', 'this->signature.resultType'),
    ('signature.addArgument', 'this->signature.addArgument'),
    (': FuncDesc(name, security)', ': FuncDesc<Class>(name, security)'),
    ('Security security', 'FunctionDescriptor::Security security')])
change('reflection/reflection.h', [
    ('class __declspec(novtable) Described : public DerivedClass\n\t\t{\n\t\tpublic:',
     'class __declspec(novtable) Described : public DerivedClass\n\t\t{\n\t\tpublic:\n\t\t\tvirtual ~Described() {}'),
    ('class DescribedCreatable : public Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName>>\n\t{\n\tpublic:',
     'class DescribedCreatable : public Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName>>\n\t{\n\tpublic:\n\t\tvirtual ~DescribedCreatable() {}'),
    ('class DescribedNonCreatable : public Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName>>\n\t{',
     'class DescribedNonCreatable : public Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName>>\n\t{\n\tpublic:\n\t\tvirtual ~DescribedNonCreatable() {}')])
# variant copies of reflection.h get the same clang fixes as the canonical one (a profile unit
# resolves the variant first: BoundFuncDescDHTMLBind2008 with variants/boundfunc-call3).
for _variant in ('boundfunc-call3',):
 _p = root/'variants'/ _variant /'reflection/reflection.h'
 if _p.is_file():
  _s = _p.read_text()
  for _old, _new in (
      ('const type_info&', 'const std::type_info&'),
      (': Described(arg0)   // INFERRED', ': Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName> >(arg0)   // INFERRED'),
      (': Described()', ': Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName> >()'),
      (': Described(arg0)\n', ': Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName> >(arg0)\n'),
      ('class BoundProp : public TypedPropertyDescriptor<PropType>\n\t\t{', 'class BoundProp : public TypedPropertyDescriptor<PropType>\n\t\t{\n            typedef typename TypedPropertyDescriptor<PropType>::GetSet GetSet;'),
      ('class PropDescriptor : public TypedPropertyDescriptor<ReturnType>\n\t\t{', 'class PropDescriptor : public TypedPropertyDescriptor<ReturnType>\n\t\t{\n            typedef typename TypedPropertyDescriptor<ReturnType>::GetSet GetSet;'),
      ('Functionality flags', 'PropertyDescriptor::Functionality flags'),
      (': TypedPropertyDescriptor(Class::classDescriptor(), name, category, std::auto_ptr<GetSet>(), flags)', ': TypedPropertyDescriptor<PropType>(Class::classDescriptor(), name, category, std::auto_ptr<GetSet>(), flags)'),
      (': TypedPropertyDescriptor(Class::classDescriptor(), name, category, getset(get, set), flags)', ': TypedPropertyDescriptor<ReturnType>(Class::classDescriptor(), name, category, getset(get, set), flags)'),
      ('\n\t\t\t\tgetset.reset(', '\n\t\t\t\tthis->getset.reset('),
      ('typename GetFunction get', 'GetFunction get'), ('typename SetFunction set', 'SetFunction set'),
      ('::getset<GetFunction, SetFunction>', '::template getset<GetFunction, SetFunction>'),
      ('virtual size_t getIndexValue(', 'virtual unsigned getIndexValue('),
      ('typename result_type', 'result_type'), ('typename FunctionSig', 'FunctionSig'),
      ('typename Arg1', 'Arg1'), ('typename Arg2', 'Arg2'),
      ('typename Arg3', 'Arg3'), ('typename Arg4', 'Arg4'),
      ('Arguments& arguments', 'FunctionDescriptor::Arguments& arguments'),
      ('signature.resultType', 'this->signature.resultType'),
      ('signature.addArgument', 'this->signature.addArgument'),
      (': FuncDesc(name, security)', ': FuncDesc<Class>(name, security)'),
      ('Security security', 'FunctionDescriptor::Security security')):
   _s = _s.replace(_old, _new)
  _p.write_text(_s)
change('reflection/member.h', [('Iterator::Iterator(', 'Iterator('),
                                ('ConstIterator::ConstIterator(', 'ConstIterator(')])
change('util/Object.h', [('\tprivate:\n\t\tstatic void* operator new(size_t size)',
                          '\tprotected:\n\t\tstatic void* operator new(size_t size)')])
change('util/Object.h', [
    ('\t\ttemplate<typename Class, typename Parameter1, typename Parameter2>\n\t\tstatic boost::shared_ptr<Class> create(Parameter1 p1, Parameter2 p2)\n\t\t{\n\t\t\treturn boost::shared_ptr<Class>(new Class(p1, p2), Deleter());\n\t\t}',
     '\t\ttemplate<typename Class, typename Parameter1, typename Parameter2>\n\t\tstatic boost::shared_ptr<Class> create(Parameter1 p1, Parameter2 p2)\n\t\t{\n\t\t\treturn boost::shared_ptr<Class>(new Class(p1, p2), Deleter());\n\t\t}\n\t\ttemplate<typename Class, typename Parameter1, typename Parameter2, typename Parameter3>\n\t\tstatic boost::shared_ptr<Class> create(Parameter1 p1, Parameter2 p2, Parameter3 p3)\n\t\t{\n\t\t\treturn boost::shared_ptr<Class>(new Class(p1, p2, p3), Deleter());\n\t\t}')])
# GuiWidgets2008Arrow create<ArrowButton>(adorn, key, sdlKey, controller, dataModel): the 2008 binary's 4/5-parameter creates.
change('util/Object.h', [
    ('\t\t\treturn boost::shared_ptr<Class>(new Class(p1, p2, p3), Deleter());\n\t\t}',
     '\t\t\treturn boost::shared_ptr<Class>(new Class(p1, p2, p3), Deleter());\n\t\t}'
     + ''.join('\n\t\ttemplate<typename Class, ' + ', '.join('typename Parameter%d' % i for i in range(1, n + 1)) + '>'
               '\n\t\tstatic boost::shared_ptr<Class> create(' + ', '.join('Parameter%d p%d' % (i, i) for i in range(1, n + 1)) + ')'
               '\n\t\t{\n\t\t\treturn boost::shared_ptr<Class>(new Class(' + ', '.join('p%d' % i for i in range(1, n + 1))
               + '), Deleter());\n\t\t}' for n in (4, 5)))])
p=root/'variants/object/util/Object.h'   # was _scratch_object/util/Object.h before the variants/ rename (9dce67d2af)
if not p.is_file():
 p=root/'_scratch_object/util/Object.h'
s=p.read_text()
for old,new in (
    ('\tpublic:\n\t\tvirtual const Name& getClassName() const = 0;',
     '\tpublic:\n\t\tvirtual ~AbstractFactoryProduct() {}\n\t\tvirtual const Name& getClassName() const = 0;'),
    ('\tclass NonFactoryProduct : public DerivedClass\n\t{\n\tpublic:',
     '\tclass NonFactoryProduct : public DerivedClass\n\t{\n\tpublic:\n\t\tvirtual ~NonFactoryProduct() {}'),
):
 if old not in s:
  raise RuntimeError('scratch Object destructor declarations changed')
 s=s.replace(old,new,1)
p.write_text(s)
change('v8world/Clump.h', [('enum AssemblyState;', 'enum AssemblyState : int;')])
change('v8world/SleepStage.h', [('enum AssemblyState;', 'enum AssemblyState : int;')])
change('v8world/SleepStage2008.h', [('enum AssemblyState\n', 'enum AssemblyState : int\n')])
change('v8kernel/Body.h', [('IndexArray<RBX::Body, &getIndex>', 'IndexArray<RBX::Body, &Body::getIndex>')])
change('v8kernel/SimBody.h', [('void SimBody::unkSimInline', 'void unkSimInline'), ('void SimBody::resetAccumulators', 'void resetAccumulators')])
change('v8world/World.h', [('\t\tenum EThrottle\n', '\t\t#ifdef Always\n\t\t#undef Always\n\t\t#endif\n\t\tenum EThrottle\n')])
change('v8world/World2008.h', [('\t\tenum EThrottle\n', '\t\t#ifdef Always\n\t\t#undef Always\n\t\t#endif\n\t\tenum EThrottle\n')])
change('v8datamodel/JointsService.h', [('NonFactoryProduct<Instance, NULL>', 'NonFactoryProduct<Instance, nullptr>')])
change('v8datamodel/GlobalSettings.h', [('NonFactoryProduct<Instance, NULL>', 'NonFactoryProduct<Instance, nullptr>')])
# Read-only descriptors in the recovered sources pass NULL (__null/long) as the setter; the
# int overload only matches a literal 0. Add the long form so those calls bind to GetImpl.
change('reflection/reflection.h', [
    ('\t\t\tstatic std::auto_ptr<GetSet> getset(GetFunction get, int set)\n\t\t\t{\n\t\t\t\treturn std::auto_ptr<GetSet>(new GetImpl<GetFunction>(get));\n\t\t\t}',
     '\t\t\tstatic std::auto_ptr<GetSet> getset(GetFunction get, int set)\n\t\t\t{\n\t\t\t\treturn std::auto_ptr<GetSet>(new GetImpl<GetFunction>(get));\n\t\t\t}\n\n\t\t\ttemplate<typename GetFunction>\n\t\t\tstatic std::auto_ptr<GetSet> getset(GetFunction get, long set)\n\t\t\t{\n\t\t\t\treturn std::auto_ptr<GetSet>(new GetImpl<GetFunction>(get));\n\t\t\t}')])
change('variants/datamodel-2008/gui/GuiEvent.h', [('class IDataState;', 'class IDataState;\n\tclass GuiTarget;')])   # was datamodel-2008/... before the variants/ rename (9dce67d2af)
change('lua/LuaBridge.h', [
    ('        template <typename T, bool isComparable>\n', '        void newweaktable(lua_State* L, const char* mode);\n\n        template <typename T, bool isComparable>\n'),
    ('return getObject(L, index);', 'return Bridge<boost::shared_ptr<T>, false>::getObject(L, index);'),
    ('                        pushNewObject(L, instance);', '                        Bridge<boost::shared_ptr<T>, false>::pushNewObject(L, instance);'),
    ('class SharedPtrBridge : protected Bridge<boost::shared_ptr<T>, false>\n        {\n        public:', 'class SharedPtrBridge : protected Bridge<boost::shared_ptr<T>, false>\n        {\n        private:\n            static void* pushKey() { static int key; return &key; }\n        public:'),
    ('return getValue(L, index, value);', 'return Bridge<boost::shared_ptr<T>, false>::getValue(L, index, value);'),
    ('lua_pushlightuserdata(L, push);', 'lua_pushlightuserdata(L, pushKey());')])
change('script/LuaAtomicClasses.h', [
    ('void Vector3Bridge::registerClass(lua_State *L)',
     'inline void Bridge<G3D::Vector3, true>::registerClass(lua_State *L)'),
    ('void CoordinateFrameBridge::registerClass(lua_State *L)',
     'inline void Bridge<G3D::CoordinateFrame, true>::registerClass(lua_State *L)')])
change('LuaBridge2008/LuaInstanceBridge2008.h', [
    ('int SharedPtrBridge<Reflection::DescribedBase>::on_tostring(',
     'inline int Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::on_tostring(')])
change('LuaBridge2008/LuaSignalBridge2008.h', [
    ('template<>\n        int SharedPtrBridge<Reflection::SignalInstance>::on_tostring(',
     'template<>\n        inline int Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::on_tostring('),
    ('template<>\n        int SignalConnectionBridge::on_tostring(',
     'template<>\n        inline int Bridge<boost::signals::connection, true>::on_tostring(')])
change('script/ThreadRef.h', [('#include "boost/thread.hpp"', '#ifdef TIME_UTC\n#undef TIME_UTC\n#endif\n#include "boost/thread.hpp"'),
    ('int ThreadRef::NodeBridge::on_tostring(', 'inline int ThreadRef::NodeBridge::on_tostring(')])
change('security/SecurityContext.h', [('\t\tenum Permissions\n', '\t\t#ifdef None\n\t\t#undef None\n\t\t#endif\n\t\tenum Permissions\n')])
change('script/ScriptContext.h', [('        enum Result\n', '        #ifdef Success\n        #undef Success\n        #endif\n        enum Result\n')])
change('reflection/member.h', [('return TheDescriptor::Describing(**iter, instance);', 'return typename TheDescriptor::Describing(**iter, instance);')])
change('reflection/member.h', [('return TheDescriptor::Describing(getDescriptor(), instance);', 'return typename TheDescriptor::Describing(getDescriptor(), instance);')])
change('v8tree/Service.h', [
    ('    ServiceAdded(const ServiceAdded&);', '    ServiceAdded(const ServiceAdded&);\n    ServiceAdded(Instance* value) : service(shared_from(value)) {}'),
    ('    ServiceRemoving(const ServiceRemoving&);', '    ServiceRemoving(const ServiceRemoving&);\n    ServiceRemoving(Instance* value) : service(shared_from(value)) {}')])
change('v8datamodel/DataModel.h', [
    ('    void initializeContents(bool);',
     '    void initializeContents(bool);\n    void step(float);\n    void doStep(float);')])
change('util/RunStateOwner.h', [
    ('\t\tvoid raiseHeartbeat(float time, float step);',
     '\t\tvoid raiseHeartbeat(float time, float step);\n\t\tvoid raiseHeartbeat(float step);'),
    ('\t\tvoid raiseStepped(float time, float step);',
     '\t\tvoid raiseStepped(float time, float step);\n\t\tvoid raiseStepped(float step);')])
change('v8tree/Instance.h', [('    static void predelete(Instance*);', '    friend struct Creatable<Instance>::Deleter;\n    static void predelete(Instance*);')])
# The vendored util/UIEvent.h (2484db9597) redefines RBX::UIEvent next to util/UIEvent2008.h in TUs
# that include both (BrowserClientEntry.cpp does); forward the generated copy to the 2008 header,
# exactly like variants/uievent-native/util/UIEvent.h does for profile units.
_p = root/'util/UIEvent.h'
_s = _p.read_text()
if '#include "util/UIEvent2008.h"' not in _s:
 _p.write_text('#pragma once\n// BROWSER (compat_headers.py): one RBX::UIEvent definition - the 2008 header.\n#include "util/UIEvent2008.h"\n')
# Mouse constructor 005ff3b0 records the 2008 default UIEvent field values.
change('util/UIEvent2008.h', [
    ('\t\t// 004672a0 (out of line):', '\t\tUIEvent() : eventType(NO_EVENT), userInput(NULL), mousePosition(0, 0), mouseDelta(0, 0), windowSize(0, 0) {}\n\n\t\t// 004672a0 (out of line):')])
change('util/NativeContentProvider.h', [('::function0(ContentProviderBind, int) throw();', '::function0(ContentProviderBind, int);')])
for p in root.rglob('NativeContentProvider.h'):
 variant_text=p.read_text()
 variant_text=variant_text.replace('::function0(ContentProviderBind, int) throw();',
                                   '::function0(ContentProviderBind, int);')
 checks=[line for line in variant_text.splitlines(keepends=True)
         if line.startswith('typedef char Provider')]
 if checks:
  if len(checks) != 8:
   raise RuntimeError(f'unexpected provider layout checks in {p}: {len(checks)}')
  variant_text=''.join(line for line in variant_text.splitlines(keepends=True)
                       if not line.startswith('typedef char Provider'))
 p.write_text(variant_text)
change('v8world/SleepStage2008.h', [('\t\tvoid stepJoints();', '\t\tvoid stepContacts(ContactList& contacts);\n\t\tvoid stepJoints();')])

# Stale Replicator2008.h copies (_scratch_repl, _scratch_adorn) predate `virtual Update(RakPeerInterface*)` (PluginInterface slot 4,
# 004b1240; present in the canonical header and in the Replicator vtable 008254fc from ReplicatorRecovery_004b96b0.cpp). Without it
# their virtual-slot numbers for wantReplicate/replicates/findTargetPlayer are 1 low and call_indirect traps with a signature mismatch.
for relative in ('variants/repl/Network/Replicator2008.h', 'variants/adorn/Network/Replicator2008.h', '_scratch_repl/Network/Replicator2008.h', '_scratch_adorn/Network/Replicator2008.h'):
 p=root/relative
 if p.exists():
  s=p.read_text(); anchor='\t\t\tvirtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet);'
  if 'virtual void Update(RakPeerInterface* peer)' not in s:
   if s.count(anchor)!=1: raise RuntimeError(relative+' OnReceive declaration changed; review browser header patch')
   p.write_text(s.replace(anchor,'\t\t\tvirtual void Update(RakPeerInterface* peer);                            // 004b1240\n'+anchor))

# LevelBuilder::buildFace<id, Function> divides the division count by `strips` = iRound(ceil(size[axis] * 0.5f)) (idiv ebx, 004ff2a5, no
# guard), which is 0 for a zero-sized face. A Head SpecialMesh with Scale 0,0,0 (2012 PWNED 2 / 2008 Burnout Paradise) made the x86 idiv raise #DE
# in the 2008 client; a wasm i32.div_s traps and kills the whole page. With no strips nothing is built (the mesh of a zero-size part is empty
# either way), so only the division is guarded.
change('ViewNew/QuadVolumeFace.h', [('stripDivisions[axis] = std::max<short>(1, n / strips);',
                                     'stripDivisions[axis] = std::max<short>(1, strips ? n / strips : 1);')])

# Large-part stud rows: the 2008 client draws Studs, Inlet, Weld, Glue from the top of Surfaces.png (checked
# on screen with labelled textures). The reconstructed offsets drew Glue, Weld, Studs, Inlet on non-mega parts.
change('ViewNew/QuadVolume.h', [('case WELD:\n\t\t\t\t\treturn 0.5f;', 'case WELD:\n\t\t\t\t\treturn 1.0f;'), ('case STUDS:\n\t\t\t\t\treturn 1.0f;', 'case STUDS:\n\t\t\t\t\treturn 0.0f;'), ('case INLET:\n\t\t\t\t\treturn 1.5f;', 'case INLET:\n\t\t\t\t\treturn 0.5f;'), ('case GLUE:\n\t\t\t\t\treturn 0.0f;', 'case GLUE:\n\t\t\t\t\treturn 1.5f;')])

# Embedded DHTML (BrowserDhtmlCompat.cpp): the generated headers gain the two browser-only entry
# points the recovered units cannot declare - NewWindow() on the service (its 2008 body is in the
# unrecovered CLuaHtmlView unit) and the view attach on DHTMLWindow (view is private there).
change('AppLeaves2008/DHTMLWindow2008.h', [('    void unbind();                                        // 0041b660 "Unbind", 0096ce50 (binds &CLuaHtmlView::unbindAll)',
                                           '    void unbind();                                        // 0041b660 "Unbind", 0096ce50 (binds &CLuaHtmlView::unbindAll)\n    void attachViewBrowser(CLuaHtmlView* view);   // BROWSER ONLY (compat_headers.py): NewWindow wires the embedded view')])
change('AppLeaves2008/DHTMLWindowService2008.h', [('    DHTMLWindowService();   // 0041c9c0',
                                                  '    DHTMLWindowService();   // 0041c9c0\n\tboost::shared_ptr<RBX::Instance> newWindow(int width, int height);   // BROWSER ONLY (compat_headers.py): HtmlService:NewWindow(w,h), BrowserDhtmlCompat.cpp')])

# RakNet forwarders in the native-headers root include "../layout/libraries/raknet30/Source/X.h",
# which resolves from rebuild/2008-06/native-headers but not from the generated tree
# (work/wasm-client/datamodel-probe/native-include). Re-root them at the repo's vendor copy
# (generated-tree depth is fixed: native-include is 4 below the repo root).
for _fwd in ('PluginInterface.h', 'PacketLogger.h', 'RakNetStatistics.h', 'RakNetTypes.h'):
 change(_fwd, [('#include "../layout/libraries/raknet30/Source/' + _fwd + '"',
                '#include "../../../../tools/rbxgs/Client/Network/raknet30/Source/' + _fwd + '"   // BROWSER (compat_headers.py): ../layout does not exist under the generated tree')])
