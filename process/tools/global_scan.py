"""Counts where the game keeps a global value over a store through a pointer and where it loads it again (docs/compiler.md).

    tools/dk.sh python3 process/tools/global_scan.py [IMAGE...]      rows in build/k_rows.json, totals printed

KEPT: loaded, store, used again. LOAD: loaded, store, loaded again. INLOOP / HOIST: in a loop without a call that has such a store,
the load stands inside / in front. KEPTS, LOADS: the value was stored first. G: the value is the global, M: the member. 'ro!' marks a constant.
"""
import sys, os, json, collections
sys.path.insert(0,'/work/tools' if os.path.isdir('/work/tools') else 'tools')
import image
from multiprocessing import Pool
LOADS={32:(1,'lb'),36:(1,'lbu'),33:(2,'lh'),37:(2,'lhu'),35:(4,'lw'),39:(4,'lwu'),55:(8,'ld'),49:(4,'lwc1'),30:(16,'lq'),54:(16,'lqc2')}
STORES={40:(1,'sb'),41:(2,'sh'),43:(4,'sw'),63:(8,'sd'),57:(4,'swc1'),31:(16,'sq'),62:(16,'sqc2')}
CALLER=set(range(1,16))|{24,25,31}|set(range(32,52))   # f regs = 32+n ; f0-f19 caller saved (approx)
def rw(w):
    """(reads, writes) as register numbers; fpr = 32+n"""
    op=w>>26; rs=w>>21&31; rt=w>>16&31; rd=w>>11&31; fn=w&63
    if op==0:
        if fn in(0,2,3,56,58,59,60,62,63): return [rt],[rd]
        if fn==8: return [rs],[]
        if fn==9: return [rs],[rd]
        if fn in(16,18): return [],[rd]
        if fn in(17,19): return [rs],[]
        if fn in(24,25,26,27): return [rs,rt],[rd]
        if fn in(10,11): return [rs,rt,rd],[rd]
        return [rs,rt],[rd]
    if op==28: return [rs,rt],[rd]
    if op==1: return [rs],([31] if rt&16 else [])
    if op==2: return [],[]
    if op==3: return [],[31]
    if op in(4,5,20,21): return [rs,rt],[]
    if op in(6,7,22,23): return [rs],[]
    if op==15: return [],[rt]
    if 8<=op<=14 or op in(24,25): return [rs],[rt]
    if op in(26,27,34,38): return [rs,rt],[rt]
    if op==49: return [rs],[32+rt]
    if op==57: return [rs,32+rt],[]
    if op==54 or op==62: return [rs],[]
    if op in LOADS: return [rs],[rt]
    if op in STORES or op in(42,44,45,46): return [rs,rt],[]
    if op==17:
        if rs==0: return [32+rd],[rt]
        if rs==4: return [rt],[32+rd]
        if rs in(2,6): return ([rt] if rs==6 else []),([rt] if rs==2 else [])
        if rs==8: return [],[]
        ft=32+rt; fs=32+rd; fd=32+(w>>6&31)
        if fn>=48: return [fs,ft],[]
        if fn in(4,): return [ft],[fd]
        if fn in(5,6,7,36,32): return [fs],[fd]
        if fn in(24,25,26,): return [fs,ft],[]
        return [fs,ft],[fd]
    if op==18:
        if rs in(1,2): return [],[rt]
        if rs in(5,6): return [rt],[]
        return [],[]
    return [rs,rt],[]
def simm(w): return (w&0xffff)-((w&0x8000)<<1)
class F: pass
def analyse(img,f,extra):
    n=f.size//4; ws=[img.word(f.addr+4*i) for i in range(n)]
    lab=set(); br={}
    for i,w in enumerate(ws):
        op=w>>26
        t=None
        if op!=0 and op!=2 and op!=3: t=image.branch_target(f.addr+4*i,w)
        if op==2:
            r=img.reloc_at.get(f.addr+4*i); t=r[1] if r and isinstance(r[1],int) else ((f.addr+4*i)&0xf0000000)|((w&0x3ffffff)<<2)
        if t is not None:
            t=(t-f.addr)//4; br[i]=t
            if 0<=t<n: lab.add(t)
    lab|={(a-f.addr)//4 for a in extra}
    G={}   # index -> fixed target key
    for i in range(n):
        r=img.reloc_at.get(f.addr+4*i)
        if r and (ws[i]>>26)!=15 and (ws[i]>>26)not in(2,3): G[i]=(r[1],r[2])
    # provenance dataflow
    IN={}
    def trans(i,st,val):
        pass
    A='A';L='L';C='C';S='S';X='X'
    def step(i,st):
        w=ws[i];op=w>>26;rs,wr=rw(w)
        for d in wr:
            if d==0: continue
            v='N'
            if op==15: v=C
            elif op in(9,25):
                s=w>>21&31
                v= S if s==29 else (st.get(s,X) if s else 'N')
            elif op==0 and (w&63) in(0x21,0x2d,0x25):
                a,b=w>>21&31,w>>16&31
                va,vb=st.get(a,X) if a else 'N',st.get(b,X) if b else 'N'
                v= C if C in(va,vb) else S if S in(va,vb) else X if X in(va,vb) else L if L in(va,vb) else A if A in(va,vb) else 'N'
            elif op in LOADS: v=L
            st[d]=v
        if op==3 or (op==0 and (w&63)==9): st['call']=1
        return st
    start={r:A for r in range(4,12)}; start[29]=S; start[28]=C
    work=[(0,start)];seen={}
    steps=0
    while work and steps<200000:
        i,st=work.pop(); st=dict(st)
        while 0<=i<n:
            old=seen.get(i)
            if old is None: seen[i]=dict(st)
            else:
                ch=False
                for k in set(old)|set(st):
                    if k=='call': continue
                    a,b=old.get(k),st.get(k)
                    m= a if a==b else a if b is None else b if a is None else (C if C in(a,b) else S if S in(a,b) else X if X in (a,b) else L if L in(a,b) else A)
                    if m!=a: old[k]=m; ch=True
                if not ch: break
                st=dict(old)
            w=ws[i];op=w>>26;steps+=1
            call=op==3 or (op==0 and (w&63)==9)
            isb=i in br or call or (op==0 and (w&63)==8)
            step(i,st)
            if isb and i+1<n:
                step(i+1,st)
                if call:
                    for r in CALLER: st.pop(r,None)
                    st[2]=L
                    i+=2; continue
                if i in br and 0<=br[i]<n: work.append((br[i],dict(st)))
                if op==0 and (w&63)==8 and (w>>21&31)!=31:
                    for e in extra: work.append(((e-f.addr)//4,dict(st)))
                if op==2 or image.is_uncond(w) or (op==0 and (w&63)==8): break
                i+=2; continue
            i+=1
    for l in lab:
        pass
    r=F(); r.ws=ws;r.n=n;r.lab=lab;r.br=br;r.G=G;r.st=seen
    return r
RO={}
def ro(name):
    if name in RO: return RO[name]
    if name=='main': RO[name]=[(0x41B580,0x460BA0)]; return RO[name]
    pts=[];rs=[]
    for l in open('config/module_sections.csv'):
        c=l.rstrip().split(',')
        if c[0]==name:
            for k,v in enumerate(c[2:]):
                if v: pts.append(int(v,16)); 
                if v and k==2: rs.append(int(v,16))
    pts=sorted(set(pts)); RO[name]=[(x,min([p for p in pts if p>x]+[1<<30])) for x in rs]
    return RO[name]
def key(img,g):
    t,a=g
    if isinstance(t,int):
        s=img.sym_at(t)
        c='ro!' if any(x<=t+a<y for x,y in ro(img.name)) else ''
        return c+img.name+':0x%x'%(t+a)
    return 'main:'+t+('+0x%x'%a if a else '')
def order(r):
    """blocks: lists of indexes in the order of execution on the fall-through path; ('B',i) marks"""
    out=[];cur=[];i=0
    while i<r.n:
        if i in r.lab and cur: out.append(cur);cur=[]
        w=r.ws[i];op=w>>26
        call=op==3 or (op==0 and (w&63)==9); jr=op==0 and (w&63)==8
        if (i in r.br or call or jr) and i+1<r.n:
            cur.append(i)
            if not image.is_likely(w) and (i+1) not in r.lab: cur.append(i+1)
            if i+1 in r.lab: out.append(cur);cur=[i+1]
            i+=2
            if call or jr or op==2 or image.is_uncond(w): out.append(cur);cur=[]
            continue
        cur.append(i);i+=1
    if cur: out.append(cur)
    return out
def mem(r,i):
    w=r.ws[i];op=w>>26
    k='L' if op in LOADS else 'S' if op in STORES else None
    if not k: return None
    wd,nm=(LOADS if k=='L' else STORES)[op]
    reg=(w>>16&31)+(32 if op in(49,57) else 0)
    if op in(54,62): reg=None
    base=w>>21&31
    if i in r.G: return k,wd,nm,reg,('G',r.G[i]),base
    p=r.st.get(i,{}).get(base,'X') if i in r.st else 'X'
    # delay slots: state of the branch in front
    if i not in r.st and i-1 in r.st: p=r.st[i-1].get(base,'X')
    if base==29: p='S'
    return k,wd,nm,reg,('V',p,base,simm(w)),base
def run(name):
    img=image.load(name); rows=[]
    ptr=collections.defaultdict(set)
    for a,(ty,t,ad) in img.reloc_at.items():
        if ty not in(0,1,2) or True:
            if isinstance(t,int):
                f=img.in_func(t+ad) if ty not in(2,) else None
                if f and f.addr!=t+ad: ptr[f.addr].add(t+ad)
    if name=='main':
        import struct
        s,e=img.sections['.rodata']
        for a in range(s,e,4):
            v=img.word(a)
            if 0x100000<=v<0x3bbf20 and v%4==0:
                f=img.in_func(v)
                if f and f.addr!=v: ptr[f.addr].add(v)
    lib=set()
    for l in open('config/functions.csv'):
        c=l.strip().split(',')
        if c[0]==name and c[5]=='lib': lib.add(int(c[1],16))
    for f in img.funcs:
        if f.addr in lib or f.size<16: continue
        try: r=analyse(img,f,ptr.get(f.addr,()))
        except Exception as ex: rows.append(('ERR',name,f.addr,repr(ex)));continue
        where='%s:0x%x'%(name,f.addr)
        for b in order(r):
            ms=[(p,i,mem(r,i)) for p,i in enumerate(b)]
            ms=[(p,i,m) for p,i,m in ms if m]
            for x,(p,i,m) in enumerate(ms):
                loc=m[4]
                isG=loc[0]=='G'
                isV=loc[0]=='V' and loc[1] in 'LAX'
                if not(isG or isV): continue
                # follow
                r0=m[3]; alive=r0 is not None; between=[]
                regs={r0} if alive else set()
                basever=True
                for q in range(p+1,len(b)):
                    j=b[q]; mm=mem(r,j); rd,wrt=rw(r.ws[j])
                    if between and regs & set(rd):
                        rows.append(('KEPT' if m[0]=='L' else 'KEPTS','G' if isG else 'M',where,key(img,loc[1]) if isG else '',m[2],f.addr+4*i,f.addr+4*between[0],f.addr+4*j,loc[1] if isV else '',between[1]))
                        regs=set()
                    if mm:
                        l2=mm[4]
                        same = (isG and l2==loc) or (isV and basever and l2[0]=='V' and l2[2:]==loc[2:])
                        if same:
                            if mm[0]=='L' and between and mm[1]==m[1]:
                                rows.append(('LOAD' if m[0]=='L' else 'LOADS','G' if isG else 'M',where,key(img,loc[1]) if isG else '',m[2],f.addr+4*i,f.addr+4*between[0],f.addr+4*j,loc[1] if isV else '',between[1]))
                            break
                        if mm[0]=='S' and mm[1]!=1 and m[1]!=1 and not between:
                            if isG and l2[0]=='V' and l2[1] in 'LAX' : between=[j,l2[1]]
                            if isV and l2[0]=='G': between=[j,key(img,l2[1])]
                        elif mm[0]=='S' and mm[1]==1: pass
                    regs-=set(wrt)
                    if isV and loc[2] in wrt: basever=False
                    if not regs and not isG and not basever: break
        # loops
        for i,t in r.br.items():
            if 0<=t<=i and not any(((w>>26)==3 or ((w>>26)==0 and (w&63) in(8,9))) for w in r.ws[t:i+2]):
                body=range(t,min(i+2,r.n))
                mm=[(j,mem(r,j)) for j in body]; mm=[x for x in mm if x[1]]
                st=[j for j,m in mm if m[0]=='S' and m[1]!=1 and m[4][0]=='V' and m[4][1] in 'LAX']
                if not st: continue
                gs={m[4][1] for j,m in mm if m[0]=='S' and m[4][0]=='G'}
                for j,m in mm:
                    if m[0]=='L' and m[1]!=1 and m[4][0]=='G' and m[4][1] not in gs:
                        rows.append(('INLOOP','G',where,key(img,m[4][1]),m[2],f.addr+4*j,f.addr+4*st[0],f.addr+4*t,'',''))
                wr=set()
                for j in body: wr|=set(rw(r.ws[j])[1])
                rdd=set()
                for j in body: rdd|=set(rw(r.ws[j])[0])
                # loads of G in front, whose register lives into the loop
                got={}
                for j in range(max(0,t-40),t):
                    for d in rw(r.ws[j])[1]: got.pop(d,None)
                    m=mem(r,j)
                    if m and m[0]=='L' and m[4][0]=='G' and m[1]!=1 and m[3]: got[m[3]]=(j,m)
                for d,(j,m) in got.items():
                    if d in rdd and d not in wr:
                        rows.append(('HOIST','G',where,key(img,m[4][1]),m[2],f.addr+4*j,f.addr+4*st[0],f.addr+4*t,'',''))
    return rows
if __name__=='__main__':
    ns=sys.argv[1:] or image.names()
    with Pool(8) as p: res=p.map(run,ns,chunksize=1)
    json.dump([x for r in res for x in r],open('build/k_rows.json','w'))
    c=collections.Counter(tuple(x[:2]) for r in res for x in r); print(c)
