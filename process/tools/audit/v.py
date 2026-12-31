"""v.py EDITS.py: V=[(file, name, fn or [(old,new[,count])], {header: ...} optional)]"""
import sys,re; sys.path.insert(0,'/work/scratch/au'); import h
ns={'re':re}; exec(open(sys.argv[1],encoding='utf8').read(),ns); V=ns['V']
def ed(t,e):
    crlf='\r\n' in t; t=t.replace('\r\n','\n')
    if callable(e): n=e(t)
    else:
        n=t
        for x in e:
            c=n.count(x[0]); w=x[2] if len(x)>2 else 1
            if c!=w: return None,'%d times: %r'%(c,x[0][:80])
            n=n.replace(x[0],x[1])
    if n==t: return None,'no change'
    return n.replace('\n','\r\n') if crlf else n,''
def go(i):
    v=V[i]; t,why=ed(h.rd(v[0]),v[2]); H={}
    if t is None: return i,why
    for k,e in (v[3] if len(v)>3 else {}).items():
        H[k],why=ed(h.rd(k),e)
        if why: return i,k+' '+why
    try: return i,h.test(v[0],t,H) or 'SAME'
    except Exception as e: return i,'EXC '+repr(e)[:200]
if __name__=='__main__':
    with h.pool(min(8,len(V))) as p:
        for i,r in p.imap(go,range(len(V))): print('%-28s %-18s %s'%(V[i][0][4:],V[i][1],r[:420]),flush=True)
