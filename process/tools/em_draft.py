#!/usr/bin/env python3
"""Drafts of functions of cEm00 or pl00 with the names of the members, made from the drafts of m2c.

    tools/dk.sh python3 process/tools/em_draft.py 0x229268 0x226450 ...      one file scratch/d/229268.c for each
    tools/dk.sh python3 process/tools/em_draft.py --class pl00 0x111750 ...    the same for the player

About half of the states with less than 1,300 bytes match with it at once. What is left by hand stands where a line has `temp_`, `var_`,
`block_`, `unk` or M2C_ERROR (a vector operation): grep for these with two lines around, do not read the whole draft.
m_pData[n] + (u32)m_pData is a motion or its sequence.
"""
import re,sys,subprocess,os
CLS='cEm00'
if sys.argv[1:2]==['--class']:
    CLS=sys.argv[2]; del sys.argv[1:3]
PL=CLS=='pl00'
hdrs=['cModel','cObj','cObjBase','cGameObj']+(['pl00'] if PL else ['cEmBase','cEm00'])
RNO='setRno(this, ' if PL else 'setRno('
off={}
for h in hdrs:
    t=open('include/%s.h'%h).read()
    if h=='cModel':
        i=t.find('class cModel'); t=t[i:]
    for m in re.finditer(r'^    ([\w ]+?[\s\*]+)(\w+)((?:\[\w+\])*);\s*/\* (0x[0-9A-Fa-f]+)',t,re.M):
        typ,name,arr,o=m.groups(); o=int(o,16); typ=typ.strip()
        off.setdefault(o,name if not arr else name+'[0]')
        if typ=='cVec' and not arr:
            for k,c in enumerate('xyzw'): off.setdefault(o+4*k+0,name+'.'+c) if k else off.setdefault(('v',o),name)
        if arr:
            dims=[int(x,0) if re.match(r'^\d|0x',x) else 0 for x in re.findall(r'\[(\w+)\]',arr)]
            sz={'f32':4,'int':4,'u32':4,'cVec':16,'u8':1,'s16':2}.get(typ,4 if '*' in typ else 0)
            if len(dims)==1 and sz:
                for k in range(dims[0]):
                    if sz==16:
                        for q,c in enumerate('xyzw'): off.setdefault(o+16*k+4*q,'%s[%d].%s'%(name,k,c))
                    else: off.setdefault(o+sz*k,'%s[%d]'%(name,k))
def mem(m):
    o=int(m.group(1),16); return off.get(o,'unk%X'%o)
def num(x):
    try: return str(int(x,0))
    except ValueError: return x
def conv(t):
    t=re.sub(r'\s*/\* (?:switch \d+(?:; irregular)?|fallthrough|Duplicate[^*]*) \*/','',t)
    t=re.sub(r'\(cGameObj \*\) arg0|\(cObjBase \*\) arg0|\(cObj \*\) arg0','arg0',t)
    t=re.sub(r'\b(?:cGameObj|cObjBase|cObj|cEmBase|cModel)::(\w+)\(arg0(?:, )?',r'\1(',t)
    t=re.sub(r'\bfunc_('+(r'001[012]\w{4}' if PL else r'002[0-7]\w{4}')+r')\(arg0(?:, )?',r'func_\1(',t)
    t=t.replace('func_00276468(','getMotionFlag(')
    for l in open('config/symbols/%s.csv'%CLS):
        q=l.split(',')
        if len(q)>2 and '__%d%s'%(len(CLS),CLS) in q[2] and not q[2].startswith('func_'):
            t=re.sub('func_00'+q[1][2:].upper()+r'\(','%s('%q[2].split('__')[0],t)
    t=t.replace('func_0028ED28(this','addStun(')
    t=re.sub(r'(\w+)::(\w+)\((?:\(\w+ \*\) )?&?(\w+)(?:, )?',lambda m: '%s%s%s('%(m.group(3),'.' if m.group(3) in('CoreSave','EspSys','Snd') else '->',m.group(2)) ,t)
    # SetMotion
    def sm(m):
        a=m.groups()
        return 'SetMotion(this, m_pData[%d] + (u32)m_pData, m_pData[%d] + (u32)m_pData, %d, %s, %s, %s)'%(int(a[0],16)//4,int(a[1],16)//4,int(a[2],0),a[5],a[3],a[4])
    t=re.sub(r'func_002A8578\(arg0, \(s32\) \(\w+->unk(\w+) \+ \w+\), \(s32\) \(\w+->unk(\w+) \+ \w+\), (\w+), ([^,]+), ([^,]+), ([^;]+)\)',sm,t)
    t=re.sub(r'\barg0->unk([0-9A-F]+)',mem,t)
    t=t.replace('arg0 + 0x16A0','field_0x16a0').replace('arg0 + 0x100','m_Rot')
    t=re.sub(r'->unkF0\b','->m_pPos',t); t=re.sub(r'->unk618','->m_TgtDistSq',t)
    t=re.sub(r'\barg0->','',t); t=re.sub(r'\barg0\b','this',t)
    t=re.sub(r'\((?:s32|u8|s16|s8|u16)\) \(([^()]*(?:\([^()]*\)[^()]*)*)\);',r'\1;',t)
    t=t.replace('(s32) ','')
    t=re.sub(r'= 0U;','= 0;',t)
    t=re.sub(r'^( *)(\S+) = \2 ([-+*|&]) (.*);$',lambda m:m.group(1)+(m.group(2)+m.group(3)*2 if m.group(3)in'+-' and m.group(4)=='1' else m.group(2)+' '+m.group(3)+'= '+m.group(4))+';',t,flags=re.M)
    t=t.replace(' & 0xFFFFFBFF',' & ~FLAG2_BEFORE_BLOW').replace('&= 0xFFFFFBFF','&= ~FLAG2_BEFORE_BLOW')
    t=re.sub(r'( *)m_Rno3 = (\d);\n *m_Rno1 = (\w+);\n *m_Rno0 = 0;(\n *m_Rno2 = 0;)?',lambda m:m.group(1)+RNO+'0, %s, 0, %s);%s'%(num(m.group(3)),m.group(2),'' if m.group(4) else '//'),t)
    for a,b in (('3.1415927f','PI'),('1.5707964f','PI / 2.0f'),('0.7853982f','PI / 4.0f'),('0.3926991f','PI / 8.0f'),('0.19634955f','PI / 16.0f'),('0.09817477f','PI / 32.0f'),('0.049087387f','PI / 64.0f'),('0.024543694f','PI / 128.0f'),('0.012271847f','PI / 256.0f'),('0.017453294f','PI / 180.0f')): t=re.sub(r'(?<![\d.])'+re.escape(a),b,t)
    t=re.sub(r'\b0x([0-9A-F])\b',lambda m:str(int(m.group(1),16)),t)
    t=re.sub(r'(?<=setAttack\()([^)]*)',lambda m:re.sub(r'0x[0-9A-F]+',lambda n:str(int(n.group(0),16)),m.group(1)),t)
    t=re.sub(r'm_WorkI\[(\d)\] = (0x\w+);',lambda m:'m_WorkI[%s] = %d;'%(m.group(1),int(m.group(2),16)),t)
    t=t.replace('m_Flag2 |= 0x400;','m_Flag2 |= FLAG2_BEFORE_BLOW;').replace('m_Flag |= 0x800000;','m_Flag |= FLAG_ARMOR;')
    t=t.replace('field_0x3ac & 3)','field_0x3ac & SEQ_BLOW)').replace('field_0x3ac & 1)','field_0x3ac & SEQ_BLOW1)').replace('field_0x3ac & 2)','field_0x3ac & SEQ_BLOW2)').replace('field_0x3ac & 0x10)','field_0x3ac & SEQ_NEXT)')
    t=re.sub(r'\(Getplayer\(\)\)->m_pPos','*Getplayer()->m_pPos',t)
    t=re.sub(r'm_MotionSpeed \* (PI / [\d.]+f)',r'm_MotionSpeed * (\1)',t)
    t=re.sub(r'(temp|var)_\w\d+(_\d+)?->unk([0-9A-F]+) \+ (temp|var)_\w\d(_\d+)?',lambda m:'m_pData[%d] + (u32)m_pData'%(int(m.group(3),16)//4) if int(m.group(3),16)>0x400 else m.group(0),t)
    def objid(m):
        n=int(m.group(2),16)
        return m.group(1)+('OBJ_ID_EM%02X'%(n-0x200) if 0x200<=n<0x280 else m.group(2))
    t=re.sub(r'((?:field_0x564|m_Id|case) *(?:[=!]=|\^)? *)(0x2[0-7][0-9A-F])\b',objid,t)
    return t
def tidy(t):
    m=re.search(r'^void func_(\w+)\(s32 this\) \{\n',t,re.M)
    if not m: return t
    t='void %s::func_%s() {\n'%(CLS,m.group(1))+t[m.end():]
    t=re.sub(r'^    (?!return|break|goto|default|case)[\w]+ \**[\w]+;\n','',t,flags=re.M)
    t=re.sub(r'\n/\* NOT RELIABLE.*','',t,flags=re.S)
    t=re.sub(r' +/\* irregular \*/','',t)
    t=t.replace('unk104','m_Rot.y')
    t=t.replace('Turn_dest(unkF0,','Turn_dest(*m_pPos,').replace(', unkF0',', *m_pPos')
    # level switch
    t=re.sub(r'( *)(\w+) = CoreSave\.getGameLevel\(\);\n *switch \(\2\) \{\n *case 5:\n *break;\n *default:\n *case 1:\n *(\w+) = \(f32\) m_WorkI\[0\];\n *(\w+) = 0\.75f;\n(block_\d+):\n *m_WorkI\[0\] = \3 \* \4;\n *break;\n *case 2:\n *\3 = \(f32\) m_WorkI\[0\];\n *\4 = 0\.8f;\n *goto \5;\n *case 3:\n *case 4:\n *\3 = \(f32\) m_WorkI\[0\];\n *\4 = 0\.9f;\n *goto \5;\n *\}',r'\1scaleTurnTime();',t)
    # motion of the state
    t=re.sub(r'^( *)SetMotion\((.*), getMotionFlag\(\) & 0xFFFF, 0\);',r'\1flag = getMotionFlag();\n\1SetMotion(\2, flag, 0);',t,flags=re.M)
    for x in set(re.findall(r'(\w+) = getMotionFlag\(\) & 0xFFFF;',t)): t=re.sub(r'\b%s\b'%x,'flag',t)
    t=t.replace('getMotionFlag() & 0xFFFF','getMotionFlag()')
    calls=re.findall(r'func_002A8578\(this, (\w+), (\w+), (\w+), (\w+), (\w+), ([^;]*)\);',t)
    for a,b,*r in calls:
        t=re.sub(r'\b%s\b'%a,'motion',t); t=re.sub(r'\b%s\b'%b,'seq',t)
    t=re.sub(r'func_002A8578\(this, (\w+), (\w+), (\w+), (\w+), (\w+), ([^;]*)\);',lambda m:'SetMotion(this, %s, %s, %d, %s, %s, %s);'%(m.group(1),m.group(2),int(m.group(3),0),m.group(6),m.group(4),m.group(5)),t)
    t=re.sub(r'^ *(temp|var)_\w+ = m_pData;\n','',t,flags=re.M)
    # several stores between: motion and seq first
    def early(m):
        i,x,y,mid,a,b,rest=m.groups()
        return '%smotion = %s;\n%sseq = %s;\n%s%sSetMotion(this, motion, seq,%s'%(i,a,i,b,mid,i,rest)
    if PL:
        t=re.sub(r'\bfield_0x3ac & SEQ_BLOW1\b','field_0x3ac & SEQ_ATTACK1',t); t=t.replace('SEQ_BLOW2','SEQ_ATTACK2').replace('SEQ_BLOW','SEQ_ATTACK')
        t=re.sub(r'\b0U\b','0',t)
        t=re.sub(r'if \((\w+\([^()]*\)) == 0\)',r'if (!\1)',t)
        t=re.sub(r'( *)Snd\.SeStop\(m_AttackSe\);\n *m_AttackSe = 0;\n *Snd\.unkB0 &= 0xFFBFFFFF;\n *Snd\.unkAC &= 0xFFBFFFFF;',r'\1stopAttackSe();',t)
        t=t.replace('g_CollSolidManage->','g_CollSolidManage.').replace('m_IsAttackHit == 0','!m_IsAttackHit').replace('(isAttackHit(1) != 0)','isAttackHit(1)').replace('m_IsAttackHit = 1U','m_IsAttackHit = 1')
        t=re.sub(r'setAttack([12])\(([^,]+), ([^,]+), ([^,]+), ([^,]+), ([^,]+)\);',lambda m:'setAttack%s(%s);'%(m.group(1),', '.join(num(x) for x in m.groups()[1:])),t)
    if PL:
        t=re.sub(r'(temp_\w+)->unk([0-9A-F]+) \+ \(?\1\)?',lambda m:'m_pData[%d] + (u32)m_pData'%(int(m.group(2),16)//4),t)
        t=re.sub(r'm_pData\[(\d+)\] \+ \(u32\)\s?m_pData',r'DATA(\1)',t)
        t=re.sub(r'^( *)if \(!(\w+\([^()]*\))\) \{\n((?:\1    .*\n)+)\1    return;\n\1\}\n((?:\1\S.*\n)+)\}',lambda m:'%sif (%s) {\n%s%s    return;\n%s}\n%s}'%(m.group(1),m.group(2),''.join('    '+l+'\n' for l in m.group(4).splitlines()),m.group(1),m.group(1),''.join(l[4:]+'\n' for l in m.group(3).splitlines())),t,flags=re.M)
        t=re.sub(r'^ *(temp_\w+) = m_Rno2;\n((?:.*\n){1,3}?)( *switch \()\1\)',r'\2\3m_Rno2)',t,flags=re.M)
        t=re.sub(r'^ *(temp_\w+) = CoreSave\.getCostumeNo\(\);\n( *switch \()\1\)',r'\2CoreSave.getCostumeNo())',t,flags=re.M)
        t=re.sub(r'^( *field_0x674 = \S+;\n)( *field_0x3ac \|= 0x800;\n)',r'\2\1',t,flags=re.M)
        t=re.sub(r'\bg_HeatSys\.unk10\b','g_HeatSys.m_HeatMode',t)
        t=re.sub(r'^( *)motion = (DATA\(\d+\));\n *seq = (DATA\(\d+\));\n((?:.*\n){0,4}?)( *SetMotion\(this, )motion, seq,',r'\4\5\2, \3,',t,flags=re.M)
    # single loads used once
    for _ in range(3):
        t=re.sub(r'^( *)(temp_\w+) = ([\w\.\[\]]+);\n( *switch \()\2\)',r'\4\3)',t,flags=re.M)
        t=re.sub(r'^( *)(temp_\w+) = (m_WorkI\[\d\]);\n( *)if \(\2 != 0\) \{\n( *)\3 = \2 - 1;',r'\4if (\3) {\n\5\3--;',t,flags=re.M)
        t=re.sub(r'^( *)(temp_\w+) = (m_WorkI\[\d\]);\n( *)if \(\2 != 0\) \{\n(.*\n)?( *)\3 = \2 - 1;',r'\4if (\3) {\n\5\6\3--;',t,flags=re.M)
        t=re.sub(r'^( *)(temp_\w+) = (m_WorkTime\[\d\]);\n( *)if \(\2 > 0\.0f\) \{\n( *)\3 = \(f32\) \(\2 - m_MotionSpeed\);',r'\4if (\3 > 0.0f) {\n\5\3 -= m_MotionSpeed;',t,flags=re.M)
    t=re.sub(r'^ *(temp_s\d(?:_\d+)?) = (\*m_pPos|unkF0);\n((?:.*\n){0,2}?)(.*)\1',lambda m:m.group(3)+m.group(4)+'*m_pPos',t,flags=re.M)
    t=re.sub(r'^( *)(temp_f\d+(?:_\d+)?) = (m_WorkTime\[0\]|m_Rot\.y) \+ (\w+);\n *\3 = \2;\n *\3 = Adjust_theta\(\2\);',r'\1\3 += \4;\n\1\3 = Adjust_theta(\3);',t,flags=re.M)
    t=re.sub(r'(temp_f\d+(?:_\d+)?)( = Turn_dest\(\*m_pPos, m_WorkTime.*)\n((?:.*\+= \1;\n.*\n){2})',lambda m:'f32 ang'+m.group(2)+'\n'+m.group(3).replace(m.group(1),'ang'),t)
    t=re.sub(r'\(f32\) \((.*)\);',r'\1;',t); t=t.replace('= (f32) m_Rot.y','= m_Rot.y')
    t=re.sub(r'(m_Rno\d|m_StateTimer) = (\d+)U;',r'\1 = \2;',t)
    t=re.sub(r'^( *)m_Rno0 = (\w+);\n *m_Rno1 = (\w+);\n *m_Rno2 = (\w+);\n *m_Rno3 = (\w+);',lambda m:('%s'+RNO+'%s, %d, %s, %s);')%(m.group(1),m.group(2),int(m.group(3),0),m.group(4),m.group(5)) if m.group(3)[0].isdigit() else m.group(0),t,flags=re.M)
    t=re.sub(r'^( *)m_Rno3 = (\w+);\n *m_Rno1 = (\w+);\n *m_Rno0 = (\w+);\n *m_Rno2 = 0;',lambda m:('%s'+RNO+'%s, %d, 0, %s);')%(m.group(1),m.group(4),int(m.group(3),0),m.group(2)) if m.group(3)[0].isdigit() else m.group(0),t,flags=re.M)
    t=re.sub(r'if \((moveMotion\(this\)|setNextAttack\(\)|m_WorkI\[\d\]|setGotoPlayerSide\([\d.f]+\)|ckGoto\(\)) != 0\)',r'if (\1)',t)
    t=t.replace('if ((moveMotion(this) != 0)','if ((moveMotion(this) != 0)')
    t=t.replace(' % 5U',' % 5').replace(' % 3U',' % 3').replace(' % 10U',' % 10')
    t=t.replace('m_Flag |= 0x400;','m_Flag |= FLAG_LOOK_PLAYER;').replace('m_Flag |= 0x2000;','m_Flag |= FLAG_GUARD;').replace('m_Flag2 |= 0x20000;','m_Flag2 |= FLAG2_TURN_PARTS;')
    t=t.replace('this + 0x1690','field_0x1690').replace('this + 0x80','m_Mtx').replace('this + 0x16B0','field_0x16b0')
    # a pointer that is loaded and tested once
    t=re.sub(r'^( *)(temp_\w+) = (getMeshPtr\(".*"\));\n *if \(\2 != 0\) \{\n( *)\2->unk380 (.*)\n( *\})',r'\1pMesh = \3;\n\1if (pMesh) {\n\4pMesh->m_Flag \5\n\6',t,flags=re.M)
    # the arms of an if that only set what is stored behind it
    t=re.sub(r'^( *)(temp_f\d+(?:_\d+)?) = (Turn_dest\(.*\));\n *(var_f\d+(?:_\d+)?) = \2;\n *if \(\2 < 0\.0f\) \{\n *\4 = -\2;\n *\}',r'\1\4 = fabsf(\3);',t,flags=re.M)
    # a value chosen by the level and stored behind the switch
    t=re.sub(r'^( *)(temp_\w+) = (CoreSave\.getGameLevel\(\));\n( *switch \()\2\) \{\n( *)default:\n(?! *case 1:)',r'\4\3) {\n\5case 1:\n\5default:\n',t,flags=re.M)
    t=re.sub(r'^( *)(temp_\w+) = (CoreSave\.getGameLevel\(\));\n( *switch \()\2\)',r'\4\3)',t,flags=re.M)
    def store(m):
        v=m.group(2); body=m.group(1)
        if v not in body: return m.group(0)
        return re.sub(r'\b%s = '%v,m.group(3)+' = ',body)
    t=re.sub(r'((?:^ *case \d:\n|^ *default:\n|^ *(var_\w+) = [\w./ ]+;\n|^ *break;\n)+ *\}\n) *(m_WorkI\[\d\]|m_WorkTime\[\d\]|m_StateTimer) = \2;\n',store,t,flags=re.M)
    t=re.sub(r'^( *)(temp_a\d) = m_Rno2;\n((?:.*\n){1,14}?)( *switch \()\2\)',r'\3\4m_Rno2)',t,flags=re.M)
    t=re.sub(r'^( *)(temp_f\d) = (m_WorkTime\[\d\]);\n((?:.*\n){0,4}?)( *)if \(\2 > 0\.0f\) \{\n( *)\3 = \2 - m_MotionSpeed;',r'\4\5if (\3 > 0.0f) {\n\6\3 -= m_MotionSpeed;',t,flags=re.M)
    t=re.sub(r'^( *)(temp_v0\w*) = (m_WorkI\[\d\]) - 1;\n *\3 = \2;\n( *)if \(\2 <= 0\)',r'\1\3--;\n\4if (\3 <= 0)',t,flags=re.M)
    t=t.replace('func_00293120(&g_EmManage) != 0','g_EmManage.CkPlSorry()').replace('g_EmManage->','g_EmManage.').replace('g_CollSolidManage->SetActive(this, 0U)','g_CollSolidManage.SetActive(this, 0)')
    t=t.replace('0.5235988f','PI / 6.0f').replace('0.024543693f','PI / 128.0f').replace('unk114','m_Scale.y').replace('(cObj *)0xFFFFFFFF','(cObj *)-1').replace('field_0x434 |= 8','field_0x434 |= 8')
    t=re.sub(r'SetEffect\(0x(\w\w), (\w+), this',lambda m:'SetEffect(eEffDataType_%s, (eEffId)%s, this'%(m.group(1),m.group(2)),t)
    # common jumps
    for _ in range(4):
        blk=dict(re.findall(r'^(block_\d+):\n((?:.*\n){1,4}?) *(?:break|return);\n',t,flags=re.M))
        for b,body in blk.items():
            if 'goto' in body or 'case ' in body or '}' in body: continue
            n=len(re.findall('goto %s;'%b,t))
            def ins(m):
                ls=[l.strip() for l in body.strip('\n').split('\n')]
                return ''.join('%s%s\n'%(m.group(1),l) for l in ls)+m.group(1)+'break;'
            t=re.sub(r'^( *)goto %s;'%b,ins,t,flags=re.M)
            t=re.sub(r'^%s:\n'%b,'',t,flags=re.M)
    t=re.sub(r'^( *)(var_v0(?:_\d+)?) = (m_Rno2 \+ 1|\d);\n( *m_Rno2 = )\2;',lambda m:m.group(1)+('m_Rno2++;' if 'R' in m.group(3) else 'm_Rno2 = %s;'%m.group(3)),t,flags=re.M)
    dec=[]
    for x in ('u16 flag','u32 motion','u32 seq','MESH *pMesh'):
        if re.search(r'\b%s\b'%x.split()[1].strip('*'),t): dec.append('    %s;\n'%x)
    if dec: t=re.sub(r'\{\n+','{\n'+''.join(dec)+'\n',t,count=1)
    else: t=re.sub(r'\{\n+','{\n',t,count=1)
    return t
if __name__=='__main__':
    sys.path.insert(0,'tools')
    os.makedirs('scratch/d',exist_ok=True)
    from concurrent.futures import ThreadPoolExecutor
    def one(a):
        raw='scratch/d/%s.raw'%a[2:].upper() # what m2c wrote; delete it after a rename
        if os.path.exists(raw): t=open(raw).read()
        else:
            t=subprocess.run(['python3','tools/card.py',a,'--only','draft','--lines','9000'],stdout=subprocess.PIPE,env=dict(os.environ,CAP='0')).stdout.decode()
            if len(t.split('\n'))<12 and '--draft' in t:
                t=subprocess.run(['python3','tools/funcasm.py','main:'+a,'--draft'],stdout=subprocess.PIPE,env=dict(os.environ,CAP='0')).stdout.decode()
                t='\n'+t
            open(raw,'w').write(t)
        m=re.search(r'^[\w ?]+\**func_\w+\([^;]*\{',t,re.M); i=m.start() if m else 0
        open('scratch/d/%s.c'%a[2:].upper(),'w').write(tidy(conv(t[i:])))
    with ThreadPoolExecutor(4) as e: list(e.map(one,sys.argv[1:]))
