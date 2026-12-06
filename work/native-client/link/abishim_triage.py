import csv,os,re
R='C:/Users/colin/RoConstruct/';L=R+'work/native-client/link/'
rsp=open(L+'canonical.rsp').read().lower().replace(chr(92),'/')
for r in csv.reader(open(L+'stopgap-buckets.tsv'),delimiter='\t'):
    if r[0]!='abi-shim':continue
    f=r[1];stem=f[:-4].lower()
    linked=('/'+stem+'.obj') in rsp
    t=open(R+'rebuild/2008-06/native-classes/'+f,encoding='utf-8',errors='replace').read()
    n=len(re.findall('STOPGAP',t));ad=sorted(set(re.findall(r'(?<![0-9a-f])(00[4-9][0-9a-f]{5})(?![0-9a-f])',t.lower())))[:4]
    print(f,'linked' if linked else 'NOTLINKED',len(t.splitlines()),'lines',','.join(ad))
