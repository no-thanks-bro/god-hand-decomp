"""sweep.py KIND [FILE...]: looks for odd forms in src/, compiles the plain form and keeps what leaves the whole object the same.
KIND: bool (`x == true`), ret (`if (c) return true; return false;`), case (neighbours of a `switch` with the same statements), copy (`T a = b;` and only one of them needed).
Writes scratch/au/KIND.json: {file: [[what, place, text before, text behind, result]]} and with --write changes src/ (then read the diff: not everything that matches reads better). pl00 and cEm00 take long: name them as FILE."""
import sys,re,os,json; sys.path.insert(0,'/work/scratch/au'); import h
SKIP=('src/cEm00.cpp','src/pl00.cpp','src/modules/r501.cpp','src/Quaternion_2.cpp')
def blank(s):
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',lambda m:re.sub(r'[^\n]','\1',m[0]),s,flags=re.S)
def close(s,i,a='(',b=')'):
    d=0
    while i<len(s):
        if s[i]==a: d+=1
        elif s[i]==b:
            d-=1
            if d==0: return i
        i+=1
    return -1
def left(s,e):
    """start of the postfix expression that ends at e"""
    i=e
    while 1:
        while i>0 and s[i-1] in ' \n': i-=1
        if s[i-1] in ')]':
            a,b=('(',')') if s[i-1]==')' else ('[',']'); d=0; i-=1
            while 1:
                if s[i]==b: d+=1
                elif s[i]==a:
                    d-=1
                    if d==0: break
                i-=1
            if re.match(r'[\w)\]]',s[i-1]) : continue
            k=i
        else:
            m=re.search(r'[\w~]+$',s[:i])
            if not m: return None
            k=m.start()
        i=k
        m=re.search(r'(->|\.|::)$',s[:i])
        if m: i=m.start(); continue
        while s[i-1] in '*&' and s[i-2] in '( !' and s[i-2:i]!='&&' : i-=1
        return i
def f_bool(t,s):
    for m in re.finditer(r'\s*(==|!=)\s*(true|false)\b',s):
        a=left(s,m.start())
        if a is None: continue
        pre=s[:a].rstrip(); post=s[m.end():].lstrip()
        if not (pre.endswith(('(','&&','||','=','!','?','return')) and post.startswith((')','&&','||',';','?'))): continue
        x=t[a:m.start()]; neg=(m[1]=='==')==(m[2]=='false')
        yield [(a,m.end(),('!' if neg else '')+x)]
def f_ret(t,s):
    for m in re.finditer(r'if \(',s):
        c=close(s,m.end()-1)
        k=re.match(r'\) \{\s*return (true|false|0|1);\s*\}(?:\s*else \{\s*return (true|false|0|1);\s*\}|\s*return (true|false|0|1);)',s[c:])
        if not k: continue
        o=k[2] or k[3]; v=lambda x:x in('1','true')
        if v(k[1])==v(o): continue
        cond=t[m.end():c]
        yield [(m.start(),c+k.end(),'return %s;'%(cond if v(k[1]) else '!(%s)'%cond))]
def f_case(t,s):
    for m in re.finditer(r'\bswitch \(',s):
        o=s.index('{',close(s,m.end()-1)); e=close(s,o,'{','}'); i=o+1; lab=[]; d=0
        while i<e:
            if s[i] in '{(': d+=1
            elif s[i] in '})': d-=1
            elif d==0:
                k=re.compile(r'(?:case\b[^:;{}]*(?:::[^:;{}]*)*|default\s*):(?!:)').match(s,i)
                if k and not re.match(r'\w',s[i-1]): lab.append((k.start(),k.end())); i=k.end(); continue
            i+=1
        seg=[(lab[n][1],lab[n+1][0] if n+1<len(lab) else e) for n in range(len(lab))]
        for n in range(len(lab)-1):
            a=seg[n]; j=n+1
            b=seg[j]; w=lambda x:re.sub(r'\s+',' ',s[x[0]:x[1]]).strip()
            A=w(a)
            if not A: continue
            while j<len(seg)-1 and not w(seg[j]): j+=1
            b=seg[j]
            if A!=w(b) or '\1' in A and re.sub(r'\s+','',t[a[0]:a[1]])!=re.sub(r'\s+','',t[b[0]:b[1]]): continue
            if not re.search(r'(break|return[^;]*|continue);\s*\}?$',A): continue
            if 'default' in s[lab[n][0]:lab[n][1]]+s[lab[n+1][0]:lab[n+1][1]] and A=='break;': pass
            tail=re.search(r'\s*$',t[a[0]:a[1]])
            yield [(a[0],a[1],tail[0])]
def f_copy(t,s):
    for m in re.finditer(r'\n[ ]+(?:const )?[A-Za-z_]\w*(?: \*| &| )(\w+) = (\w+);(?=\n)',s):
        v,x=m[1],m[2]
        if re.match(r'\d|true|false|NULL|[A-Z][A-Z0-9_]+$|g_|m_[A-Z]',x): continue
        a=s.rfind('\n}\n',0,m.start())+1; e=s.find('\n}\n',m.end())
        ed=[(m.start(),m.end(),'')]+[(k.start(),k.end(),x) for k in re.finditer(r'(?<![\w.])(?<!->)%s\b'%re.escape(v),s[:e]) if k.start()>m.end()]
        yield ed
K={'bool':f_bool,'ret':f_ret,'case':f_case,'copy':f_copy}
def apply(t,eds):
    l=sorted({x for e in eds for x in e},reverse=True); last=len(t)+1
    for a,b,r in l:
        if b>last: return None
        t=t[:a]+r+t[b:]; last=a
    return t
def go(a):
    kind,f=a; raw=h.rd(f); crlf='\r\n' in raw; t=raw.replace('\r\n','\n'); s=blank(t)
    E=list(K[kind](t,s)); ok=[]; res=[None]*len(E)
    if not E: return f,[],None
    fin=lambda x:x.replace('\n','\r\n') if crlf else x
    def solve(ix):
        n=apply(t,[E[i] for i in ok+ix])
        r='overlap' if n is None else h.test(f,fin(n))
        if not r:
            ok.extend(ix)
            for i in ix: res[i]=''
        elif len(ix)==1: res[ix[0]]=r
        else: solve(ix[:len(ix)//2]); solve(ix[len(ix)//2:])
    try: solve(list(range(len(E))))
    except Exception as x: return f,[['EXC',repr(x)[:200],'','','?']],None
    out=[]
    for i,e in enumerate(E):
        a,b,r=e[0]; ln=t.count('\n',0,a)+1
        out.append([kind,ln,t[a:b].strip()[:300],r.strip()[:300],res[i]])
    return f,out,fin(apply(t,[E[i] for i in ok])) if ok else None
if __name__=='__main__':
    wr='--write' in sys.argv; A=[x for x in sys.argv[1:] if x!='--write']; kind=A[0]
    fs=A[1:] or [os.path.relpath(os.path.join(d,x),'/work') for d,_,l in os.walk('/work/src') for x in l if x.endswith('.cpp')]
    fs=sorted((f for f in fs if f not in SKIP or A[1:]),key=lambda f:-os.path.getsize('/work/'+f)); J={}; same=diff=0
    with h.pool(8) as p:
        for f,out,n in p.imap_unordered(go,[(kind,f) for f in fs]):
            if out: J[f]=out; json.dump(J,open('/work/scratch/au/%s.json'%kind,'w'),indent=0)
            for o in out:
                if o[4]: diff+=1
                else: same+=1
            if wr and n is not None: open('/work/'+f,'w',encoding='utf8',newline='').write(n)
    print(kind,len(J),'files,',same,'the same,',diff,'not')
