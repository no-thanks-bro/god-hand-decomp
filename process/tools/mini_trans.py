"""Forms of setTransImage (Quaternion_2), 250 to 1000 per second: mini_variants.py with the macros and types of the real file, and the game's text as the target.

    import mini_trans as h          (a script in scratch/, sys.path with process/tools; run it through tools/dk.sh)
    h.run([(name, text of the whole function), ...], top=10, show=10)     the best texts first, each with its first differences

The target is the parked form without its result (99.21%), with the one li moved to its place. For another function change `types`, `parked`, target().
"""
import sys,re,os,subprocess,collections,difflib,itertools,random
sys.path[:0]=['process/tools','tools']
import mini_variants as M
from concurrent.futures import ThreadPoolExecutor
M.FL='-O2 -G0 -fno-exceptions -fbyte-bool -mvu0-use-vf0-vf15 -g'.split()
src=open('src/Quaternion_2.cpp').read()
def grab(a,b): 
    i=src.index(a); return src[i:src.index(b,i)]
types=grab('/* the registers of a transfer','/* the pieces of a GP_TRANS')
parked=open('process/parked/Quaternion_2/setTransImage__FP13GP_TEX_PACKETiUiiiiPUc.cpp').read()
macro=parked[parked.index('/* how many bytes'):parked.index('u64 setTransImage')].replace('goto end;','return;')+grab('/* the pieces of a GP_TRANS','/* the start of all packets with a texture')
PRE='#include "types.h"\n#include "packet.h"\n#include "libgraph.h"\n'+types+'struct GP_TEX_PACKET { GP_TRANS image; GP_TRANS clut; };\n'+macro
BASE=re.sub(r'(?s)^u64 (.*)        u64 mode = [^\n]*\n(.*)        return SCE_GS_TEXFLUSH;\n    \}\nend:;\n', r'void \1\2    }\n', parked[parked.index('u64 setTransImage'):]).replace(' | mode;', ' | (u64)SCE_GIF_IMAGE << 58;')
def cpp(t,tag):
    p='build/ti_%s'%tag
    open(p+'.cpp','w').write(t)
    r=subprocess.run('cpp -P -undef -nostdinc -I include -D__GNUC__=2 -D__GNUG__=2 -D__cplusplus -D__GNUC_MINOR__=95 -Dmips -DR5900 -D__mips__ -D__R5900__ -D__mips=3 -D__LANGUAGE_C -D__SIZE_TYPE__=unsigned -D__PTRDIFF_TYPE__=int'.split()+['-x','c',p+'.cpp'],capture_output=True)
    return re.sub(r'(?m)^#pragma interface.*$','',r.stdout.decode()),r.stderr.decode()
HEAD,err=cpp(PRE,'pre%d'%os.getpid())
DEF=subprocess.run('cpp -P -dM -undef -nostdinc -I include -D__cplusplus -D__GNUC__=2 -x c build/ti_pre%d.cpp'%os.getpid(),shell=True,capture_output=True).stdout.decode()
def comp(body,tag):
    s,e=cpp(DEF+body,tag)
    return M.comp(HEAD+s,'ti%s'%tag)
def text(s):
    r={}
    for m in re.finditer(r'(?s)\.ent\s+(\S+)(.*?)\.end',s): r[m[1]]=M.norm(m[2])
    return r
def target():
    s,e=comp(BASE,'t%d'%os.getpid())
    if not s: sys.exit(e)
    if '--show' in sys.argv: print(s[:300]); print(s[-1500:])
    t=list(text(s).values())[0]
    i=max(k for k,l in enumerate(t) if re.match(r'd?li \$2,.*(63|3f)',l))
    l=t.pop(i)
    j=max(k for k,x in enumerate(t) if re.match(r'd?li \$20,.*(14|e)\b',x))
    t.insert(j+1,l)
    return t
T=target()
def run(vs,top=10,B=16,show=6):
    """vs: list of (name, body)"""
    pid=os.getpid(); bs=[vs[i:i+B] for i in range(0,len(vs),B)]; res={}; errs=collections.Counter()
    def one(a):
        i,b=a; tag='%d_%d'%(pid,i)
        s,e=comp('\n'.join('namespace N%dN {\n%s\n}'%(j,x[1]) for j,x in enumerate(b)),tag)
        if s is None:
            for j,x in enumerate(b):
                s,e=comp('namespace N%dN {\n%s\n}'%(j,x[1]),tag)
                if s is None: errs[re.sub(r'^.*?:\d+:','',e.strip().split('\n')[-1])[:150]]+=1; continue
                for k,v in text(s).items():
                    if 'setTrans' in k: res[x[0]]=v
        else:
            for k,v in text(s).items():
                m=re.search(r'N(\d+)N',k)
                if 'setTrans' in k: res[b[int(m[1])][0]]=v
        for x in ('build/ti_%s.cpp','build/mini_ti%s.i','build/mini_ti%s.s'):
            try: os.unlink(x%tag)
            except OSError: pass
    with ThreadPoolExecutor(12) as ex: list(ex.map(one,enumerate(bs)))
    g=collections.defaultdict(list)
    for n,t in res.items(): g[tuple(t)].append(n)
    out=[]
    for t,n in g.items():
        out.append((sum(b.size for b in difflib.SequenceMatcher(None,T,list(t),autojunk=False).get_matching_blocks())/max(len(T),len(t)),t,n))
    out.sort(key=lambda x:-x[0])
    print(len(vs),'forms',len(g),'texts; errors',errs.most_common(3))
    for s,t,n in out[:top]:
        print('%.4f x%d %s'%(s,len(n),str(n[0])))
        if show and s<1:
            d=[l for l in difflib.unified_diff(T,list(t),lineterm='',n=0) if not l.startswith(('@@','---','+++'))]
            print('     '+(' ; '.join(d[:show]))[:show*40])
        if s==1: print('*** MATCH')
    return out
if __name__=='__main__':
    print(err[:300]); print(len(T)); print('\n'.join(T[60:110]))
    run([('base',BASE)])
