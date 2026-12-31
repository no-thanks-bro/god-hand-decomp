#!/usr/bin/env python3
"""The short form of a draft of em_tail.py: em_flat.py IN OUT

K 02 03: = case OBJ_ID_EM02: ..   KND = m_EmKind   DSQ = m_TgtDistSq   LEVEL = getGameLevel()   RND = irand()   EMM = g_EmManage   LV(a,b,c,d) = by level 1, 2, 3 and 4, 5
G19; = setRno(this, 0, 19, 0, 0); return 1;   G7,1; m_Rno3 = 1   S21; = the same with setAttackWait(100, 30)   T, U23,300; = with field_0x16e0 = 300   R0 UNLESS x = if (!x) return 0;
"""
import re,sys
L=[l for l in open(sys.argv[1]).read().split('\n')]
# parse
class N: pass
def parse(i,end):
    """list of statements until a closing line; returns (list, i)"""
    out=[]
    while i<len(L):
        s=L[i].strip()
        if not s: i+=1; continue
        if s.startswith('}'): return out,i
        if s.endswith('{'):
            n=N(); n.parts=[]
            h=s
            while True:
                b,i=parse(i+1,1); n.parts.append((h,b)); s=L[i].strip()
                if s.endswith('{'): h=s[1:].strip(); continue
                break
            out.append(n); i+=1; continue
        out.append(s); i+=1
    return out,i
i=next(k for k,l in enumerate(L) if l.endswith('{'))+1
body,_=parse(i,1)
def islab(s): return isinstance(s,str) and (re.match(r'(case .*|default):$|block_\w+:$',s))
def merge(b):
    """if (c) {A; ends} return 0;  ->  the guard first"""
    return b
def term(b):
    if not b: return False
    x=b[-1]
    if isinstance(x,str): return bool(re.match(r'(return|goto|break)\b',x))
    if x.parts[0][0].startswith('if') and x.parts[-1][0]=='else {': return all(term(p[1]) for p in x.parts)
    return False
def neg(c):
    m=re.match(r'^!\(([^()]*)\)$',c)
    if m: return m.group(1)
    if re.match(r'^!\S+\([^()]*\)$',c) or re.match(r'^!\w+$',c): return c[1:]
    if '&&' not in c and '||' not in c:
        if '==' in c: return c.replace('==','!=')
        if '!=' in c: return c.replace('!=','==')
        if re.match(r'^[\w>.\-\[\]]+(\([^()]*\))?$',c): return '!'+c
    return '!(%s)'%c
def flat(b,tail):
    """tail: behind b is the end of the function with return 0"""
    out=[]
    if b and b[-1]=='return RR0();':
        b=b[:-1]; tail=True
        if not b or term(b): 
            if not b: return ['R0;']
    for k,s in enumerate(b):
        last=k==len(b)-1
        if isinstance(s,str): out.append(s); continue
        h=s.parts[0][0]
        if h.startswith('if'):
            # else behind a body that ends
            parts=[(q,p) for q,p in s.parts]
            if last and tail and len(parts)==1 and True:
                c=re.match(r'^if \((.*)\) \{$',h)
                c=c.group(1) if c else h[3:-2]
                out.append('if (%s) {R0;}'%neg(c)); out+=flat(parts[0][1],True); continue
            if len(parts)>1 and all(term(p) for q,p in parts[:-1]) :
                n=N(); 
                for q,p in parts[:-1]:
                    n=N(); n.parts=[(q.replace('else if','if'),flat(p,last and tail))]; out.append(n)
                q,p=parts[-1]
                if q=='else {': out+=flat(p,last and tail)
                else: n=N(); n.parts=[(q.replace('else if','if'),flat(p,last and tail))]; out.append(n)
                continue
            n=N(); n.parts=[(q,flat(p,last and tail)) for q,p in parts]; out.append(n)
        elif h.startswith('switch'):
            # each case is a list of its own
            p=s.parts[0][1]; seg=[]; cur=[]
            for x in p:
                if islab(x) and cur and not islab(cur[-1]): seg.append(cur); cur=[]
                cur.append(x)
            if cur: seg.append(cur)
            r=[]
            for q,x in enumerate(seg):
                lab=[y for y in x if islab(y)]; rest=[y for y in x if not islab(y)]
                t=last and tail and (q==len(seg)-1 or (rest and rest[-1]=='break;'))
                if t and rest and rest[-1]=='break;' : rest=rest[:-1]
                r+=lab+[1]+flat(rest,t)+(['R0;'] if t and not term(rest) else [])+[-1]
            n=N(); n.parts=[(h,r)]; out.append(n)
        else:
            n=N(); n.parts=[(q,flat(p,False)) for q,p in s.parts]; out.append(n)
    return out
def pr(b,d,o):
    for s in b:
        if s==1: d+=1; continue
        if s==-1: d-=1; continue
        if isinstance(s,str): o.append(' '*d+s); continue
        for k,(h,p) in enumerate(s.parts):
            if k: o[-1]=o[-1]; o.append(' '*d+'} '+h)
            else: o.append(' '*d+h)
            pr(p,d+1,o)
        o.append(' '*d+'}')
o=[]; pr(flat(body,True),0,o)
t='\n'.join(o)+'\n'
def sub(a,b,f=0):
    global t
    t=re.sub(a,b,t,flags=re.M|f)
sub(r'(?:^ *case OBJ_ID_EM\w\w:\n)+',lambda m:re.match(' *',m.group(0)).group(0)+'K '+' '.join(re.findall(r'EM(\w\w)',m.group(0)))+':\n')
sub(r'return RR([01])\(\);',r'R\1;')
sub(r'setRno\(this, 0, (\w+), 0, 0\);\n *R1;',r'G\1;'); sub(r'setRno\(this, 0, (\w+), 0, (\w+)\);\n *R1;',r'G\1,\2;')
sub(r'\{\n *(\S[^\n{}]{0,60};)\n *\}$',r'{\1}')
sub(r':\n *(\S[^\n{}]{0,40};)\n(?= *(?:K|case|default|\}))',r': \1\n')
for a,b in (('m_TgtDistSq','DSQ'),('CoreSave.getGameLevel()','LEVEL'),('m_EmKind','KND'),('g_EmManage','EMM'),('m_BackAngAbs','BANG'),('irand()','RND'),('field_0x16e0','F16e0'),('OBJ_ID_',''),('*Getplayer()->m_pPos','PLPOS'),('setAttackWait','SAW')): t=t.replace(a,b)
sub(r' (?=\n)|^\s*\n',''); sub(r'0\.5235988f|PI / 6\.0f','PI6'); sub('0.7853982f|PI / 4.0f','PI4'); sub('1.0471976f|PI / 3.0f','PI3'); sub('2.3561945f','PI34'); sub('PI / 2.0f|1.5707964f','PI2')
sub(r'^ *(temp_\w+) = (LEVEL|KND|RND.*);\n( *switch \()\1\)',r'\3\2)')
sub(r'switch \(LEVEL\) \{\n *default:\n *(\w+) = (.*?);\n *break;\n *case 2:\n *\1 = (.*?);\n *break;\n *case 3:\n *\1 = (.*?);\n *break;\n *case 4:\n *\1 = (.*?);\n *break;\n *case 5:\n *\1 = (.*?);\n *break;\n *\}',r'\1 = LV5(\2, \3, \4, \5, \6);')
sub(r'switch \(LEVEL\) \{\n *default:\n *(\w+) = (.*?);\n *break;\n *case 2:\n *\1 = (.*?);\n *break;\n *case 3:\n *case 4:\n *\1 = (.*?);\n *break;\n *case 5:\n *\1 = (.*?);\n *break;\n *\}',r'\1 = LV(\2, \3, \4, \5);')
sub(r'^( *)temp_f0\w* = (.*);\n *(var_\w+) = temp_f0\w*;\n *if \(temp.*$',r'\1\3 = ABS(\2);')
sub(r'^( *)(var_f\d+\w*) = (Turn_dest.*);\n *if \(\2 < 0.0f\) .*$',r'\1\2 = ABS(\3);')
sub(r'^( *)m_Rno1 = (\w+);\n((?:.*\n){0,3}?) *m_Rno3 = (\w+);\n *m_Rno0 = 0;\n *m_Rno2 = 0;\n *R1;',r'\3\1G\2,\4;')
sub('return RR0','R0');
sub(r'(?<![\w.])0x([0-9A-Fa-f]{1,3})\b',lambda m:str(int(m.group(1),16)))
for _ in range(2):
    sub(r'^( *)m_Rno0 = 0;\n *m_Rno2 = 0;\n *m_Rno3 = 0;\n((?:(?! *m_Rno).*\n){0,3}?) *m_Rno1 = (\w+);\n *SAW\(100, 30\);\n((?:(?! *R1).*\n){0,2}?) *R1;',r'\2\4\1S\3;')
    sub(r'^( *)m_Rno0 = 0;\n *m_Rno2 = 0;\n *m_Rno3 = 0;\n((?:(?! *m_Rno).*\n){0,3}?) *m_Rno1 = (\w+);\n *SAW\((.*?)\);\n((?:(?! *R1).*\n){0,2}?) *R1;',r'\2\4\1S\3 SAW(\4);')
    sub(r'^( *)F16e0 = (\w+);\n *m_Rno1 = (\w+);\n *m_Rno0 = 0;\n *m_Rno2 = 0;\n *m_Rno3 = 0;\n *R1;',r'\1T\3,\2;')
    sub(r'^( *)m_Rno0 = 0;\n *m_Rno1 = (\w+);\n *m_Rno2 = 0;\n *m_Rno3 = 0;\n *F16e0 = (\w+);\n *R1;',r'\1U\2,\3;')
    sub(r'^( *)m_Rno1 = (\w+);\n *m_Rno3 = (\w+);\n *m_Rno0 = 0;\n *m_Rno2 = 0;\n *F16e0 = (\w+);\n *R1;',r'\1U\2/\3,\4;')
    sub(r'^( *)F16e0 = (\w+);\n *G(\w+);',r'\1T\3,\2;')
sub(r'^( *)goto (block_\w+);\n *\2:',r'\1\2:')
sub(r'^ *block_\w+:(?= goto)','~'); 
sub(r'M2C_ERROR\(/\* unknown instruction: (.*?) \*/\);',r'#\1')
sub(r'\n *#',' #'); sub(r'^( *)if \(sp != &sp10\) \{\n.*\n.*\n.*\n *\}',r'\1COPY')
sub(r'\{\n *(\S[^\n{}]{0,60};)\n *\}$',r'{\1}'); sub(r':\n *(\S[^\n{}]{0,40};)\n(?= *(?:K|case|default|\}))',r': \1\n')
sub(r'\bunkF0\b','m_pPos')
lab=set(re.findall(r'goto (block_\w+)',t))
t=re.sub(r'^ *(block_\w+):\n',lambda m:m.group(0) if m.group(1) in lab else '',t,flags=re.M)
sub(r'^( *)\} else \{\n( *)(switch[^\n]*)',r'\1} else \3')
sub(r'\(u32\) \(KND - 592\) < 2U','KIN(50,51)'); sub(r'\(u32\) \(KND - 528\) < 2U','KIN(10,11)'); sub(r'\(u32\) \(KND - 532\) < 2U','KIN(14,15)')
sub(r'\(\(\(s16\) m_HpMax \+ \(\(u32\) \(m_HpMax << (?:16|0x10)\) >> (?:31|0x1F)\)\) >> 1\)','m_HpMax/2')
sub(r'if \(!\(DSQ > (\S+?)f?\)\) \{R0;\}\n *if \(!\(DSQ < (\S+?)f?\)\) \{R0;\}',r'R0 UNLESS \1<DSQ<\2')
sub(r'if \(!\((.*)\)\) \{R0;\}',r'R0 UNLESS \1'); sub(r'^( *)R0 UNLESS (.*)\n *R0 UNLESS ',r'\1R0 UNLESS \2 ; '); sub(r'^( *)R0 UNLESS (.*)\n *R0 UNLESS ',r'\1R0 UNLESS \2 ; ')
sub(r'\(DSQ > (\S+?)f?\) && \(DSQ < (\S+?)f?\)',r'\1<DSQ<\2')
sub(r'if \(\(\(RND % 3U\) == 0\) \|\| \(m_Flag2 & 2048\)\)','if (RND3||F800)'); sub('m_Flag2 &= 0xFFFFF7FF;','CLR800;'); sub(r'(\d)\.0f\b',r'\1f')
open(sys.argv[2],'w').write(t)
