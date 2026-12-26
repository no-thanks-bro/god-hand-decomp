#!/usr/bin/env python3
"""Compiles many drafts of cEm00 in one file: what does not compile is taken out and told, the rest is compared.

    tools/dk.sh python3 process/tools/em_batch.py scratch/f [0xADDR ...]         all of the folder, or these
    tools/dk.sh python3 process/tools/em_batch.py scratch/f --put 0xADDR ...     puts them in place of their INCLUDE_ASM line in src/cEm00.cpp
A file ADDR.cpp may begin with declarations of its own.
"""
import glob,os,re,subprocess,sys
sys.path.insert(0,'tools')
import cc
SRC='src/cEm00.cpp'
def names():
    d={}
    for l in open('config/symbols/cEm00.csv'):
        q=l.strip().split(',')
        if q[0]=='main': d[int(q[1],16)]=q[2]
    return d
def crash(head,ids,text):
    """The drafts with which the compiler ends by a signal."""
    from concurrent.futures import ThreadPoolExecutor
    def dies(g):
        f='scratch/batch_%s.cpp'%g[0]; open(f,'w').write(head+''.join(text[i]+'\n' for i in g))
        try: cc.compile(f,image='main'); return False
        except cc.CompileError as e: return 'exit -' in str(e)
        finally: os.remove(f)
    with ThreadPoolExecutor(6) as ex:
        for n in (8,1):
            gs=[ids[k:k+n] for k in range(0,len(ids),n)]
            ids=[i for g,d in zip(gs,ex.map(dies,gs)) if d for i in g]
    return ids
def main():
    a=sys.argv[1:]; put='--put' in a; a=[x for x in a if x!='--put']
    d=a[0]; ids=[x[2:].upper() if x[:2]=='0x' else x.upper() for x in a[1:]] or sorted(os.path.basename(f)[:-4] for f in glob.glob(d+'/2*.cpp'))
    src=open(SRC).read(); nm=names(); miss=[]
    text={}
    for i in ids:
        n=nm.get(int(i,16),'?'); 
        if 'INCLUDE_ASM(%s);'%n not in src: continue
        if not os.path.exists('%s/%s.cpp'%(d,i)): miss.append(i); continue
        text[i]=open('%s/%s.cpp'%(d,i)).read().strip('\n')+'\n'
    if put:
        for i in text: src=src.replace('INCLUDE_ASM(%s);'%nm[int(i,16)],text[i].rstrip('\n'),1)
        open(SRC,'w').write(src); print('put',' '.join(text)); return
    head=src[:re.search(r'^/\* -{4}|^INCLUDE_ASM|^cEm00::cEm00',src,re.M).start()]
    if miss: print('no draft:',' '.join(miss))
    from concurrent.futures import ThreadPoolExecutor
    ids=list(text); size=12 # too many large ones in one file and the compiler crashes
    with ThreadPoolExecutor(5) as ex:
        for r in ex.map(lambda k:one(d,k,head,{i:text[i] for i in ids[k*size:k*size+size]}),range((len(ids)+size-1)//size)): print('\n'.join(r))
def one(d,no,head,text):
    out='scratch/batch_%s%d.cpp'%(os.path.basename(d.rstrip('/')),no); bad={}; say=[]
    for _ in range(40):
        t=head; line=head.count('\n')+1; at=[]
        for i in text:
            if i in bad: continue
            k=text[i].count('\n')+1; at.append((line,line+k,i)); t+=text[i]+'\n'; line+=k
        open(out,'w').write(t)
        try: cc.compile(out,image='main'); break
        except cc.CompileError as e: err=str(e)
        n=len(bad); ls=t.split('\n')
        for m in re.finditer(r'%s:(\d+): (?!warning)(.*)'%re.escape(out),err):
            for lo,hi,i in at:
                if lo<=int(m.group(1))<hi:
                    s='%s   | %s'%(m.group(2)[:110],ls[int(m.group(1))-1].strip()[:90]); b=bad.setdefault(i,[])
                    if s not in b and 'In method' not in s: b.append(s)
        if len(bad)==n and 'exit -' in err: # the compiler itself fell over: whose fault?
            for i in crash(head,[i for i in text if i not in bad],text): bad[i]=['the compiler crashes']
        if len(bad)==n: return say+[err[:3000]]
    for i,b in bad.items(): say.append('%s DOES NOT COMPILE\n    %s'%(i,'\n    '.join(b[:8])))
    if len(bad)==len(text): return say
    r=subprocess.run(['python3','tools/try.py',out,'--image','main','--all','--top','0'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,env=dict(os.environ,CAP='0')).stdout.decode()
    say.append(r); return say
if __name__=='__main__': main()
