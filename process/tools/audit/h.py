"""harness: base(src), test(src, text[, headers]) -> '' when the whole object is the same, else what differs. Runs in own trees under /tmp/odw."""
import os,sys,re,shutil,multiprocessing as mp,collections
W='/tmp/odw'
def tree(k):
    d='%s/%d'%(W,k); os.makedirs(d,exist_ok=True)
    for x in ('tools','config','build'):
        if not os.path.islink(d+'/'+x): os.symlink('/work/'+x,d+'/'+x)
    for x in ('src','include'):
        shutil.rmtree(d+'/'+x,ignore_errors=True); shutil.copytree('/work/'+x,d+'/'+x)
    return d
def init(q):
    global R,cc,objcmp,modunits
    k=q.get(); R=tree(k); os.chdir(R); os.environ['CC_CACHE']='%s/cache%d'%(W,k)
    sys.path.insert(0,R+'/tools')
    import cc,objcmp,modunits
    assert cc.ROOT==R
def images(src):
    if not src.startswith('src/modules/'): return [None]
    u=cc.config().get('units',{}).get(src,{}).get('images')
    if u: return list(u)
    l=modunits.load().get(os.path.splitext(os.path.basename(src))[0],{'modules':[]})['modules'] or [None]
    out={}
    for i in l: out.setdefault(str(cc.settings(src,None,None,i)[2]),i)
    return list(out.values())
def nn(x): return re.sub(r'\.\d+$','.N',x) if x else x
def sig(p):
    o=objcmp.Obj(p); s={}
    for i,sec in enumerate(o.secs):
        n=o.names[i]
        if sec[2]&2 and n!='.reginfo':
            rf=o.refs(i); cuts=sorted((v,nm,z) for nm,(q,v,z) in o.funcs.items() if q==i and z>0)
            if cuts and sec[2]&4:
                for v,nm,z in cuts:
                    d=o.data[i][v:v+z]
                    s[nm]=(i if 0 else n,bytes(d),tuple((k-v,r.type,nn(r.sym),r.off if r.sym else (o.names[r.sec] if r.sec else None)) for k,r in sorted(rf.items()) if v<=k<v+z),
                           )
                s['ORDER '+n]=tuple((v,nm) for v,nm,z in cuts)
                s['ALL '+n]=(bytes(o.data[i]),tuple((k,r.type,nn(r.sym),r.sec,r.off) for k,r in sorted(rf.items())))
            else: s['DATA %s'%n]=(bytes(o.data[i]) if i not in o.bss else len(o.data[i]),tuple((k,r.type,nn(r.sym),r.off) for k,r in sorted(rf.items())))
    s['SYMS']=tuple(sorted(str((nn(a),b,c,d,e)) for a,b,c,d,e,f in o.syms if a and not re.match(r'[.$]L',a) and d in (0,1,2)))
    return s
def comp(src):
    r=[]
    for i in images(src):
        c=cc.compile(src,image=i,cache=False); r.append(sig(c.obj)); os.remove(c.obj)
        if os.path.exists(c.obj[:-2]+'.log'): os.remove(c.obj[:-2]+'.log')
    return r
B={}
def rd(f):
    with open(R+'/'+f,encoding='utf8',newline='') as h: return h.read()
def wr(f,t):
    with open(R+'/'+f,'w',encoding='utf8',newline='') as h: h.write(t)
def base(src):
    if src not in B:
        B.clear(); B[src]=comp(src)
    return B[src]
def words(d): return [d[i:i+4] for i in range(0,len(d),4)]
def diff(a,b):
    import difflib
    out=[]
    for x,y in zip(a,b):
        if x==y: continue
        for n in list(dict.fromkeys(list(x)+list(y))):
            if x.get(n)!=y.get(n) and not n.startswith(('ALL ','ORDER ')):
                if n in x and n in y and not n.startswith(('DATA','SYMS')):
                    if x[n][1]==y[n][1]: out.append(n+' refs')
                    else: out.append('%s %.1f%%'%(n,100*difflib.SequenceMatcher(None,words(x[n][1]),words(y[n][1]),False).ratio()))
                else: out.append(n+(' GONE' if n not in y else ' NEW' if n not in x else ''))
        if not out: out.append('ORDER/ALL')
    return '; '.join(out)
def test(src,text,hdr=None):
    """hdr: {header: text}"""
    b=base(src); old=rd(src); oh={h:rd(h) for h in hdr or {}}
    try:
        wr(src,text)
        for h,t in (hdr or {}).items(): wr(h,t)
        return diff(b,comp(src))
    except cc.CompileError as e: return 'ERROR '+' / '.join(str(e).strip().split('\n')[1:4])[:400]
    finally:
        wr(src,old)
        for h,t in oh.items(): wr(h,t)
def pool(n=8):
    c=mp.get_context('fork'); q=c.Queue()
    for k in range(n): q.put(k)
    return c.Pool(n,init,(q,))
