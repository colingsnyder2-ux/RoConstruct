import re,sys
def remove(path,name,dry=False):
    s=open(path,encoding='latin-1',newline='').read()
    # definition: name( ... ) [qualifiers] {  -- not followed by ';'
    for m in re.finditer(r'(?m)^[^\n;{}#/]*\b'+re.escape(name)+r'\s*\([^;{}]*?\)[^;{}]*\{',s):
        i=m.end()-1; d=0; j=i
        while True:
            c=s[j]
            if c=='{': d+=1
            elif c=='}':
                d-=1
                if d==0: break
            j+=1
        # start: extend back over preceding extern "C" line / template line / comment block lines directly attached
        st=m.start()
        pre=s[:st].split('\n')
        k=len(pre)-1
        while k>0 and re.match(r'\s*(//|extern "C"\s*$|template\s*<>\s*$|__declspec)',pre[k-1]): k-=1
        st=len('\n'.join(pre[:k]))+ (1 if k>0 else 0)
        end=j+1
        while end<len(s) and s[end] in '\r\n': end+=1
        span=s[st:end]
        if not dry:
            nl='\r\n' if '\r\n' in s else '\n'
            # 12-07: pad to the removed line count so later __LINE__ (asserts) keep their values
            s=s[:st]+'// removed: dead (OPT:REF), no original identity: '+name+nl*max(1,s[st:end].count('\n'))+s[end:]
            open(path,'w',encoding='latin-1',newline='').write(s)
        return span
    return None
if __name__=='__main__':
    sp=remove(sys.argv[1],sys.argv[2],dry=len(sys.argv)>3)
    print('NOTFOUND' if sp is None else '%d lines, %d chars\n%s'%(sp.count('\n'),len(sp),sp[:400]))
