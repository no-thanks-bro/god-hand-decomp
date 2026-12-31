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
import sys,os,glob,time,warnings
warnings.simplefilter("ignore")
sys.path.insert(0,'process/tools')
import re,sys,os,glob
def finish(t):
    """angles, the pointer to the manager, the switches of the two arms of a turn (what stands twice in a row of kinds belongs to both arms)"""
    t=t.replace('0.34906584f','20.0f * (PI / 180.0f)').replace('0.08726646f','5.0f * (PI / 180.0f)').replace('1.0471976f','PI / 3.0f').replace('&g_EmManage','g_EmManage')
    t=t.replace('searchRoute(*Getplayer()->m_pPos)','searchRoute(*Getplayer()->m_pPos, 1)').replace('fabsf(','absF(')
    t=re.sub(r'( *)temp_f0\w* = absF\((Turn_dest\(.*?, PI\))\);\n( *)if \(temp_f0\w*',r'\1ang = \2;\n\1ang = absF(ang);\n\3if (ang',t)
    m=re.search(r'            switch \(temp_\w+\) \{.*?(        \} else \{\n            switch \(temp_\w+\).*?)(?=        if \(field_0x6ec\) \{)',t,re.S)
    if not m: return t
    A,B=t[m.start():m.start(1)],m.group(1)
    for x in re.findall(r'(?:            case OBJ_ID_EM\w\w:\n){2,}',B):
        L=x.splitlines(True); h=''.join(L[:len(L)//2]); e='                break;\n'
        if len(L)%2 or h*2!=x: continue
        i=B.index(x); j=B.index(e,i)+len(e); body=h+B[i+len(x):j]; B=B[:i]+h+B[i+len(x):]
        k=re.findall(r'case (OBJ_ID_EM\w\w):',B[:i]); q=re.search(r'            case %s:\n.*?%s'%(k[-1],e),A,re.S) if k else None
        if q: A=A[:q.end()]+body+A[q.end():]
    return t[:m.start()]+A+B+t[m.end():]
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
    A=r'((?:0x\w+)?\(\$\w+\)|\{[^}]*\}\*?)'
    def nm(a):
        m=re.match(r'\{([^}]*)\}(\*?)',a)
        if m: return m.group(2)+m.group(1)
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
    t=re.sub(I+r'lqc2 \$vf4, '+A+N+r'qmtc2\.ni (\$\w+|\{[^}]*\}), \$vf5'+N+r'vmulx\.xyz \$vf4, \$vf4, \$vf5x'+N+r'sqc2 \$vf4, '+A+Z,lambda m:m.group(1)+(lambda s,x,y:'%s *= %s;\n'%(x,s) if x==y else '%s = %s * %s;\n'%(y,x,s if ' ' not in s else '('+s+')'))(m.group(3).strip('{}') if m.group(3)[0]=='{' else 'SCALAR',nm(m.group(2)),nm(m.group(4))),t,flags=re.M)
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
        t=re.sub(r'^( *)if \(%s != 0\) \{'%v,r'\1if (m_StateWork) {',t,flags=re.M) if 'm_StateWork' in t else t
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
    t=re.sub(r'(m_StateCount--;\n *)\*R\w+ \+= \*R\w+;',r'\1*m_pPos += pPl->m_FramePosDiff;',t)
    t=re.sub(r'func_002A8608\(this, (0x\w+), (\w+), (\w+), (\w+), (\w+)\)',lambda m:'SetMotionEffect(this, (eEffDataType)%d, (eEffId)%s, %s, (eEspEraseMode)%s, %s)'%(int(m.group(1),0),m.group(2),m.group(3),m.group(4),m.group(5)),t)
    t=re.sub(r'func_0026AA30\((?:this, )?(0x\w+)\)',lambda m:'createWeapon(%s)'%nm(m.group(1)),t)
    t=re.sub(r'(func_0026B240\([^,]*, |func_0026AB20\([^,]*, )(0x\w+)',lambda m:m.group(1)+nm(m.group(2)),t)
    t=re.sub(r'((?:m_EmKind|m_Id|case) (?:(?:[=!]=) )?)(0x[23]\w\w)\b',lambda m:m.group(1)+nm(m.group(2)),t)
    t=re.sub(r'm_pData->unk([0-9A-F]+) \+ m_pData',lambda m:'m_pData[%d] + (u32)m_pData'%(int(m.group(1),16)//4),t)
    def rn(m):
        ls=[x.strip() for x in m.group(0).strip('\n').split('\n')]; d=dict(re.match(r'(m_Rno\d) = (.*);',x).groups() for x in ls)
        if len(d)<4: return m.group(0)
        n=lambda x:str(int(x,0)) if re.match(r'^(0x)?[0-9A-F]+$',x) else x
        i=re.match(' *',m.group(0).lstrip('\n')).group(0)
        return i+'setRno(this, %s);\n'%', '.join(n(d['m_Rno%d'%k]) for k in range(4))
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
MT={}
def types(t):
    """A local that takes a member has the type of the member."""
    if not MT:
        for h in('cModel','cObj','cObjBase','cGameObj','cEmBase','cEm00'):
            for m in re.finditer(r'^    ((?:const )?\w+ \**)(\w+)(?:\[\w+\])*;',open('include/%s.h'%h).read(),re.M): MT.setdefault(m.group(2),m.group(1))
    for v in dict.fromkeys(re.findall(r'^    (?:int|void \*|u32) ?\*?((?:temp|var)_\w+);$',t,flags=re.M)):
        s=set(re.findall(r'^ *%s = ([^;]*);'%v,t,flags=re.M))
        k={MT.get(re.sub(r'\[\w+\]$','',x)) if re.match(r'^\w+(\[\w+\])?$',x) else '?' for x in s if x not in('0','NULL')}
        if len(k)==1 and '*' in (list(k)[0] or ''): t=re.sub(r'^    (?:int|void \*|u32) ?\*?%s;$'%v,'    %s%s;'%(list(k)[0],v),t,flags=re.M)
    t=re.sub(r'^    \? \*?\w+;\n','',t,flags=re.M)
    return t
def last(t):
    """What came up again and again in the states, repaired in the finished text."""
    V={v:n for (k,v),n in ((k,n) for k,n in OFF.items() if isinstance(k,tuple))}
    A=lambda o:V.get(int(o,16)) or OFF.get(int(o,16)) or 'this + '+o
    # the parameters of an effect
    m=re.search(r'^( *)sp(\w+) = 1\.0f;\n(?: *sp\2\.unk\w+ = 1\.0f;\n)+(?: *sp\w+ = [-\w.]+;\n| *M2C_ERROR\(\);\n)*',t,re.M)
    if m:
        k=re.search(r'^( *)sp%X = m_Scale\.y;\n'%(int(m.group(2),16)+16),t[m.start():],re.M)
        t=t[:m.start()]+m.group(1)+'tagEFF_PARAM param;\n\n'+(m.group(1)+'param.field_0x40 = m_Scale.y;\n' if k else '')+t[m.end():]
        t=re.sub(r'^ *sp\w+ = (?:-?\d+|m_Scale\.y);\n','',t,flags=re.M)
        t=re.sub(r'(SetEffect\([^;]*this, )vec\w+(, .*?)(?:, 1\.0f)*\);',r'\1&param\2);',t)
        t=re.sub(r'(SetActive\(this, \d)(?:, 1\.0f)+\)',r'\1)',t)
    t=re.sub(r'SetEffect\((\w+), (0x\w+|\d+), this, ([^;]*)\(cObj \*\)0xFFFFFFFF',lambda m:'SetEffect((eEffDataType)%s, (eEffId)%d, this, %s(cObj *)-1'%(m.group(1),int(m.group(2),0),m.group(3)),t)
    t=re.sub(r'^ *M2C_ERROR\(\);\n','',t,flags=re.M)
    # two numbers of a motion that are added to m_pData behind all arms
    m=re.search(r'^(?:block_\d+:\n)? *motion = ((?:var|temp)_\w+) \+ m_pData;\n *seq = ((?:var|temp)_\w+) \+ m_pData;\n',t,re.M)
    while m:
        a,b=m.group(1),m.group(2); l=re.match(r'block_\d+',m.group(0))
        t=t[:m.start()]+t[m.end():]
        for x,y in((a,'motion'),(b,'seq')): t=re.sub(r'\b%s = m_pData->unk(\w+);'%x,lambda q:'%s = m_pData[%d] + (u32)m_pData;'%(y,int(q.group(1),16)//4),t); t=re.sub(r'\b%s = (m_pData\[\d+\]);'%x,r'%s = \1 + (u32)m_pData;'%y,t)
        if l: t=t.replace('goto %s;'%l.group(0),'break;')
        m=re.search(r'^(?:block_\d+:\n)? *motion = ((?:var|temp)_\w+) \+ m_pData;\n *seq = ((?:var|temp)_\w+) \+ m_pData;\n',t,re.M)
    # SetMotion(this, x, y + m_pData, ..) with x and y from the arms
    for a,b in re.findall(r'SetMotion\(this, ((?:var|temp)_\w+)(?: \+ m_pData)?, ((?:var|temp)_\w+)(?: \+ m_pData)?,',t):
        for x,y in((a,'motion'),(b,'seq')):
            t=re.sub(r'\b%s = m_pData->unk(\w+);'%x,lambda q:'%s = m_pData[%d] + (u32)m_pData;'%(y,int(q.group(1),16)//4),t); t=re.sub(r'\b%s\b(?: \+ m_pData)?'%x,y,t)
    # an angle, a member by its address, copies of a vector
    t=re.sub(r'^( *)(temp_\w+) = (m_\w+(?:\.\w)?) \+ (.*);\n *\3 = \2;\n *\3 = Adjust_theta\(\2\);',r'\1\3 += \4;\n\1\3 = Adjust_theta(\3);',t,flags=re.M)
    def cp(m):
        d=m.group(3); d=re.sub(r'\.x$','',d); v=re.sub(r'\.x$','',m.group(4))
        return '%s%s = %s;\n'%(m.group(1),d,v)
    t=re.sub(r'^( *)(temp_\w+) = (this \+ 0x\w+);\n(?=(?:.*\n){0,3}? *if \(\2 != )','',t,flags=re.M) if 0 else t
    t=re.sub(r'^( *)if \((\S+) != (\S+)\) \{\n *([^;=]+) = ([^;]*);\n[^;]*(?:\.y|unk4) = [^;]*;\n[^;]*(?:\.z|unk8) = [^;]*;\n *\}\n',lambda m:'%s%s = %s;\n'%(m.group(1),re.sub(r'\.x$','',m.group(4)) if not m.group(4).startswith(m.group(2)+'->') else '*'+m.group(2),m.group(5) if m.group(5)==m.group(3) else re.sub(r'\.x$|^\(f32\) ','',m.group(5))),t,flags=re.M)
    t=re.sub(r'(?<![=] )\bthis \+ (0x\w+)',lambda m:A(m.group(1)),t)
    for v in dict.fromkeys(re.findall(r'^ *(temp_\w+) = this \+ 0x\w+;$',t,flags=re.M)):
        x=set(re.findall(r'^ *%s = this \+ (0x\w+);$'%v,t,flags=re.M))
        if len(x)==1:
            t=re.sub(r'^ *%s = this \+ .*\n'%v,'',t,flags=re.M); t=re.sub(r'^    .*\b%s;\n'%v,'',t,flags=re.M); t=re.sub(r'\b%s\b'%v,A(x.pop()),t)
    # a matrix of its own, vectors that are used as a whole
    for v in dict.fromkeys(re.findall(r'(?:MtxInitRotY|MtxInitRot\w*)\(&unk(sp\w+)',t)): t=re.sub(r'&unk%s\b'%v,'mtx'+v[2:],t); t=t.replace(' {\n',' {\n    cMatrix mtx%s;\n'%v[2:],1)
    t=re.sub(r'\b(vec\w+|field_0x\w+|m_WorkVec\[\d\]) = (vec\w+)\.x;',r'\1 = \2;',t); t=re.sub(r'(\*m_pPos|field_0x\w+) ([-+]=) ((?:vec|field_0x)\w+)\.x;',r'\1 \2 \3;',t)
    t=re.sub(r'\*(m_pPos|\w+\(\)->m_pPos) \+= (vec\w+)\.x;',r'*\1 += \2;',t)
    for v in dict.fromkeys(re.findall(r'\bsp([0-9A-F]+) [-+*]?= [^;]* [-+*] [^;]*;|&unksp([0-9A-F]+)|\bsp([0-9A-F]+) [-+*]= ',t)):
        b=int(max(v),16)
        for k,c in enumerate('xyzw'): t=re.sub(r'\b(?:sp|unksp)%X\b'%(b+4*k),'vec%X'%b+('.'+c if k else ''),t)
        t=t.replace(' {\n',' {\n    cVec vec%X;\n'%b,1) if '    cVec vec%X;\n'%b not in t else t
    t=re.sub(r'(ChkLine\((?:[^;,]*, ){0,2})(?=vec|&vec)',r'\1',t)
    t=re.sub(r'(Turn_dest\()m_pPos, ',r'\1*m_pPos, ',t); t=re.sub(r'((?:SearchEma2|ckNearEm|searchWeapon|getEscapePos)\()m_pPos, ',r'\1*m_pPos, ',t)
    t=re.sub(r'(\w+) != 0 \? ',r'\1 ? ',t)
    t=t.replace('g_ActBtn->','g_ActBtn.').replace('D_00747A50','Sys.m_RoomNo')
    t=re.sub(r'SetMotionEffect\(this, 0x(\w+), (\w+), ([^,]*), (\d), ',lambda m:'SetMotionEffect(this, (eEffDataType)0x%s, (eEffId)%s, %s, (eEspEraseMode)%s, '%m.groups(),t)
    t=re.sub(r'if \((moveMotion\(this\)) && (\w+) = (m_WorkI\[\d\]) - 1, \3 = \2, \(\2 (<=|<) 0\)',r'if (\1 && --\3 \4 0',t)
    # a method that says what it did
    if re.search(r'^ *return (?:\d|0x\w+|temp_\w+);',t,re.M): t=re.sub(r'^( *)return [\w]+;',r'\1return;',t,flags=re.M)
    t=re.sub(r'sceVu0ApplyMatrix\((\w+), (\w+), \1\);',r'\1 *= \2;',t)
    # flags that are set one by one
    t=re.sub(r'^( *)(m_\w+) \|= (\w+) \| (\w+);',r'\1\2 |= \3;\n\1\2 |= \4;',t,flags=re.M)
    t=re.sub(r'^( *)(m_\w+) &= (0x[7-9A-F]\w{7}) & (0x[7-9A-F]\w{7});',lambda m:''.join('%s%s &= ~0x%X;%s'%(m.group(1),m.group(2),0xffffffff&~int(m.group(k),16),'\n' if k==3 else '') for k in(3,4)),t,flags=re.M)
    t=re.sub(r'^( *)m_Flag \|= 0x30400;',r'\1m_Flag |= 0x30000;\n\1m_Flag |= FLAG_LOOK_PLAYER;',t,flags=re.M)
    t=re.sub(r'(m_Flag (?:&|\|=|&=) ~?)0x20000000\b',r'\1FLAG_START_ACTION',t); t=re.sub(r'(m_Flag2 (?:&|\|=|&=) ~?)0x20\b',r'\1FLAG2_CLOTH_WIND',t)
    t=t.replace('NULL','0').replace('unk118','m_Scale.z').replace('->unk380','->m_Flag').replace('unk1644','m_Set.m_Flag').replace('func_001C2318(field_0x70c)','field_0x70c->func_001C2318()')
    t=re.sub(r'(ChkLine\([^;]*, 0, )1\)',r'\1true)',t)
    for v in dict.fromkeys(re.findall(r'\b(temp_\w+) = getMeshPtr',t)): t=re.sub(r'\b%s\b'%v,'pMesh',t); t=re.sub(r'^    \w+ \*?pMesh;','    MESH *pMesh;',t,flags=re.M)
    # what is not used any more
    h=t.find('\n\n'); hd=[l for l in t[:h].split('\n')]
    if '    }' not in t[:h]:
        hd=[l for l in hd if not re.match(r'^    .*?(\w+);$',l) or len(re.findall(r'\b%s\b'%re.match(r'^    .*?(\w+);$',l).group(1),t))>1]
        for v,k in(('motion','u32'),('seq','u32'),('flag','u16')):
            if re.search(r'\b%s = '%v,t) and '    %s %s;'%(k,v) not in hd: hd.append('    %s %s;'%(k,v))
        t='\n'.join(hd)+t[h:]
    return t
def again(t):
    """Counters of time, unit vectors, copies, matrices, pairs of motion and sequence that are left in the finished text."""
    t=re.sub(r'^( *)(temp_\w+) = ([\w\[\].]+) - m_MotionSpeed;\n *\3 = \2;\n',lambda m:'%s%s -= m_MotionSpeed;\n@@%s=%s@@'%(m.group(1),m.group(3),m.group(2),m.group(3)),t,flags=re.M)
    while True:
        m=re.search(r'@@(\w+)=([^@]*)@@',t)
        if not m: break
        r=t[m.end():]; r=re.sub(r'\b%s\b'%m.group(1),m.group(2),r,count=1); t=t[:m.start()]+r
    t=t.replace('D_005850B0','ArenaCenter').replace('&ArenaCenter','ArenaCenter')
    t=re.sub(r'(MagnitudeSqXZ\([^;]*?, )(m_pPos|\w+->m_pPos)\)',r'\1*\2)',t); t=re.sub(r'(Magnitude\w*\()(m_pPos)',r'\1*\2',t)
    t=t.replace('(bitwise f32) ','').replace('&func_002376C0','(void *)func_002376C0').replace('(void *) this','this').replace('g_ActBtn.set(11, 0x25, ','g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_37, ')
    # matrices
    for v in dict.fromkeys(re.findall(r'(?:MtxInitRotY|MtxSetTrans|MtxInverse)\((vec\w+)',t)):
        t=re.sub(r'\b%s\b'%v,'mtx'+v[3:],t); t=re.sub(r'cVec mtx%s;'%v[3:],'cMatrix mtx%s;'%v[3:],t)
    t=re.sub(r'(MtxSetTrans\(\w+, )m_pPos',r'\1*m_pPos',t)
    # unit vector
    def nrm(m):
        return '%s%s = %s.normalize();\n'%(m.group(1),re.search(r'(vec\w+)[.\w]* = ',m.group(5)).group(1) if re.search(r'(vec\w+)[.\w]* = ',m.group(5)) else 'vecN',m.group(3))
    t=re.sub(r'^( *)(temp_\w+) = (\w+)->magnitude\(\);\n( *)if \(\2 > 0\.0f\) \{\n((?:.*\n)*?)\4\}\n',nrm,t,flags=re.M)
    # copies
    t=re.sub(r'^( *)(vec\w+) = ([^;\n]*);\n\1(\2) \*= ([^;]*);\n\1(vec\w+) = \2;\n',lambda m:'%s%s = %s * %s;\n'%(m.group(1),m.group(6),m.group(3),m.group(5)),t,flags=re.M)
    t=re.sub(r'^( *)(vec\w+) = ([^;\n]* - [^;]*);\n\1(\w+) = \2;\n',r'\1\4 = \3;\n',t,flags=re.M)
    t=re.sub(r'\b(\w+|\*\w+) (\+=|-=|=) (vec\w+)\.x;',r'\1 \2 \3;',t)
    t=re.sub(r'if \((\w+)\) \{\n( *)\1 = 0;',r'if (\1) {\n\2\1 = 0;',t)
    def two(m):
        a,b=int(m.group(4),16),int(m.group(6),16)
        if a%4 or b%4 or a<0x40: return m.group(0)
        return '%smotion = m_pData[%d] + (u32)m_pData;\n%sseq = m_pData[%d] + (u32)m_pData;\n'%(m.group(1),a//4,m.group(1),b//4)
    t=re.sub(r'^( *)((?:var|temp)_\w+) = (\w+)->unk(\w+);\n\1((?:var|temp)_\w+) = \3->unk(\w+);\n',two,t,flags=re.M)
    t=re.sub(r'^( *)(temp_\w+) = m_pData;\n','',t,flags=re.M)
    t=re.sub(r'^( *)if \(\*?(\w+) != (vec\w+)\) \{\n *(\w+) = \3;\n.*\n.*\n *\}\n',r'\1vecS = \3;\n',t,flags=re.M)
    h=t.find('\n\n'); hd=t[:h].split('\n')
    if '    }' not in t[:h]:
        hd=[l for l in hd if not re.match(r'^    .*?(\w+);$',l) or len(re.findall(r'\b%s\b'%re.match(r'^    .*?(\w+);$',l).group(1),t))>1]
        t='\n'.join(hd)+t[h:]
    return t
if __name__=='__main__':
    sys.path.insert(0,'tools')
    from em_draft import conv,raw
    from concurrent.futures import ThreadPoolExecutor
    os.makedirs('scratch/f',exist_ok=True)
    def one(a):
        t=raw(a)
        m=re.search(r'^[\w ?]+\**func_\w+\([^;]*\{',t,re.M); i=m.start() if m else 0
        n=a[2:].upper(); open('scratch/f/%s.cpp'%n,'w').write(again(finish(last(types(fin(post(conv(t[i:]),n)))))))
    with ThreadPoolExecutor(4) as e: list(e.map(one,sys.argv[1:]))
