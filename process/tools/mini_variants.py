#!/usr/bin/env python3
"""Thousands of forms of one small function in a minute (about 250 per second), for a function that only needs a few declarations.

    from mini_variants import comp, norm, run          (a script in scratch/, sys.path with process/tools)
    pre = 'struct WORK { ... }; extern WORK Work;'     the declarations the function needs, nothing else
    run(pre, [(name, text of the whole function), ...], func='SdeRnd', target=[lines], top=12)

run() compiles 20 forms per file (each in a namespace of its own), groups them by their code and prints the groups, the nearest to `target` first.
`target` is the text of the game in the words of norm(): compile the best form with comp(), take norm() of it and change the lines that differ.
FL are the flags of the sound code: change them for other files. It does not see the `nop` of an alignment; the last word is always tools/try.py.
"""
import sys,os,re,subprocess,collections,difflib
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, 'tools')
import compiler_copy
CC=compiler_copy.cc1plus()
FL=0
FL='-O2 -G0 -fno-exceptions -g0 -fno-byte-bool'.split()
def norm(t):
    o=[]
    for l in t.split('\n'):
        l=l.split('#')[0].strip()
        if not l or l.startswith('.') and True: continue
        if l.endswith(':'): continue
        l=re.sub(r'\s+',' ',l)
        l=re.sub(r'\$L\d+','L',l)
        l=l.replace('0x000000ff','0x00ff')
        o.append(l)
    return o
def comp(src,tag):
    p='build/mini_%s'%tag
    open(p+'.i','w').write(src)
    r=subprocess.run(['wibo',CC,'-quiet']+FL+[p+'.i','-o',p+'.s'],capture_output=True)
    if r.returncode: return None,r.stderr.decode()[-300:]
    return open(p+'.s').read(),''
def run(pre,vs,func,target,top=12,B=20):
    # vs: list of (name, body); each body defines func; rename to func__N
    batches=[vs[i:i+B] for i in range(0,len(vs),B)]
    res={}
    def one(a):
        i,b=a
        src=pre+'\n'.join('namespace N%d {\n%s\n}'%(j,x[1]) for j,x in enumerate(b))
        s,e=comp(src,i)
        if s is None:
            for j,x in enumerate(b):
                s,e=comp(pre+x[1],'%d_%d'%(i,j))
                res[x[0]]=norm(body(s)) if s else ['ERR '+e]
            return
        parts=re.split(r'(?m)^\s*\.ent\s+(\S+)',s)
        d={}
        for k in range(1,len(parts),2):
            m=re.search(r'N(\d+)',parts[k])
            if m and func in parts[k]: d[int(m.group(1))]=parts[k+1].split('.end')[0]
        for j,x in enumerate(b): res[x[0]]=norm(d.get(j,'')) 
    def body(s): return s[s.index('.ent'):].split('.end')[0]
    with ThreadPoolExecutor(12) as ex: list(ex.map(one,enumerate(batches)))
    g=collections.defaultdict(list)
    for n,b in vs: g[tuple(res[n])].append(n)
    def score(t): return difflib.SequenceMatcher(None,target,list(t),autojunk=False).ratio()
    out=sorted(g.items(),key=lambda x:-score(x[0]))
    for t,n in out[:top]:
        print('== %.3f x%d %s'%(score(t),len(n),' '.join(n[:4])))
        print('   '+' ; '.join(t))
    print(len(vs),'variants',len(g),'texts')
    return g
