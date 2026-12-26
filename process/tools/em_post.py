#!/usr/bin/env python3
"""Second pass over the drafts of em_draft.py, for the states of cEm00: jumps written out, temporaries put in, vectors, the level switches,
motions, names of kinds, of methods (config/symbols) and of members of the player.

    tools/dk.sh python3 process/tools/em_post.py 0x229268 0x226450 ...      one file scratch/f/229268.cpp for each

By hand: grep for `temp_`, `var_`, `goto`, `unk`, `vec`, `SCALAR` (a number times a vector), `*R` (a vector whose pointer m2c lost). Then:
  - a value chosen by a switch is stored in each arm; `m_Rno2++` is the last statement of a case; two equal constants stored in a row: swap them;
  - `if (moveMotion(this)) ..` that stands twice belongs to the next case, and the case in front falls through;
  - what stands behind the switch is often copied into the cases (FLAG2_BEFORE_BLOW): write it once, behind it.
Compile many functions in one file: one call of try.py takes as long for one as for twenty.
"""
import sys,os,glob,subprocess
sys.path.insert(0,'process/tools')
import re,sys,os,glob
def ind(l): return len(l)-len(l.lstrip(' '))
PAIR={}
OFF={}
def pre(t):
    if not OFF:
        o='import re'
        for h in('cModel','cObj','cObjBase','cGameObj','cEmBase','cEm00'):
            x=open('include/%s.h'%h).read()
            if h=='cModel': x=x[x.find('class cModel'):]
            for m in re.finditer(r'^    ([\w ]+?[\s\*]+)(\w+)((?:\[\w+\])*);\s*/\* (0x[0-9A-Fa-f]+)',x,re.M):
                typ,name,arr,o=m.groups(); o=int(o,16); typ=typ.strip()
                if arr: 
                    if arr.count('[')==1 and arr[1:-1].isdigit() and typ in('f32','int','u32'):
                        for k in range(int(arr[1:-1])): OFF.setdefault(o+4*k,'%s[%d]'%(name,k))
                    continue
                if typ=='cVec':
                    for k,c in enumerate('xyzw'): OFF.setdefault(o+4*k,name+'.'+c)
                    OFF[('v',o)]=name
                else: OFF.setdefault(o,name)
    E=r'(?:M2C_ERROR\(/\* unknown instruction: %s \*/\);\n)'
    I=r'^( *)M2C_ERROR\(/\* unknown instruction: '; N=r' \*/\);\n *M2C_ERROR\(/\* unknown instruction: '; Z=r' \*/\);\n'
    A=r'((?:0x\w+)?\(\$\w+\))'
    def nm(a):
        m=re.match(r'(0x\w+)?\(\$sp\)',a)
        if m: return 'sp%X'%int(m.group(1) or '0',16)
        m=re.match(r'0x(580|590|5[0-9a-f]0)\(',a)
        if m: return OFF.get(('v',int(m.group(1),16)),'R'+a)
        return '*R'+re.sub(r'\W','',a)
    def bi(op):
        def f(m):
            i,a,b,c=m.groups(); a,b,c=nm(a),nm(b),nm(c)
            return i+('%s %s= %s;\n'%(a,op,b) if a==c else '%s = %s %s %s;\n'%(c,a,op,b))
        return f
    for op,ins in(('+','vadd'),('-','vsub'),('*','vmul')):
        t=re.sub(I+r'lqc2 \$vf4, '+A+N+r'lqc2 \$vf5, '+A+N+ins+r'\.xyz \$vf4, \$vf4, \$vf5'+N+r'sqc2 \$vf4, '+A+Z,bi(op),t,flags=re.M)
    t=re.sub(I+r'lqc2 \$vf4, '+A+N+r'qmtc2\.ni \$a4, \$vf5'+N+r'vmulx\.xyz \$vf4, \$vf4, \$vf5x'+N+r'sqc2 \$vf4, '+A+Z,lambda m:m.group(1)+('%s *= SCALAR;\n'%nm(m.group(2)) if m.group(2)==m.group(3) else '%s = %s * SCALAR;\n'%(nm(m.group(3)),nm(m.group(2)))),t,flags=re.M)
    t=re.sub(I+r'lqc2 \$vf4, '+A+N+r'sqc2 \$vf4, '+A+Z,lambda m:m.group(1)+'%s = %s;\n'%(nm(m.group(3)),nm(m.group(2))),t,flags=re.M)
    # vectors on the stack
    vs=set(re.findall(r'\bsp[0-9A-F]+\b(?= [-+*]?= (?:[^;]*\*?R|SCALAR|\*))',t))|set(re.findall(r'&(sp[0-9A-F]+)\b',t))
    for v in vs:
        b=int(v[2:],16)
        if not re.search(r'\bsp%X\b'%(b+4),t) and not re.search(r'&%s\b'%v,t): continue
        t=re.sub(r'(?:\(cVec \*\) )?&%s\b'%v,'vec%X'%b,t)
        t=re.sub(r'\b%s\b(?= [-+*]?= (?:sp|\*?R|SCALAR|\*))|(?<== )%s\b(?= [-+*] )'%(v,v),'vec%X'%b,t)
        for k,c in enumerate('xyzw'): t=re.sub(r'\bsp%X\b'%(b+4*k),'vec%X.%s'%(b,c),t)
    t=re.sub(r'^    \? sp\w*;\n','',t,flags=re.M)
    t=re.sub(r'\bsp\b(?!\))|\bsp\b(?=\))','vec0',t)
    # copy: if (p != &v) { M = v.x; p->unk4 = v.y; p->unk8 = v.z; }
    def cp(m):
        i,p,o,p2,v,dst=m.group(1),m.group(2),m.group(3),m.group(4),m.group(5),m.group(6)
        n=OFF.get(('v',int(o,16))) or re.sub(r'\.x$','',dst)
        return '%s%s = %s;\n'%(i,n,v)
    t=re.sub(r'^( *)(temp_\w+) = this \+ (0x\w+);\n *if \((\2) != (vec\w+)\) \{\n *([\w.\[\]]+) = \5\.x;\n *\2->unk4 = \5\.y;\n *\2->unk8 = \5\.z;\n *\}\n',cp,t,flags=re.M)
    t=re.sub(r'SetTgtTurn\(this \+ (0x\w+),',lambda m:'SetTgtTurn(%s,'%OFF.get(('v',int(m.group(1),16)),'this + '+m.group(1)),t)
    t=re.sub(r'sceVu0ApplyMatrix\((\w+), (?:this \+ 0x80|m_Mtx), \1\);',r'\1 *= m_Mtx;',t)
    t=re.sub(r'sceVu0ApplyMatrix\((\w+), Getplayer\(\) \+ 0x80, \1\);',r'\1 *= Getplayer()->m_Mtx;',t)
    # the player in a local, members of objects
    for v in dict.fromkeys(re.findall(r'\b(temp_\w+) = Getplayer\(\);',t)):
        t=re.sub(r'\n    [\w ]+ \**%s;'%v,'',t); t=re.sub(r'\b%s\b'%v,'pPl',t)
    t=re.sub(r'(\bpPl|Getplayer\(\)|\(Getplayer\(\)\))->unk([0-9A-F]+)',lambda m:(m.group(1).strip('(') if 0 else m.group(1).replace('(Getplayer())','Getplayer()'))+'->'+(OFF.get(int(m.group(2),16)) or 'unk'+m.group(2)),t)
    t=t.replace('Sys.unk8 ','Sys.m_Pad[0].m_Push ').replace('Sys.unk0 ','Sys.m_Pad[0].m_On ')
    # a motion chosen in the arms
    def mot(m):
        a,p,b,p2=m.group(1),m.group(2),m.group(3),m.group(4)
        return 'func_002A8578(this, %s, %s,'%(a,b) if p==p2 and p.startswith('temp') else m.group(0)
    for a,p,b in re.findall(r'func_002A8578\(this, \(?((?:var|temp)_\w+) \+ (temp_\w+)\)?, \(?((?:var|temp)_\w+) \+ \2\)?,',t):
        for x in(a,b):
            t=re.sub(r'\b%s = %s->unk(\w+);'%(x,p),lambda m:'%s = m_pData[%d] + (u32)m_pData;'%(x,int(m.group(1),16)//4),t)
            t=re.sub(r'\(?\b%s \+ %s\)?'%(x,p),x,t)
    # it gives nothing back
    for v in dict.fromkeys(re.findall(r'^    +return (var_\w+);',t,flags=re.M)):
        t=re.sub(r'^( *)%s = ((?!%s)[^;\n]*\([^;\n]*);$'%(v,v),r'\1\2;',t,flags=re.M)
        t=re.sub(r'^ *%s = [\w.-]*;\n'%v,'',t,flags=re.M)
        t=re.sub(r'^( *)return %s;'%v,r'\1return;',t,flags=re.M)
        t=re.sub(r'^( *)if \(%s != 0\) \{'%v,r'\1if (field_0x56c) {',t,flags=re.M) if 'field_0x56c' in t else t
    t=re.sub(r'^( *)return ((?!1;|0;)[^;\n]+\([^;\n]*);',r'\1\2;\n\1return;',t,flags=re.M)
    t=re.sub(r'^( *)return [01];',r'\1return;',t,flags=re.M)
    t=re.sub(r'^    default:\n        return;\n(?=    \})','',t,flags=re.M)
    return t
def post(t,addr):
    t=pre(t)
    t=re.sub(r'\n?/\* NOT RELIABLE.*','',t,flags=re.S)
    t=re.sub(r' */\* .*?\*/','',t)
    t=t.replace(' & 0xFFFF, 0)',', 0)').replace('getMotionFlag() & 0xFFFF','getMotionFlag()')
    t=re.sub(r'\bunk104\b','m_Rot.y',t); t=re.sub(r'(?<!>)\bunkF0\b','m_pPos',t); t=t.replace('(Getplayer())->m_Rot.y','Getplayer()->m_Rot.y').replace('Getplayer())->m_Rot','Getplayer()->m_Rot')
    t=t.replace('m_pPos->unk0','m_pPos->x').replace('m_pPos->unk4','m_pPos->y').replace('m_pPos->unk8','m_pPos->z')
    t=re.sub(r'\bfield_0x330\b(?=[ ;)])','field_0x330.x',t)
    t=re.sub(r'\b(\d+)U\b',r'\1',t); t=re.sub(r'\((?:f32|u16|u8|s8|s16)\) (?=[\w(])','',t) 
    t=re.sub(r'\(cVec \*\) &','&',t)
    t=re.sub(r'\bfunc_(002[0-7]\w{4})\(this(, )?',r'func_\1(',t)
    t=re.sub(r'(SeCall\((?:[^,()]*, ){2})this',r'\1*this',t); t=re.sub(r'SeCall\((\d), ',lambda m:'SeCall(%s, '%['SE_BLK_0','SE_BLK_EM','SE_BLK_2'][int(m.group(1))],t); t=re.sub(r'g_CollSolidManage->','g_CollSolidManage.',t)
    t=t.replace('func_00293120(','g_EmManage.func_00293120(')
    L=t.split('\n')
    # goto expansion
    for _ in range(12):
        done=True
        for i,l in enumerate(L):
            m=re.match(r'^(block_\d+):$',l.strip())
            if not m: continue
            lab=m.group(1); body=[]; ok=False
            j=i+1; base=None
            while j<len(L) and len(body)<14:
                s=L[j]
                if re.match(r'^\s*block_\d+:$',s): j+=1; continue
                if s.strip().startswith('goto') and s.strip()!='goto %s;'%lab: body.append(s); ok=True; break
                body.append(s)
                if base is None: base=ind(s)
                if s.strip() in('break;','return;') and ind(s)==base: ok=True; break
                if s.strip()=='}' and ind(s)<base:
                    body.pop()
                    # falls out of the block: go on behind it when what follows is a plain break
                    k=j
                    while k<len(L) and L[k].strip()=='}': k+=1
                    if L[k].strip()in('break;','return;') : body.append(' '*base+L[k].strip()); ok=True
                    break
                j+=1
            g=[k for k,x in enumerate(L) if x.strip()=='goto %s;'%lab]
            if not g:
                del L[i]; done=False; break
            if not ok or base is None: continue
            k=g[-1]; d=ind(L[k])-base
            L[k:k+1]=[' '*max(0,ind(b)+d)+b.strip() for b in body]; done=False; break
        if done: break
    # unreachable after break/return/goto at the same depth
    out=[]
    for l in L:
        if out and l.strip() in('break;','return;') and out[-1].strip() in('break;','return;') and ind(out[-1])==ind(l): continue
        out.append(l)
    L=out
    # propagate temps
    for _ in range(6):
        t='\n'.join(L); ch=False; i=0
        while i<len(L):
            m=re.match(r'^(\s*)((?:temp|var)_\w+) = (.*);$',L[i])
            if m and '?' not in m.group(3):
                v,e=m.group(2),m.group(3); w=re.compile(r'\b%s\b'%v)
                if m.group(2).startswith('var') :
                    # next line(s) in the same block until redefinition
                    j=i+1; n=0
                    while j<len(L) and j<i+3 and ind(L[j])==ind(L[i]) and not re.match(r'^\s*%s = '%v,L[j]):
                        c=len(w.findall(L[j]))
                        if c: n=c; break
                        j+=1
                    if n==1 and j<len(L) and L[j].strip().endswith(';') and (j==i+1 or re.match(r'^\s*(temp|var)_\w+ = [\w.() \[\]+-]*;$',L[i+1])):
                        nx=[k for k in range(j+1,min(len(L),j+3)) if w.search(L[k])]
                        L[j]=w.sub(lambda _:e,L[j]); del L[i]; ch=True; continue
                else:
                    uses=[k for k,x in enumerate(L) if k!=i and w.search(x) and not re.match(r'^\s*[\w ]+[ *]+%s;$'%v,x)]
                    defs=[k for k in uses if re.match(r'^\s*%s = '%v,L[k])]
                    cnt=sum(len(w.findall(L[k])) for k in uses)
                    if not uses and re.match(r'^[\w.>\[\]-]+$',e): del L[i]; ch=True; continue
                    if not defs and cnt==1 and uses[0]==i+1:
                        r=e if re.match(r'^[\w.>\[\]()*-]+(\(.*\))?$',e) or L[i+1].strip()=='switch (%s) {'%v or re.search(r'= %s;$'%v,L[i+1]) or re.search(r'[(,] ?%s[,)]'%v,L[i+1]) else '('+e+')'
                        L[i+1]=w.sub(lambda _:r,L[i+1]); del L[i]; ch=True; continue
                    pure=re.match(r'^(this->)?[\w.\[\]]+$',e)
                    if not defs and pure and uses and max(uses)<=i+5 and min(uses)>i:
                        # not across a store to the same place before the last use
                        st=[k for k in range(i+1,max(uses)) if re.match(r'^\s*%s = '%re.escape(e),L[k])]
                        if not st:
                            for k in uses: L[k]=w.sub(lambda _:e,L[k])
                            del L[i]; ch=True; continue
            i+=1
        if not ch: break
    t='\n'.join(L)
    t=re.sub(r'^( *)(\S+) = \(?\2 ([-+|&*]) (.*?)\)?;$',lambda m:m.group(1)+(m.group(2)+m.group(3)*2 if m.group(3)in'+-' and m.group(4)=='1' else m.group(2)+' '+m.group(3)+'= '+m.group(4))+';',t,flags=re.M)
    t=re.sub(r'(\w[\w\[\]().>-]*) != 0\)',lambda m:m.group(1)+')' ,t) if 0 else t
    t=re.sub(r'if \((moveMotion\(this\)|m_WorkI\[\d\]|setNextAttack\(\)|m_IsAttackHit) != 0\)',r'if (\1)',t)
    t=re.sub(r'if \((m_WorkTime\[\d\])\)',r'if (\1)',t)
    # scaleTurnTime
    def sw(m):
        b=m.group(0)
        if all(x in b for x in('* 0.75f)','* 0.8f)','* 0.9f)')) and b.count('m_WorkI[0]')==6 and b.count('* ')==3: return m.group(1)+'scaleTurnTime();'
        return b
    t=re.sub(r'^( *)m_WorkI\[(\d)\] = m_WorkI\[\2\] \* ([\d.]+f);',r'\1m_WorkI[\2] = (int)(m_WorkI[\2] * \3);',t,flags=re.M)
    t=re.sub(r'^( *)m_WorkI\[(\d)\] \*= ([\d.]+f);',r'\1m_WorkI[\2] = (int)(m_WorkI[\2] * \3);',t,flags=re.M)
    t=re.sub(r'^( *)switch \(CoreSave\.getGameLevel\(\)\) \{\n(?:(?!^\1\}).*\n)*\1\}',sw,t,flags=re.M)
    # motions
    t=re.sub(r'func_002A8578\(this, ([^;]*?), ([^,;]*?), (\w+), (\w+(?:\(\))?), 0, ([^;,]*)\);',r'SetMotion(this, \1, \2, \3, \5, \4, 0);',t)
    fl=set(re.findall(r'\b(temp_\w+) = getMotionFlag\(\);',t))
    for v in fl: t=re.sub(r'\b%s\b'%v,'flag',t)
    for a,b in re.findall(r'SetMotion\(this, ((?:temp|var)_\w+), (\w+),',t): t=re.sub(r'\b%s\b'%a,'motion',t); t=re.sub(r'\b%s\b'%b,'seq',t)
    for b in re.findall(r'SetMotion\(this, m_pData\[\d+\] \+ \(u32\)m_pData, ((?:temp|var)_\w+),',t): t=re.sub(r'\b%s\b'%b,'seq',t)
    for k,(a,b) in enumerate(re.findall(r'SetMotion\(this, \(?((?:var|temp)_\w+) \+ m_pData\)?, \(?((?:var|temp)_\w+) \+ m_pData\)?,',t)):
        for x,y in((a,'motion'),(b,'seq')):
            t=re.sub(r'\b%s = m_pData->unk(\w+);'%x,lambda m:'%s = m_pData[%d] + (u32)m_pData;'%(y,int(m.group(1),16)//4),t)
            t=re.sub(r'\(?\b%s \+ m_pData\b\)?'%x,y,t)
    # Turn_dest block
    t=re.sub(r'^( *)((?:temp|var)_\w+) = Turn_dest\((?:temp_\w+|\*?m_pPos), (.*)\);$',r'\1\2 = Turn_dest(*m_pPos, \3);',t,flags=re.M)
    def two(m): return '%s%s += %s;\n%s%s = Adjust_theta(%s);'%(m.group(1),m.group(3),m.group(4),m.group(1),m.group(3),m.group(3))
    t=re.sub(r'^( *)(temp_\w+) = (\S+) \+ (\w+);\n *\3 = \2;\n *\3 = Adjust_theta\(\2\);',two,t,flags=re.M)
    t=re.sub(r'^ *(temp_\w+) = m_pPos;\n(?=(.*\n)*?.*Turn_dest\(\*m_pPos)','',t,flags=re.M) if len(re.findall(r'\btemp_\w+ = m_pPos;',t)) else t
    # weapon
    t=re.sub(r'\n    default:\n    \}','\n    }',t)
    # trailing returns
    L=t.split('\n'); i=0
    while i<len(L):
        if L[i].strip()=='return;':
            j=i+1; ok=True
            while j<len(L):
                s=L[j].strip()
                if s in('}','','break;'): j+=1; continue
                if s.startswith('} else') :
                    d=ind(L[j]); j+=1
                    while j<len(L) and not (ind(L[j])==d and L[j].strip()=='}'): j+=1
                    continue
                ok=False; break
            if ok: del L[i]; continue
        i+=1
    t='\n'.join(L)
    # declarations
    body=t[t.find('\n\n')+2:] if '\n\n' in t else t
    head=t[:t.find('\n\n')] if '\n\n' in t else ''
    decl=[]
    ty={'s32':'int','void *':'u32 '}
    for l in head.split('\n')[1:]:
        m=re.match(r'^ *(.+?[ *]+)(\w+);$',l)
        if m and re.search(r'\b%s\b'%m.group(2),body) and m.group(2) not in('flag','motion','seq'):
            decl.append('    %s%s;'%(m.group(1).replace('s32','int'),m.group(2)))
    for v,tt in(('seq','u32'),('motion','u32'),('flag','u16')):
        if re.search(r'\b%s\b'%v,body): decl.insert(0,'    %s %s;'%(tt,v))
    vs=sorted(set(re.findall(r'(?<!un)\b(sp[0-9A-F]{2,3})\b',body)))
    h='void cEm00::func_00%s() {'%addr
    for v in sorted(set(re.findall(r'\bvec[0-9A-F]+\b',body))): decl.insert(0,'    cVec %s;'%v)
    if re.search(r'\bpPl = ',body): decl.insert(0,'    cPlBase *pPl;')
    return h+'\n'+'\n'.join(decl)+('\n\n' if decl else '')+body.rstrip()+'\n'
ids={}
v=-1
for l in re.sub(r'/\*.*?\*/','',open('include/objId.h').read(),flags=re.S).split('\n'):
    m=re.match(r'^\s*(OBJ_ID_\w+)\s*(?:=\s*(\w+))?\s*,?\s*$',l)
    if m:
        v=int(m.group(2),0) if m.group(2) else v+1
        ids.setdefault(v,m.group(1))
SYM={}
for f in glob.glob('config/symbols/*.csv'):
    for l in open(f):
        q=l.strip().split(',')
        if len(q)>2 and q[0]=='main' and '__' in q[2]:
            m=re.match(r'^(\w+?)__(F|C?\d+)(.*)$',q[2])
            if m and not m.group(1).startswith('func_'): SYM[int(q[1],16)]=(m.group(1),(m.group(2)!='F') and re.sub(r'\d','',(m.group(2)[-1:]+m.group(3))[1 if m.group(2)!='F' else 0:])[:9])
def nm(n):
    n=int(n,0); return ids.get(n,'(eObjId)0x%X'%n)
def callnames(t):
    def f(m):
        a=int(m.group(1),16); x=SYM.get(a)
        if not x: return m.group(0)
        n,meth=x
        if not meth: return n+'('
        # first argument
        i=m.end(); d=0; j=i
        while j<len(t):
            c=t[j]
            if c in '([': d+=1
            elif c in ')]':
                if d==0: break
                d-=1
            elif c==',' and d==0: break
            j+=1
        arg=t[i:j]
        return '\x01%s\x02'%n if 0 else n+'\x01'
    # by hand: position dependent
    out='';k=0
    for m in re.finditer(r'\bfunc_(00\w{6})\(',t):
        a=int(m.group(1),16); x=SYM.get(a)
        if not x or m.start()<k: continue
        n,meth=x; out+=t[k:m.start()]; i=m.end()
        if meth is False: out+=n+'('; k=i; continue
        d=0;j=i
        while j<len(t):
            c=t[j]
            if c in '([': d+=1
            elif c in ')]':
                if d==0: break
                d-=1
            elif c==',' and d==0: break
            j+=1
        arg=t[i:j].strip(); arg=re.sub(r'^\((?:void|\w+) \*\) ?','',arg)
        if t[j]==',': j+=1; j+= t[j]==' '
        if meth.startswith('cEmManage'): pre='g_EmManage.'
        elif re.match(r'^(0x\w+|\d+)$',arg): out+=n+'('+nm(arg); k=j if t[j]==')' else j-2; continue
        elif arg=='this': pre=''
        elif arg.startswith('&'): pre=arg[1:]+'.'
        elif arg.startswith('this + '): pre='/*'+arg+'*/->'
        elif not arg: pre='?->'
        else: pre=(arg if re.match(r'^[\w.>\[\]()-]+$',arg) else '('+arg+')')+'->'
        out+=pre+n+'('; k=j
    return out+t[k:]
def fin(t):
    for _ in range(3): t=callnames(t)
    t=t.replace('->unk2FE','->m_Id').replace('->unkF0','->m_pPos').replace('pPl->setCatched(','((pl00 *)pPl)->setCatched(')
    t=re.sub(r'((?:->m_Id|m_Id) (?:[=!<>]=?) )(0x[23]\w\w)\b',lambda m:m.group(1)+nm(m.group(2)),t)
    t=re.sub(r'(field_0x56e--;\n *)\*R\w+ \+= \*R\w+;',r'\1*m_pPos += pPl->field_0x550;',t)
    t=re.sub(r'func_002A8608\(this, (0x\w+), (\w+), (\w+), (\w+), (\w+)\)',lambda m:'SetMotionEffect(this, (eEffDataType)%d, (eEffId)%s, %s, (eEspEraseMode)%s, %s)'%(int(m.group(1),0),m.group(2),m.group(3),m.group(4),m.group(5)),t)
    t=re.sub(r'func_0026AA30\((?:this, )?(0x\w+)\)',lambda m:'createWeapon(%s)'%nm(m.group(1)),t)
    t=re.sub(r'(func_0026B240\([^,]*, |func_0026AB20\([^,]*, )(0x\w+)',lambda m:m.group(1)+nm(m.group(2)),t)
    t=re.sub(r'((?:field_0x564|m_Id|case) (?:(?:[=!]=) )?)(0x[23]\w\w)\b',lambda m:m.group(1)+nm(m.group(2)),t)
    t=re.sub(r'm_pData->unk([0-9A-F]+) \+ m_pData',lambda m:'m_pData[%d] + (u32)m_pData'%(int(m.group(1),16)//4),t)
    def rn(m):
        ls=[x.strip() for x in m.group(0).strip('\n').split('\n')]; d=dict(re.match(r'(m_Rno\d) = (.*);',x).groups() for x in ls)
        if len(d)<4: return m.group(0)
        n=lambda x:str(int(x,0)) if re.match(r'^(0x)?[0-9A-F]+$',x) else x
        i=re.match(' *',m.group(0).lstrip('\n')).group(0)
        return i+'setRno(%s);\n'%', '.join(n(d['m_Rno%d'%k]) for k in range(4))
    t=re.sub(r'(?:^ *m_Rno\d = [^;\n]*;\n){4}',rn,t,flags=re.M)
    t=re.sub(r'^( *)(SetMotion\(.*)getMotionFlag\(\)(.*)$',r'\1flag = getMotionFlag();\n\1\2flag\3',t,flags=re.M)
    if 'flag = getM' in t and 'u16 flag;' not in t: t=t.replace(' {\n',' {\n    u16 flag;\n',1)
    t=re.sub(r'\((\w[\w>\[\].-]*) != (?:0|NULL)\)',r'(\1)',t)
    t=re.sub(r'\(([\w]+\([^()]*\)) != (?:0|NULL)\)',r'(\1)',t)
    t=re.sub(r'\(\(([^()|&]*(?:\([^()]*\))?)\) (&&|\|\|) \(([^()|&]*(?:\([^()]*\))?)\)\)',r'(\1 \2 \3)',t)
    t=re.sub(r'!\((\w[\w\[\].>-]*) > ([\d.]+f)\)',r'\1 <= \2',t) if 0 else t
    for w in dict.fromkeys(re.findall(r'\b(\w+) = createWeapon',t)):
        t=re.sub(r'\n    \w+ \*?%s;'%w,'',t); t=re.sub(r'\b%s\b'%w,'pWeapon',t)
    if 'pWeapon = ' in t: t=t.replace(' {\n',' {\n    cOmWeapon *pWeapon;\n',1)
    t=re.sub(r'\bSetTgtTurn\((?!\*)([\w>-]+m_pPos),',r'SetTgtTurn(*\1,',t)
    t=re.sub(r'^( *)(m_WorkTime\[\d\]) = \((.*)\);$',r'\1\2 = \3;',t,flags=re.M)
    t=t.replace('m_Rno3 = m_Rno3;\n','\n') if 0 else t
    t=re.sub(r'func_0027EA50\((\w+), (\w+)\)',lambda m:'%s->setMotion(%d)'%(m.group(1),int(m.group(2),0)),t)
    t=re.sub(r'func_0014FA60\(this, ','addNullSpeedDir(',t)
    t=re.sub(r'g_EmManage\.func_00293120\(\w*\)','g_EmManage.CkPlSorry()',t)
    t=re.sub(r'^( *)(temp_\w+) = (\w+) - 1;\n *\3 = \2;\n( *)if \(\(\2 << 0x10\) (<=|>) 0\)',r'\1\3--;\n\4if (\3 \5 0)',t,flags=re.M)
    t=re.sub(r' = (0x[0-9A-F]{1,3})U?;',lambda m:' = %d;'%int(m.group(1),16),t)
    t=re.sub(r' (=|<|>|<=|>=|==|!=) (0x[0-9A-F]{1,2})U?([;)])',lambda m:' %s %d%s'%(m.group(1),int(m.group(2),16),m.group(3)),t)
    t=t.replace('&= 0xFFFD;','&= ~SEQ_BLOW2;').replace('&= 0xFFFE;','&= ~SEQ_BLOW1;')
    t=re.sub(r'\n    (?:int|u16|u8|s16|f32|u32) \*?((?:temp|var)_\w+);(?=(?:.|\n)*)',lambda m:m.group(0) if len(re.findall(r'\b%s\b'%m.group(1),t))>1 else '',t)
    def lv(m):
        b=m.group(0)
        if 'case 1:' in b or 'case 2:' not in b or 'case 5:' not in b or 'default:' not in b: return b
        return b.replace(m.group(1)+'default:',m.group(1)+'case 1:\n'+m.group(1)+'default:',1)
    t=re.sub(r'^( *)switch \(CoreSave\.getGameLevel\(\)\) \{\n(?:(?!^\1\}).*\n)*\1\}',lv,t,flags=re.M)
    t=re.sub(r'^( *m_Rno2\+\+;\n)((?: *(?:m_|field_)[^\n(]* = [^\n(]*;\n)+)(?= *case)',r'\2\1',t,flags=re.M)
    t=re.sub(r'(setAttack[12]?\()([^;]*)\)',lambda m:m.group(1)+re.sub(r'0x[0-9A-F]+',lambda n:str(int(n.group(0),16)),m.group(2))+')',t)
    t=re.sub(r'^( *)(temp_\w+) = (.*);\n *(var_\w+) = \2;\n *if \(\2 < 0\.0f\) \{\n *\4 = -\2;\n *\}\n( *(?:\} else )?)if \(\4 ',r'\1\2 = fabsf(\3);\n\1if (\2 ',t,flags=re.M)
    def arm(m):
        i,b,x,v=m.groups()
        if b.count(v)!=len(re.findall(r'^ *%s = [-\w.]+;$'%v,b,flags=re.M)) or v not in b: return m.group(0)
        return i+re.sub(r'\b%s = '%v,lambda _:x+' = ',b)+i+'}\n'
    t=re.sub(r'^( *)(switch \(CoreSave\.getGameLevel\(\)\) \{\n(?:(?!^\1\}).*\n)*)\1\}\n\1(\S+) = (var_\w+);\n',arm,t,flags=re.M)
    t=t.replace('g_EmManage->','g_EmManage.').replace('(Getplayer())->','Getplayer()->').replace('Getplayer()->unk54A','Getplayer()->m_Hp')
    t=re.sub(r'\*Getplayer\(\)->m_pPos->','Getplayer()->m_pPos->',t)
    t=re.sub(r'\((g_EmManage\.\w+\(\)) != 0\)',r'\1',t); t=re.sub(r'\((g_EmManage\.\w+\(\)) == 0\)',r'!\1',t)
    for v in dict.fromkeys(re.findall(r'\b(temp_f\w+) = Turn_dest\(\*m_pPos, m_WorkTime',t)): t=re.sub(r'\n    f32 %s;'%v,'',t); t=re.sub(r'\b%s\b'%v,'ang',t)
    for tg,n in (('m_StateTimer','count'),('field_0x330\\.\\w','speed'),('m_SeTimer','time')):
        for v in dict.fromkeys(re.findall(r'^ *%s = (var_\w+);'%tg,t,flags=re.M)): t=re.sub(r'\b%s\b'%v,n,t)
    if re.search(r'\bang\b',t) and 'f32 ang;' not in t: t=t.replace(' {\n',' {\n    f32 ang;\n',1)
    h=t.find('\n\n')
    if 0<h and '    }' not in t[:h]: hd=list(dict.fromkeys(t[:h].split('\n'))); t='\n'.join(hd)+t[h:]
    t=t.replace('m_Flag |= 0x400;','m_Flag |= FLAG_LOOK_PLAYER;').replace('m_Flag |= 0x2000;','m_Flag |= FLAG_GUARD;').replace('m_Flag2 |= 0x20000;','m_Flag2 |= FLAG2_TURN_PARTS;')
    t=t.replace('func_001D0718(field_0x708)','((cOmWeapon *)field_0x708)->setActB22()')
    t=re.sub(r'(?:\(?this->\)?)?\bunk214->unkAC\(\(?this \+ unk214->unkA8\)?, (\w+), (\w+), (\w+), (\w+)\)',lambda m:'decHp(%d, %s, %s, %s)'%(int(m.group(1),0) if m.group(1)[0].isdigit() else 0,m.group(2),m.group(3),m.group(4)),t)
    t=re.sub(r'(\w+)->unk214->unkAC\(\(?\1 \+ \1->unk214->unkA8\)?, ',r'\1->decHp(',t)
    t=re.sub(r'field_0x(6ec|6f4|700|704|710\[\d\]|738)->unk',r'field_0x\1->unk',t)
    t=re.sub(r'func_001D05C0\((\w+)\)',r'\1->setActB0()',t); t=re.sub(r'func_001D0B08\((\w+)\)',r'\1->isBoomerang()',t); t=re.sub(r'func_001D04D0\((\w+)\)',r'\1->setActA0()',t)
    for a,n in (('281278','setMove_01'),('2812A8','setMove_03'),('2813F0','setMove_10'),('283170','setMove_00'),('283188','setMove_01'),('2831C8','setMove_03'),('283288','setMove_08'),('2832F8','setMove_09')): t=re.sub(r'func_00%s\((\w+)(?:, )?'%a,r'\1->%s('%n,t)
    t=re.sub(r'func_00293718\((?:&?\w+, )?','g_EmManage.setPairReady(',t); t=re.sub(r'func_00293728\((?:&?\w+)?','g_EmManage.clearPairReady(',t); t=re.sub(r'func_00293738\((?:&?\w+, )?','g_EmManage.setPairReady2(',t)
    h=t.find('\n\n')
    if h>0 and '    }' not in t[:h]:
        hd=t[:h].split('\n'); keep=[l for l in hd if not re.match(r'^    [\w?]+(?: [\w]+)* \**(\w+);$',l) or len(re.findall(r'\b%s\b'%re.match(r'^.*?(\w+);$',l).group(1),t))>1]
        t='\n'.join(keep)+t[h:]
    t=re.sub(r'(\w+) \|= (0x\w+|\d+)\) & (0x[A-F]\w{7});',r'\1 |= \2;\n        \1 &= \3;',t)
    t=re.sub(r'(\w+) &= (0x[0-9A-F]+)\) \| (\w+);',r'\1 &= \2;\n        \1 |= \3;',t)
    t=re.sub(r'&= (0x[7-9A-F]\w{7});',lambda m:'&= ~0x%X;'%(0xffffffff&~int(m.group(1),16)),t)
    t=re.sub(r'&= ~0x(\d);',r'&= ~\1;',t)
    t=t.replace('D_007476B0','Sys.m_FrameNo').replace('*var_v1 & 0xD0','Sys.m_Pad[0].m_Push & 0xD0').replace('D_007474A8','Sys.m_Pad[0].m_Push')
    t=t.replace('zbufEnd','m_pEm63').replace('m_pPos->unk4','m_pPos->y').replace('unk114','m_Scale.y').replace('m_pPos->unk8','m_pPos->z').replace('m_pPos->unk0','m_pPos->x')
    t=re.sub(r'\{\nvoid func_\w+\(s32 this\) \{\n','{\n',t)
    t=re.sub(r'(SeCall\(\w+, [^;]*?, )this,',r'\1*this,',t)
    t=re.sub(r'KillEffect\(this, (\w+), (\d)\)',r'KillEffect(this, \1, (eEspEraseMode)\2)',t)
    t=re.sub(r'(\n    case \d+:)\n    \}',r'\1\n        break;\n    }',t)
    t=re.sub(r'(m_\w+) = \1 - \(\((.*)\)\);',r'\1 -= (\2);',t)
    t=re.sub(r'^    ( *)return;\n(?=    case)',r'    \1break;\n',t,flags=re.M)
    # no local left: no empty first line
    t=re.sub(r'\{\n\n','{\n',t,1)
    if not re.match(r'.*\{\n(    [\w ]+[ *]+\w+;\n)+\n',t): t=re.sub(r'(\{\n(?:    [\w ]+[ *]+\w+;\n)+)(?!\n)',r'\1\n',t,1)
    t=re.sub(r'\n    break;\n(    \})',r'\n\1',t) if 0 else t
    return t
if __name__=='__main__':
    sys.path.insert(0,'tools')
    from em_draft import conv
    from concurrent.futures import ThreadPoolExecutor
    os.makedirs('scratch/f',exist_ok=True)
    def one(a):
        raw='scratch/d/%s.raw'%a[2:].upper() # what m2c wrote, also used by em_draft.py; delete it after a rename
        if os.path.exists(raw): t=open(raw,encoding='utf-8').read()
        else:
            t='\n'+subprocess.run(['python3','tools/funcasm.py','main:'+a,'--draft'],stdout=subprocess.PIPE,env=dict(os.environ,CAP='0')).stdout.decode()
            open(raw,'w',encoding='utf-8').write(t)
        m=re.search(r'^[\w ?]+\**func_\w+\([^;]*\{',t,re.M); i=m.start() if m else 0
        n=a[2:].upper(); open('scratch/f/%s.cpp'%n,'w').write(fin(post(conv(t[i:]),n)))
    with ThreadPoolExecutor(4) as e: list(e.map(one,sys.argv[1:]))
