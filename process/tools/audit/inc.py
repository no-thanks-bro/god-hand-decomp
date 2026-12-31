import sys,re,time,json; sys.path.insert(0,'/work/scratch/au'); import h
def go(f):
    t0=time.time(); t=h.rd(f); cur=t; res=[]
    try: h.base(f)
    except Exception as e: return f,[('BASE',str(e)[:300])],0
    lines=[m[0] for m in re.finditer(r'(?m)^#include ["<][^">]+[">][^\n]*\n',t)]
    un=UN.get(f)
    if un is not None: lines=[l for l in lines if re.search(r'["<]([^">]+)[">]',l)[1] in un]
    for l in lines:
        n=re.search(r'["<]([^">]+)[">]',l)[1]
        if n=='include_asm.h' and 'INCLUDE_ASM' in t.replace(l,''): continue
        new=cur.replace(l,'',1); r=h.test(f,new)
        res.append((n,r))
        if not r: cur=new
    return f,res,time.time()-t0
if __name__=='__main__':
    UN={}
    for x in open('/work/scratch/odd/all.txt',encoding='utf8',errors='replace'):
        m=re.search(r'\\(src|include)\\([^:]+):\d+:\d+: warning: included header (\S+) is not used',x)
        if m: UN.setdefault(m[1]+'/'+m[2].replace('\\','/'),set()).add(m[3])
    fs=sys.argv[1:] or [f for f in UN if f.startswith('src/')]
    print(len(fs),'files',sum(len(UN[f]) for f in fs if f in UN),'includes',{k:len(v) for k,v in UN.items() if k.startswith('include')} if len(sys.argv)<2 else '',flush=True)
    out={}
    with h.pool(8) as p:
        for f,r,s in p.imap_unordered(go,fs):
            out[f]=r; print('%-40s %5.1fs %d go; stay: %s'%(f,s,sum(not x[1] for x in r),[(a,b[:60]) for a,b in r if b]),flush=True)
    if len(sys.argv)<2: json.dump(out,open('/work/scratch/au/inc.json','w'),indent=0)
