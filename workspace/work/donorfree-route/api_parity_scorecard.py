"""Compare independent 2008 Lua/Roblox API checks against original client."""
import argparse, collections, hashlib, json, os
from pathlib import Path
from api_parity_cases import CASES
ROOT=Path(__file__).resolve().parent

def group_cases(cases,size):return [cases[i:i+size] for i in range(0,len(cases),size)]
def build_lua(cases):
    parts=['api_pass=0 api_fail={} function check(n,f) local ok,v=pcall(f) if ok and v==true then api_pass=api_pass+1 else table.insert(api_fail,n) end end']
    for name,body in cases:
        if not name.replace('_','').isalnum():raise ValueError('invalid test name')
        parts.append('check("'+name+'",function() '+body+' end)')
    parts.append('api_result=Instance.new("StringValue") api_result.Name="R1 pass="..api_pass.." fail="..table.concat(api_fail,",") api_result.Parent=workspace')
    return '\n'.join(parts)
def extract(cases,result):
    stage=result.get('R1')
    if not isinstance(stage,dict):return None
    failures=stage.get('fail');names={name for name,_ in cases}
    if not isinstance(failures,list) or len(set(failures))!=len(failures) or not set(failures)<=names or stage.get('pass')!=len(cases)-len(failures):return None
    return set(failures)
def classify(cases,reference,client):
    a=extract(cases,reference);b=extract(cases,client);result={}
    for name,_ in cases:
        if a is None:state='original_unknown'
        elif name in a:state='original_failed'
        elif b is None:state='client_unknown'
        elif name in b:state='fail'
        else:state='pass'
        result[name]=state
    return result
def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',default=str(ROOT/'run'/'RobloxQT.exe'))
    parser.add_argument('--original',default=str(ROOT/'run'/'RobloxOrig.exe'))
    parser.add_argument('--batch-size',type=int,default=10)
    parser.add_argument('--wait',type=int,default=18)
    parser.add_argument('--category')
    parser.add_argument('--output',default=str(ROOT/'auto'/'api_parity_scorecard.json'))
    args=parser.parse_args(argv)
    if not 1<=args.batch_size<=10 or args.wait<10:parser.error('batch size must be 1-10; wait at least 10 seconds')
    groups=dict(CASES)
    if args.category and args.category not in groups:parser.error('unknown category: '+args.category)
    for path in (args.exe,args.original):
        if not Path(path).is_file():parser.error('executable not found: '+path)
    import codex_scripttest
    codex_scripttest.ieclean.clean=lambda:None
    requested={k:v for k,v in groups.items() if not args.category or k==args.category}
    output={'original':os.path.abspath(args.original),'client':os.path.abspath(args.exe),'cases':{},'batches':[],
            'sha256':{side:hashlib.sha256(Path(path).read_bytes()).hexdigest() for side,path in [('original',args.original),('client',args.exe)]},
            'catalog_total':sum(len(v) for v in requested.values()),'complete':False,
            'limits':'Only listed checks; original failures excluded; missing or invalid stages unknown. Survival does not prove behavior.'}
    for category,cases in requested.items():
        for num,batch in enumerate(group_cases(cases,args.batch_size),1):
            lua=build_lua(batch)
            reference=codex_scripttest.run(args.original,lua,wait=args.wait)
            client=codex_scripttest.run(args.exe,lua,wait=args.wait)
            states=classify(batch,reference,client)
            output['cases'].update({name:{'category':category,'status':state} for name,state in states.items()})
            output['batches'].append({'category':category,'batch':num,'cases':[name for name,_ in batch],'original':reference,'client':client})
            output['counts']=dict(collections.Counter(x['status'] for x in output['cases'].values()))
            Path(args.output).parent.mkdir(parents=True,exist_ok=True)
            Path(args.output).write_text(json.dumps(output,indent=2),encoding='utf-8')
            print(category,'batch',num,dict(collections.Counter(states.values())),flush=True)
    current={side:hashlib.sha256(Path(path).read_bytes()).hexdigest() for side,path in [('original',args.original),('client',args.exe)]}
    output['complete']=current==output['sha256']
    if not output['complete']:output['limits'] += ' Executable changed during run; results are not a single snapshot.'
    Path(args.output).write_text(json.dumps(output,indent=2),encoding='utf-8')
    c=output.get('counts',{});denominator=c.get('pass',0)+c.get('fail',0)
    print('API PARITY:',c.get('pass',0),'/',denominator,'scored original-supported comparisons;',sum(c.get(k,0) for k in ('original_unknown','client_unknown')),'unknown;',c.get('original_failed',0),'original failed',flush=True)
    print('Results:',args.output,flush=True)
    return 0
if __name__=='__main__':raise SystemExit(main())
