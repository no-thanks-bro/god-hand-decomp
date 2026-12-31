#!/usr/bin/env python3
"""Drafts of functions of cEm00 or pl00 with the names of the members, made from the drafts of m2c.

    tools/dk.sh python3 process/tools/em_draft.py 0x229268 0x226450 ...      one file scratch/d/229268.c for each
    tools/dk.sh python3 process/tools/em_draft.py --class pl00 0x111750 ...    the same for the player
    tools/dk.sh python3 process/tools/em_draft.py --class cEm32 0x278390 ...   a small enemy: names from its header and config/symbols/cEm32.csv

About half of the states with less than 1,300 bytes match with it at once. What is left by hand stands where a line has `temp_`, `var_`,
`block_`, `unk` or M2C_ERROR (a vector operation): grep for these with two lines around, do not read the whole draft.
m_pData[n] + (u32)m_pData is a motion or its sequence.
"""
import re,sys,subprocess,os
CLS='cEm00'
if sys.argv[1:2]==['--class']:
    CLS=sys.argv[2]; del sys.argv[1:3]
PL=CLS=='pl00'
OM=CLS[:3] in ('cOm','cOl')   # an object: OM_FUNC tables, base cOmBase
hdrs=['cModel','cObj','cObjBase','cGameObj']+(['pl00'] if PL else ['cOmBase']+[CLS]*os.path.exists('include/%s.h'%CLS) if OM else ['cEmBase',CLS])
RNO='setRno(this, '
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
    t=re.sub(r'\bfunc_('+(r'001[012]\w{4}' if PL else r'001[7-D]\w{4}' if OM else r'002[0-7]\w{4}')+r')\(arg0(?:, )?',r'func_\1(',t)
    t=t.replace('func_00276468(','getMotionFlag(')
    table='config/symbols/%s.csv'%CLS
    for l in open(table) if os.path.exists(table) else ():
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
    t=re.sub(r'((?:m_EmKind|m_Id|case) *(?:[=!]=|\^)? *)(0x2[0-7][0-9A-F])\b',objid,t)
    return t
def tidy(t):
    m=re.search(r'^(?:void|s32) func_(\w+)\(s32 this(?:, [^)]*)?\) \{\n',t,re.M)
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
        t=t.replace('g_HeatSys->','g_HeatSys.').replace('0x123)','291)').replace('D_007474A8','Sys.m_Pad[0].m_Push')
        t=re.sub(r'\bSeCall\((\d+), (\w+), this,',r'SeCall((eSeBlk)\1, \2, *this,',t); t=re.sub(r'\b(\d+)U\b',r'\1',t)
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
def late0(t):
    """Before the names: pointers that are loaded once into a register stand for what they hold."""
    t=re.sub(r'^( *)M2C_ERROR\(/\* unknown instruction: sqc2 \$vf0, (0x\w+)\(\$sp\) \*/\);',lambda m:m.group(1)+'cVec v%X;'%int(m.group(2),16),t,flags=re.M)
    t=re.sub(r'^( *)M2C_ERROR\(/\* unknown instruction: lqc2 \$vf(\d), (0x\w+)?\((\$\w+)\) \*/\);\n(?: *(.*)\n)?? *M2C_ERROR\(/\* unknown instruction: sqc2 \$vf\2, (0x\w+)?\((\$\w+)\) \*/\);',vec,t,flags=re.M)
    # a register that holds a member which is read through at once
    for _ in range(3):
        for x in re.findall(r'^ *(temp_\w+) = arg0->unk\w+;$',t,re.M):
            d=re.findall(r'^ *%s = (arg0->unk\w+);$'%x,t,re.M)
            if len(set(d))!=1 or len(re.findall(r'^ *%s = '%x,t,re.M))!=len(d) or re.search(r'^ *%s [-+*]?= .*'%re.escape(d[0]),t,re.M) and not d[0].endswith(('unkF0','unk1554','unk564')): continue
            t=re.sub(r'^ *%s = arg0->unk\w+;\n'%x,'',t,flags=re.M); t=re.sub(r'\b%s\b'%x,d[0],t)
    return t
def player(t):
    """What the states of the player have in common, above all those in which an enemy holds him."""
    N=r'-?(?:PI(?: / [\d.]+f)?|[\d.]+f|sp\w*|0)'
    t=re.sub(r'^    \?32 .*;\n','',t,flags=re.M)
    def catch(m):
        v=dict(re.findall(r'^ *(sp\w*) = (%s);$'%N,m.group(1) or '',re.M)); f=lambda x:v.get(x,x)
        ex=[x for x in re.findall(r'/\* extra\? \*/ (%s)'%N,m.group(6))]
        x=ex[0] if ex else f('sp0'); z=f('sp8') if 'sp8' in v else ex[2] if len(ex)>2 else '0.0f'
        return '%ssetCatchPos(%s, cVec(%s, 0.0f, %s), %s, %s);\n'%(m.group(2),m.group(3),x,z,m.group(4),f(m.group(5)))+re.sub(r'\bsp[04]\b','0.0f',m.group(7) or '')
    t=re.sub(r'((?:^ *sp\w* = %s;\n)*)^( *)setCatchPos\((\w+), sp, (\d), ([^,]+)((?:, /\* extra\? \*/ [^,)]+)*)\);\n( *GetPlMotion.*\n)?'%N,catch,t,flags=re.M)
    t=t.replace('sp4, sp4);','0.0f, 0.0f);')
    t=re.sub(r'GetPlMotion\(->unk694, (\w+), ([^,]+), ([^)]+)\);',lambda m:'m_pCatchEm->GetPlMotion((EM00_PLMOT_TYPE)%s, %s, %s);'%(num(m.group(1)),m.group(2).replace('sp4','0.0f'),m.group(3).replace('sp4','0.0f')),t)
    t=re.sub(r'^( *)(temp_\w+) = (m_pCatchEm->m_pPos);\n *if \(\2 != \*m_pPos\) \{\n(?:.*\n){3} *\}',r'\1*\3 = *m_pPos;',t,flags=re.M)
    err=r' *M2C_ERROR\(.*lqc2.*\n *M2C_ERROR\(.*lqc2.*\n *M2C_ERROR\(.*vadd\.xyz.*\n *M2C_ERROR\(.*sqc2.*\n'
    t=re.sub(r'^( *)m_StateCount = \(u16\) m_StateCount - 1;\n'+err,r'\1field_0x56e--;\n\1*m_pPos += m_pCatchEm->m_FramePosDiff;\n',t,flags=re.M)
    t=t.replace('D_00747A24 |= 8;','bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);').replace('->unk76C','->field_0x76c').replace('->unk564','->m_EmKind').replace('->unk3AC','->field_0x3ac')
    t=re.sub(r'addDamage\(\((.*)\)\);',r'addDamage(\1);',t)
    t=re.sub(r'(addGameLevelPoint|SetSlotWait|setPartsCam)\((-?)(0x\w+)\)',lambda m:'%s(%s%d)'%(m.group(1),m.group(2),int(m.group(3),16)),t)
    t=re.sub(r'(m_StateCount|m_StateWork|m_SeTimer|field_0x648) = (0x\w+?)U?;',lambda m:'%s = %d;'%(m.group(1),int(m.group(2),16)),t)
    t=re.sub(r'^( *)m_Rno3 = 0;\n *m_Rno0 = 0;\n *m_Rno1 = 0;\n *m_Rno2 = 0;',r'\1setRno(this, 0, 0, 0, 0);',t,flags=re.M)
    t=re.sub(r'setRno\(this, 1, (\d+)',r'setRno(this, R0_DAMAGE, \1',t)
    t=re.sub(r'^( *)(temp_\w+) = (m_WorkI\[\d\]);\n *(temp_\w+) = \2 - 1;\n *if \(\2 != 0\) \{\n( *)\3 = \4;\n( *)if \(\4 == 0\)',r'\1if (\3) {\n\5\3--;\n\5if (\3 == 0)',t,flags=re.M)
    t=re.sub(r'^( *)(temp_\w+) = (irand\(\) [%&] \d+);\n( *switch \()\2\)',r'\4\3)',t,flags=re.M)
    if t.count('m_pCatchEm')>1 and not re.search(r'm_pCatchEm = ',t):
        t=re.sub(r'\bm_pCatchEm\b','em',t); t=t.replace('{\n','{\n    cEm00 *em = m_pCatchEm;\n',1)
    t=re.sub(r'^( *)if \(em == 0\) \{\n *\} else \{\n( *addDamage.*\n) *\}\n *var_a0->',r'\1if (em) {\n\2\1}\n\1CoreSave.',t,flags=re.M)
    t=re.sub(r'^( *)(temp_\w+) = (m_WorkI\[\d\]);\n( *if \()\2( >=? 0\) \{\n *)\3 = \2 - 1;',r'\4\3\5\3--;',t,flags=re.M)
    t=re.sub(r'^( *m_WorkI\[1\] = 1;\n)( *m_StateCount = \d+;\n)?( *m_WorkI\[0\] = 1;\n)',lambda m:m.group(3)+m.group(1)+(m.group(2) or ''),t,flags=re.M)
    t=re.sub(r'^( *)(temp_f\w+) = (\w[^;]* \+ PI);\n *((?:em->)?m_Rot\.y) = \2;\n *\4 = Adjust_theta\(\2\);',r'\1\4 = \3;\n\1\4 = Adjust_theta(\4);',t,flags=re.M)
    def cases(m):
        b=re.findall(r'((?: *(?:default|case \d+):\n)+)((?:(?! *(?:default|case)\b).*\n)*)',m.group(3))
        key=lambda x:-1 if 'default' in x[0] else int(re.search(r'\d+',x[0]).group(0))
        return m.group(1)+''.join(x[0]+x[1] for x in sorted(b,key=key))+m.group(4)
    t=re.sub(r'^(( *)switch \(irand\(\) .*\) \{\n)((?:.*\n)*?)(\2\}\n)',cases,t,flags=re.M)
    t=t.replace(' (f32) ',' ')
    return t
def vec(m):
    i,n,o,r,mid,o2,r2=m.groups()
    src='*(%s + %s)'%(r,o) if o else '*%s'%r
    dst='cVec v%X'%int(o2 or '0',16) if r2=='$sp' else ('*(%s + %s)'%(r2,o2) if o2 else '*%s'%r2)
    if r=='$sp': src='v%X'%int(o or '0',16)
    return ('%s%s\n'%(i,mid) if mid else '')+'%s%s = %s;'%(i,dst,src)
def tail(t):
    """The code behind the switch stands in its default: put it back."""
    t=t.rstrip('\n')+'\n'
    m=re.search(r'^    default:\n(?:block_(\d+):\n)?((?: {8}.*\n)+?)        (?:return[^;]*|break);\n',t,re.M)
    if not m or not re.search(r'\n    \}\n\}\n$',t): return t
    b,body=m.group(1),m.group(2)
    h=t[:m.start()]; r=t[m.end():]
    k=re.search(r'^block_(\d+):\n((?: {8}add.*;\n){1,3})$',h,re.M)
    if not re.search(r'(?:break|return);\n$',h): h+='        break;\n'
    if b: h=h.replace('goto block_%s;'%b,'break;'); r=r.replace('goto block_%s;'%b,'break;')
    if k:
        h=h.replace('block_%s:\n'%k.group(1),'')
        r=re.sub(r'^ *goto block_%s;\n'%k.group(1),lambda _:k.group(2)+'        break;\n',r,flags=re.M)
    r=re.sub(r'\n    \}\n\}\n$','\n    }\n',r)
    return h+r+re.sub(r'^    ','',body,flags=re.M)+'}\n'
def late(t):
    t=tail(t)
    if re.search(r'^    sp\w+ = 0xFF;',t,re.M) and t.count(' = 1.0f;\n    sp')>2:
        t=re.sub(r'^    sp40 = m_Scale.y;','    param.field_0x40 = m_Scale.y;',t,flags=re.M)
        t=re.sub(r'(?:^    sp\w+(?:\.unk\w+)? = (?:1\.0f|0|-1|0xFF);\n)+',lambda m:'    tagEFF_PARAM param;\n' if '0xFF' in m.group(0) else '',t,flags=re.M)
        t=re.sub(r', sp, -1, \(cObj',', &param, -1, (cObj',t)
    # a number of a motion from a call that is kept in a register
    for x in set(re.findall(r'(temp_\w+) = getMotionFlag\(\);',t)): t=re.sub(r'\b%s( & 0xFFFF)?'%x,'flag',t)
    # vector * number, stored to another vector
    t=re.sub(r'^( *)cVec v\w+ = \*(\S+);\n(?: *M2C.*\n){4} *cVec v\w+ = .*\n *(temp_\w+) = (?:this \+ 0x330|field_0x330);\n *if \(.*\n(?:.*\n){3} *\}\n',r'\1field_0x330 = VEC(\2) * m_MotionSpeed;\n',t,flags=re.M)
    # places of the vectors of the stack frame
    vs=sorted({int(x,16) for x in re.findall(r'\bv([0-9A-F]{2,3})\b',t)}|{int(x,16) for x in re.findall(r'&unksp([0-9A-F]+)',t)})
    def slot(m):
        o=int(m.group(1),16)
        for v in vs:
            if v<=o<v+16 and (o-v)%4==0: return 'v%X.%s'%(v,'xyzw'[(o-v)//4])
        return m.group(0)
    t=re.sub(r'\bsp([0-9A-F]{2,3})\b(?!\()',slot,t)
    t=re.sub(r'&unksp([0-9A-F]+)',r'&v\1',t)
    t=re.sub(r'ChkLine\(&(v\w+), &(v\w+), ([^,]+), NULL, (\d+)U, (\d+)U, NULL, 0U, NULL, NULL, 0U, NULL, 1U\)',r'ChkLine(\1, \2, \3, 0, \4, \5, 0, 0, 0, 0, 0, 0, true)',t)
    t=re.sub(r'\bunkF0->unk0\b|\bm_pPos->unk0\b','m_pPos->x',t)
    t=re.sub(r'\bunkF0->unk4\b|\bm_pPos->unk4\b','m_pPos->y',t)
    t=re.sub(r'\bunkF0->unk8\b|\bm_pPos->unk8\b','m_pPos->z',t)
    t=re.sub(r'\bunkF0\b','*m_pPos',t)
    t=re.sub(r'(m_WorkVec\[\d\]) = ([^;]*\df);',lambda m:m.group(1)+'.x = '+m.group(2)+';',t)
    # a test of two kinds is a switch
    def two(m):
        i,x,a,b,body,els=m.group(1),m.group(2),m.group(3),m.group(4),m.group(5),m.group(6)
        K=lambda n:'OBJ_ID_EM%02X'%(int(n,16)-0x200) if n.startswith('0x') else n
        ind=lambda s:''.join('    '+l+'\n' for l in s.rstrip('\n').split('\n')) if s.strip() else ''
        return '%sswitch (%s) {\n%scase OBJ_ID_EM00:\n%sdefault:\n%s%s    break;\n%scase %s:\n%scase %s:\n%s%s    break;\n%s}\n'%(i,x,i,i,body,i,i,K(a),i,K(b),els or '',i,i)
    t=re.sub(r'^( *)if \(\((m_EmKind) != (\w+)\) && \(\(\2 < \w+\) \|\| \(\2 != (\w+)\)\)\) \{\n((?:\1 .*\n|\n)*?)\1\}(?: else \{\n((?:\1 .*\n|\n)*?)\1\})?\n',two,t,flags=re.M)
    # the numbers of a motion that are chosen before the call
    for a,b in re.findall(r'SetMotion\(this, (var_\w+), (var_\w+),',t):
        t=re.sub(r'\b%s\b'%a,'motion',t); t=re.sub(r'\b%s\b'%b,'seq',t)
    for a,b in re.findall(r'SetMotion\(this, \(?(\w+) \+ m_pData\)?, \(?(\w+) \+ m_pData\)?,',t):
        t=re.sub(r'\b%s = (\w+(?:\[\d+\])?);'%a,r'motion = \1 + (u32)m_pData;',t); t=re.sub(r'\b%s = (\w+(?:\[\d+\])?);'%b,r'seq = \1 + (u32)m_pData;',t)
        t=t.replace('SetMotion(this, %s + m_pData, %s + m_pData,'%(a,b),'SetMotion(this, motion, seq,')
    t=re.sub(r'm_pData->unk([0-9A-F]+)',lambda m:'m_pData[%d]'%(int(m.group(1),16)//4),t)
    t=re.sub(r'^( *)(field_0x\w+|m_\w+(?:\[\d\])?(?:\.\w)?) = \2 ([-+*]) (.*);$',r'\1\2 \3= \4;',t,flags=re.M)
    # the call that starts a motion
    t=re.sub(r'\(?(m_pData\[\d+\]) \+ m_pData\b\)?',r'\1 + (u32)m_pData',t)
    t=re.sub(r'func_002A8578\(this, (.*), (.*), (\d+), (getMotionFlag\(\)|\w+), (\w+), ([^;]*)\);',r'SetMotion(this, \1, \2, \3, \6, \4, \5);',t)
    t=re.sub(r'^( *)(SetMotion\(.*), getMotionFlag\(\), (\w+\);)',r'\1flag = getMotionFlag();\n\1\2, flag, \3',t,flags=re.M)
    for a,b in re.findall(r'SetMotion\(this, (var_\w+) \+ m_pData, (var_\w+) \+ m_pData,',t):
        t=re.sub(r'\b%s = (m_pData\[\d+\]);'%a,r'motion = \1 + (u32)m_pData;',t); t=re.sub(r'\b%s = (m_pData\[\d+\]);'%b,r'seq = \1 + (u32)m_pData;',t)
        t=t.replace('SetMotion(this, %s + m_pData, %s + m_pData,'%(a,b),'SetMotion(this, motion, seq,')
    # the same two registers for every pair of numbers of a motion
    t=re.sub(r'^( *)(var_\w+) = (m_pData\[\d+\]);\n *(var_\w+) = (m_pData\[\d+\]);\n *motion = \2 \+ m_pData;\n *seq = \4 \+ m_pData;',r'\1motion = \3 + (u32)m_pData;\n\1seq = \5 + (u32)m_pData;',t,flags=re.M)
    for a,b in set(re.findall(r'^ *motion = (var_\w+) \+ m_pData;\n(?: *m_\w+(?:\[\d\])? = \w+;\n)*? *seq = (var_\w+) \+ m_pData;',t,re.M)):
        t=re.sub(r'^ *(motion|seq) = (%s|%s) \+ m_pData;\n'%(a,b),'',t,flags=re.M)
        t=re.sub(r'\b%s = (m_pData\[\d+\]);'%a,r'motion = \1 + (u32)m_pData;',t); t=re.sub(r'\b%s = (m_pData\[\d+\]);'%b,r'seq = \1 + (u32)m_pData;',t)
    t=re.sub(r'func_0027DD10\(\W*unk740, ','m_pEm63->setShootWait(',t); t=re.sub(r'func_0027EA50\(\W*unk744, ','m_pEm66->setMotion(',t)
    t=re.sub(r'func_0012C530\((\w+)\) == 0','!\\1->isPl03()',t)
    # stores between the load of m_pData and the call: motion and seq first
    t=re.sub(r'^( *)flag = getMotionFlag\(\);\n((?:\1[^;(\n]*;\n){1,9}?)\1SetMotion\(this, (m_pData[^,]*), (m_pData[^,]*),',r'\1flag = getMotionFlag();\n\1motion = \3;\n\1seq = \4;\n\2\1SetMotion(this, motion, seq,',t,flags=re.M)
    t=re.sub(r'\(u32\) \((irand\(\) % \d+)\)',r'\1',t)
    t=re.sub(r' *var_\w+ = (?:&CoreSave|\(cCoreSave \*\)0x\w+);\n','',t)
    t=re.sub(r'^( *)(\w+) = \w+(?:->|\.)getGameLevel\(\);\n *switch \(\2\) \{\n((?:.*\n){10,22}?)\1\}\n',lambda m:m.group(1)+'scaleTurnTime();\n' if '0.75f' in m.group(3) and '0.9f' in m.group(3) else m.group(0),t,flags=re.M)
    t=re.sub(r'^    \? .*;\n\n?','',t,flags=re.M)
    for k in ('u32 seq','u32 motion','u16 flag'):
        if re.search(r'^ *%s = '%k.split()[1],t,re.M) and '    %s;\n'%k not in t: t=t.replace('{\n','{\n    %s;\n'%k,1)
    t=re.sub(r'^( *)(\S+) = \2 \+ \((.*)\);$',r'\1\2 += \3;',t,flags=re.M)
    t=re.sub(r'^( *)(temp_[fv]\w+) = (\S+) ([-+]) (.*);\n((?:\1[^;\n]*;\n){0,4}?) *\3 = \2;\n(.*)',lambda m:m.group(6) + m.group(1)+m.group(3)+' '+m.group(4)+'= '+m.group(5)+';\n'+re.sub(r'\b%s\b'%m.group(2),lambda q:m.group(3),m.group(7)),t,flags=re.M)
    t=t.replace('m_Flag |= 0x10000;','m_Flag |= 0x10000;')
    t=t.replace('NULL','0').replace('m_Flag |= 0x800000;','m_Flag |= FLAG_ARMOR;')
    t=re.sub(r'\b0x3([67][0-9A-F])\b',r'OBJ_ID_OM\1',t).replace('func_0026AA30(','createWeapon(')
    t=re.sub(r'^( *)\w+ = (createWeapon\(\w+\));\n *if \(\w+ != 0\) \{\n( *func_0026B240\()\w+',r'\1cOmWeapon *pWeapon = \2;\n\1if (pWeapon) {\n\3pWeapon',t,flags=re.M)
    t=re.sub(r'(func_0026B240\(.*, )0x10\)',r'\g<1>16)',t)
    t=re.sub(r'(m_\w+|field_0x\w+) = (\d+)U;',r'\1 = \2;',t)
    t=re.sub(r'temp_\w+ = (\*Getplayer\(\)->m_pPos);\n(.*Turn_dest\()temp_\w+, \(Getplayer\(\)\)->',r'\2\1, Getplayer()->',t)
    t=re.sub(r'(m_\w+(?:\[\d\])?|field_0x\w+) != 0\)',r'\1)',t)
    t=re.sub(r'^( *)\w+ = (g_EmManage\.\w+\(\)|\(cEmManage \*\)0x\w+|&g_EmManage);\n','',t,flags=re.M)
    t=re.sub(r'\(?func_00293120\(\w+\) != 0\)? \|\| \(?\w+->CkPlCatched\(\) != 0\)?','g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()',t)
    t=re.sub(r' == 0\) \{',r' == 0) {',t)
    return t
def player(t):
    """The last words for pl00: names of the helpers, vectors, tests."""
    t=re.sub(r'\(?m_pData\[(\d+)\] \+ \(u32\)\s?m_pData\)?',r'DATA(\1)',t)
    # one number of a motion that is chosen before the call
    def one(m):
        body,a,b,rest=m.group(1),m.group(3),m.group(4),m.group(5)
        return re.sub(r'\b(%s|%s) = m_pData\[(\d+)\];'%(a or '~',b),lambda k:('motion' if k.group(1)==a else 'seq')+' = DATA(%s);'%k.group(2),body)+m.group(2)+('motion, ' if a else '')+'seq,'+rest
    t=re.sub(r'((?:.*\n){1,14}?)( *SetMotion\(this, )(?:\((var_\w+) \+ m_pData\), )\((var_\w+) \+ m_pData\),(.*)',one,t)
    m=re.search(r'SetMotion\(this, (DATA\(\d+\)), \((var_\w+) \+ m_pData\),',t)
    if m:
        t=t.replace(m.group(0),'SetMotion(this, %s, seq,'%m.group(1)); t=re.sub(r'\b%s = m_pData\[(\d+)\];'%m.group(2),r'seq = DATA(\1);',t)
    t=re.sub(r'func_002A8578\((m_pThrowObj), (.*?), (\w+), 0, 0, 0\.0f\);',r'SetMotion(\1, \2, \3, 0.0f, 0, 0);',t)
    t=t.replace('D_00747A0C != 0','Sys.m_Language != cSys::LANGUAGE_JP').replace('D_00747A0C == 0','Sys.m_Language == cSys::LANGUAGE_JP').replace('D_00747A24 |= 8;','Sys.m_Flag584 |= 1 << cSys::FLAG584_GAME_OVER;')
    # is it an enemy
    t=re.sub(r'^( *)(temp_\w+) = (\S+)->unk2FE;\n *(var_\w+) = 0;\n *if \(\2 >= 0x200\) \{\n *\4 = \2 < 0x300;\n *\}\n( *)if \(\4 & 0xFF\)',r'\1if (isIdInRange(\3->m_Id, OBJ_ID_EM, OBJ_ID_OM))',t,flags=re.M)
    # how far the target is
    t=re.sub(r'^ *(temp_\w+) = m_pTarget->unk214;\n(.*)\1->unk6C\(m_pTarget \+ \1->unk68, m_pTarget\)',r'\2*m_pTarget->getLockOnPos()',t,flags=re.M)
    # vectors
    t=re.sub(r'^( *)M2C_ERROR\(.* lqc2 \$vf4.*\n.*lqc2 \$vf5.*\n.*vadd\.xyz \$vf4, \$vf4, \$vf5.*\n.*sqc2 \$vf4.*\n',r'\1*m_pPos += m_pCatchEm->m_FramePosDiff;\n',t,flags=re.M)
    t=re.sub(r'^( *)temp_a0 = this \+ 0x490;\n((?:.*\n){0,3}?) *if \(temp_a0 != \*m_pPos\) \{\n(?:.*\n){3} *\}\n',r'\2\1m_PosOld = *m_pPos;\n',t,flags=re.M)
    t=re.sub(r'^( *)if \(&sp(\w+) != \*m_pPos\) \{\n(?:.*\n){3} *\}\n',r'\1sp\2 = *m_pPos;\n',t,flags=re.M)
    def catch(m):
        i,lines,mode,ang,ex=m.group(1),m.group(2),m.group(3),m.group(4),m.group(5)
        d={k:v for k,v in re.findall(r'sp(\w*) = (.*);',lines)}
        x=d.get('0',ex); y=d.get('4','0.0f'); f=lambda v:'0.0f' if v in('0',None) else v
        a=d.get(ang[2:]) if ang.startswith('sp') else ang
        return '%ssetCatchPos(m_pCatchEm, cVec(%s, %s, %s), %s, %s);\n'%(i,f(x),f(y),f(d.get('8')),mode,f(a))
    t=re.sub(r'^( *)((?:sp\w? = .*;\n *){2,4})setCatchPos\(m_pCatchEm, sp, (\w+), ([^,]*?)(?:, /\* extra\? \*/ (.*))?\);\n',catch,t,flags=re.M)
    t=re.sub(r'GetPlMotion\(->unk694, (\w+), (\w+(?:\.\w+)?), (\w+(?:\.\w+)?)\)',lambda m:'m_pCatchEm->GetPlMotion((EM00_PLMOT_TYPE)%s, %s, %s)'%(m.group(1),*['0.0f' if x.startswith('sp') else x for x in m.groups()[1:]]),t)
    t=re.sub(r'm_pCatchEm->unk11([048])',lambda m:'m_pCatchEm->m_Scale.'+'xyz'[int(m.group(1))//4],t)
    t=re.sub(r'= \((?:f32|u16)\) (m_\w+|field_\w+|\*?m_pPos)',r'= \1',t)
    t=re.sub(r'(m_\w+|field_\w+) = \1 - 1;',r'\1--;',t)
    t=t.replace('m_ModelFlag |= 0x10000','m_ModelFlag |= 0x10000').replace('(checkCommand(1) != 0)','(checkCommand(1))').replace('(checkCommand(0) != 0)','(checkCommand(0))').replace('(isAttackHit(0) != 0)','(isAttackHit(0))').replace('(isAttackHit(0) != 0','(isAttackHit(0)')
    t=re.sub(r'(addGameLevelPoint\(|field_0x648 = |m_StateTimer = |m_StateCount = |SeCall\(\(eSeBlk\)\d, )0x([0-9A-F]+)\b',lambda m:m.group(1)+str(int(m.group(2),16)),t)
    t=re.sub(r'setAttack([12])\(\((m_AttackRate \* \S+)\),',r'setAttack\1((int)(\2),',t)
    t=re.sub(r'\((m_\w+(?:\[\d\])?|field_0x\w+|!m_\w+)\) (&&|\|\|) ',r'\1 \2 ',t); t=re.sub(r'(&&|\|\|) \((!?m_\w+(?:\[\d\])?|field_0x\w+)\)',r'\1 \2',t)
    t=re.sub(r' (field_0x3(?:30|b8)|m_WorkVec\[\d\])(\.\w)? = 0;',lambda m:' %s%s = 0.0f;'%(m.group(1),m.group(2) or '.x'),t)
    # the seven states in which an enemy holds him and the buttons free him
    t=re.sub(r'setCatchPos\(m_pCatchEm, sp, (\d), (\w+), /\* extra\? \*/ (\S+), /\* extra\? \*/ (\S+), /\* extra\? \*/ (\S+), /\* extra\? \*/ 1\.0f\);',lambda m:'setCatchPos(m_pCatchEm, cVec(%s, %s, %s), %s, %s);'%(m.group(3),'0.0f' if m.group(4)=='0' else m.group(4),m.group(5),m.group(1),m.group(2)),t)
    if '            var_v1 = 0x3E7;' in t:
        t=re.sub(r'\bvar_v1 = 0x3E7;','var_v1 = 999;',t).replace('(var_v1 < m_WorkI[0])','(m_WorkI[0] > var_v1)')
        t=re.sub(r'\bvar_v1\b','wait',t).replace('{\n','{\n    int wait;\n',1)
    t=re.sub(r'\bvar_f0 = (\S+;\n *break;)',r'm_MotionSpeed = \1',t).replace('        m_MotionSpeed = var_f0;\n','')
    b=re.search(r'^ *var_v0 = m_Rno2 \+ 1;\n(block_\d+):\n( *)m_Rno2 = var_v0;\n',t,re.M)
    if b:
        t=t.replace(b.group(0),b.group(2)+'m_Rno2++;\n')
        t=re.sub(r'^( *)var_v0 = (\d);\n *if \((.*)\) \{\n( *)goto %s;'%b.group(1),r'\1if (\3) {\n\4m_Rno2 = \2;',t,flags=re.M)
    b=re.search(r'^(block_\d+):\n( *m_Rno2\+\+;\n)( *\}\n)',t,re.M)
    if b and '            goto %s;'%b.group(1) in t: t=re.sub(r'^ *goto %s;\n'%b.group(1),b.group(2),t.replace(b.group(0),b.group(2)+b.group(3)),flags=re.M)
    t=re.sub(r'\n    default:\n        return;\n    \}\n\}\n$','\n        break;\n    }\n}\n',t); t=t.replace('        break;\n        break;\n','        break;\n')
    def turn(m):
        i=m.group(1); f=lambda v:'0.0f' if v=='0' else v
        d=dict(re.findall(r'sp(\w) = (.*);',m.group(2)))
        L=['cVec pos;']+['pos.%s = %s;'%(c,f(d[k])) for k,c in (('0','x'),('4','y'),('8','z'))]+['sceVu0ApplyMatrix(pos, m_pCatchEm->m_Mtx, pos);','m_pPos->x = pos.x;','m_pPos->z = pos.z;','m_Rot.y = m_pCatchEm->m_Rot.y + PI;','m_Rot.y = Adjust_theta(m_Rot.y);']
        return ''.join(i+l+'\n' for l in L)
    t=re.sub(r'^( *)M2C_ERROR\(.* sqc2 \$vf0, \(\$sp\) \*/\);\n((?: *sp\w = .*;\n){3}) *sceVu0ApplyMatrix\(sp, m_pCatchEm \+ 0x80, sp\);\n *m_pPos->x = .*\n *m_pPos->z = .*\n *(temp_f0) = m_pCatchEm->m_Rot\.y \+ PI;\n.*\n.*\n',turn,t,flags=re.M)
    t=re.sub(r'^ *\?32 sp0;\n+','',t,flags=re.M).replace('m_pCatchEm->unk54A','m_pCatchEm->m_Hp')
    t=t.replace('func_002DB7A8();','func_002DB7A8(m_pCatchEm);') if 0 else t
    if t.count('m_pCatchEm')>1:
        t=re.sub(r'\bm_pCatchEm\b','em',t); t=re.sub(r'^((?:void .*\n)?(?:    \w+ ?\w+;\n)*)\n?',lambda m:m.group(1)+'    cEm00 *em = m_pCatchEm;\n',t,count=1)
    if not re.search(r'^    \w+ ?\**\w+;\n\n',t,re.M): t=re.sub(r'(\{\n(?:    (?:u32|u16) \w+;\n)+)(?!\n)',r'\1\n',t,count=1)
    if re.search(r'\bseq\b',t) and '    u32 seq;' not in t: t=t.replace('{\n','{\n    u32 seq;\n\n',1)
    if re.search(r'\bmotion\b',t) and '    u32 motion;' not in t: t=t.replace('{\n','{\n    u32 motion;\n',1)
    return re.sub(r'^    return (checkCommand.*)',r'    \1',t,flags=re.M)
def raw(a):
    """What m2c wrote for a function, with the pointers of the vectors; scratch/d/ADDR.raw keeps it: delete it after a rename."""
    f='scratch/d/%s.raw'%a[2:].upper(); os.makedirs('scratch/d',exist_ok=True)
    if os.path.exists(f): return open(f,encoding='utf-8').read()
    def run(*o): return subprocess.run(['python3','tools/funcasm.py','main:'+a]+list(o),stdout=subprocess.PIPE,env=dict(os.environ,CAP='0')).stdout.decode()
    t='\n'+bases(run('--draft'),run())
    open(f,'w',encoding='utf-8').write(t)
    return t
def bases(t,s):
    """m2c does not say what the registers of its unknown vector instructions hold: read it from the assembly."""
    S=[re.sub(r'^\s*/\*.*?\*/\s*','',l).strip() for l in s.split('\n')]; L=[l.split('#')[0].strip() for l in S]
    V=r'(?:lqc2|sqc2)\s+\$vf\d+, (?:(0x\w+))?\((\$\w+)\)'
    L=[l.replace(', 0x0($',', ($') for l in L]
    at=[i for i,l in enumerate(L) if re.match(V,l)]
    def val(i,r,n=0):
        """the vector that the register r points to in line i"""
        if n>6: return None
        for j in range(i-1,-1,-1):
            l=L[j]
            m=re.match(r'(\w+(?:\.\w+)?)\s+(\$\w+)(?:, (.*))?$',l)
            if r=='$v0' and l.startswith('jal') and j<i-1:
                m=re.match(r'jal\s+(\w+)',l); return 'CALL '+m.group(1).split('__')[0] if m else None
            if not m or m.group(2)!=r or m.group(1).startswith(('sw','sb','sh','sd','sq','beq','bne','bgt','blt','bge','ble','c.')): continue
            if m.group(1)!='lw' and re.match(r'(?:beq|bne|b)\w*\s',L[j-1]) and 'l ' in L[j-1].split('$')[0]: pass
            o,x=m.group(1),m.group(3) or ''
            if o=='daddu' and x.endswith('$zero'): 
                y=x.split(',')[0]
                return 'this' if y=='$a0' and j<45 else val(j,y,n+1)
            q=re.match(r'(0x\w+)?\((\$\w+)\)',x)
            if o=='lw' and q:
                b=val(j,q.group(2),n+1)
                if not b: return None
                b={'this':'','CALL Getplayer':'Getplayer()->'}.get(b,b.strip('*&')+'->' if not b.startswith('CALL') else None)
                if b is None: return None
                k=int(q.group(1) or '0',16); return '*'+b+(off.get(k,'unk%X'%k) if k!=0xF0 else 'm_pPos')
            q=re.match(r'(\$\w+), (0x\w+)$',x)
            if o=='addiu' and q:
                if q.group(1)=='$sp': return 'sp%X'%int(q.group(2),16)
                b=val(j,q.group(1),n+1)
                b={'this':'','CALL Getplayer':'Getplayer()->','*m_pEm63':'m_pEm63->'}.get(b)
                return None if b is None else b+str(off.get(('v',int(q.group(2),16)),'unk%X'%int(q.group(2),16)))
            q=re.search(r'%lo\((\w+)\)',x)
            return q.group(1) if q and o=='addiu' else None
        return 'this' if r=='$a0' else None
    def num(i,r,n=0):
        """the number in the register r in line i"""
        for j in range(i-1,-1,-1):
            m=re.match(r'([\w.]+)\s+(.*)$',L[j])
            if not m or n>5: continue
            o,x=m.group(1),m.group(2).split(', ')
            if o in('mfc1','mtc1') and x[0 if o=='mfc1' else 1]==r:
                if o=='mfc1': return num(j,x[1],n+1)
                c=re.search(r'# (-?[\d.e-]+)f$',S[j]); return (c.group(1) if '.' in c.group(1) else c.group(1)+'.0')+'f' if c else '0.0f' if x[0]=='$zero' else None
            if x[0]!=r or o.startswith(('swc1','c.')): continue
            q=re.match(r'(0x\w+)?\((\$\w+)\)',x[-1])
            if o=='lwc1' and q:
                b=val(j,q.group(2)); k=int(q.group(1) or '0',16)
                return off.get(k) if b=='this' else 'Getplayer()->'+off.get(k,'unk') if b=='CALL Getplayer' else None
            if o in('mul.s','add.s','sub.s'):
                a,b=num(j,x[1],n+1),num(j,x[2],n+1)
                return '(%s %s %s)'%(a,{'m':'*','a':'+','s':'-'}[o[0]],b) if a and b else None
            if o=='mov.s': return num(j,x[1],n+1)
            return None
    sc=[i for i,l in enumerate(L) if l.startswith('qmtc2')]
    if len(sc)==len(re.findall(r'M2C_ERROR\(/\* unknown instruction: qmtc2',t)):
        it=iter(sc)
        def f(m):
            i=next(it); r=re.search(r'\$\w+',L[i]).group(0); x=num(i,r)
            return m.group(0) if not x else re.sub(r'\$\w+,','{'+(x[1:-1] if x[0]=='(' else x).replace('\\','')+'},',m.group(0),count=1)
        t=re.sub(r'M2C_ERROR\(/\* unknown instruction: qmtc2[^;]*;',f,t)
    P=re.compile(r'(M2C_ERROR\(/\* unknown instruction: '+V+')')
    ms=list(P.finditer(t))
    if len(ms)!=len(at): return t
    out='';k=0
    for m,i in zip(ms,at):
        x=re.match(V,L[i]); n=None
        if x.group(2)!='$sp' and re.sub(r'\s+',' ',L[i])==m.group(1).split(': ')[1]:
            b=val(i,x.group(2))
            if b and not b.startswith('CALL'): n=b if b.startswith('*') else '*&'+b
            if b=='this' or b and 'unk' in b and not x.group(1): n=None
            if x.group(1): n=(lambda z:'*&'+z if z else None)(off.get(('v',int(x.group(1),16))) if b=='this' else None)
        out+=t[k:m.start()]+(m.group(1)[:m.group(1).index(', ')+2]+'{'+n[1:].lstrip('&') +'}' + ('*' if n[1]!='&' else '') if n else m.group(1)); k=m.end()
    return out+t[k:]
def jumps(t):
    """The compiler joins equal ends of blocks: write them out where a draft jumps to them."""
    ind=lambda l: len(l)-len(l.lstrip(' '))
    size=len(t)
    for _ in range(12):
        if len(t)>2*size+4000: break
        ls=t.split('\n'); lab={}
        for i,l in enumerate(ls):
            m=re.match(r'(block_\d+):$',l)
            if not m: continue
            body=[]; k=i+1
            while k<len(ls) and len(body)<26:
                x=ls[k]
                n=re.match(r'(block_\d+):$',x)
                if n: body.append(' '*(ind(body[-1]) if body else 0)+'goto %s;'%n.group(1)); break
                if body and ind(x)<ind(body[0]) or re.match(r' *(?:case .*|default):$',x) and ind(x)<=ind(body[0] if body else x): body=None; break
                body.append(x)
                if ind(x)==ind(body[0]) and re.match(r' *(?:return\b.*|break|goto \w+);$',x): break
                k+=1
            else: body=None
            if body and not any('goto %s;'%m.group(1) in b for b in body) and len(body)<=(26 if t.count('goto %s;'%m.group(1))<3 else 14): lab[m.group(1)]=body
        out=[]; done=False
        for i,l in enumerate(ls):
            m=re.match(r'( *)goto (block_\d+);$',l)
            if m and m.group(2) in lab:
                b=lab[m.group(2)]; d=ind(l)-ind(b[0]); done=True
                out+=[' '*max(0,ind(x)+d)+x.lstrip(' ') if x.strip() else x for x in b]
            else: out.append(l)
        t='\n'.join(out)
        used=set(re.findall(r'goto (block_\d+);',t))
        t='\n'.join(l for l in t.split('\n') if not re.match(r'(block_\d+):$',l) or l[:-1] in used)
        if not done: break
    # a result that is set and given back
    for _ in range(3):
        t=re.sub(r'^ *(var_\w+) = (-?\w+);\n((?:(?! *(?:break|return|goto))[^{}\n:]*;\n){0,12})( *)return \1;',lambda m:m.group(3)+m.group(4)+'return %s;'%m.group(2),t,flags=re.M)
        t=re.sub(r'^( *)(field_0x\w+ = [^;]*;|var_\w+ = [^;]*;|temp_\w+ = [^;]*;|m_MutekiTime = [^;]*;|m_\w*Time = [^;]*;)\n(?=\1m_Rno\d = )((?:\1m_Rno\d = [^;\n]*;\n)+)',lambda m:m.group(0) if m.group(3).count('\n')>3 else m.group(3)+m.group(1)+m.group(2)+'\n',t,flags=re.M)
    def rno(m):
        v=dict(re.findall(r'm_Rno(\d) = (?:\(s8\) )?([^;]*);',m.group(0)))
        return m.group(0) if len(v)<4 else '%s%s%s);\n'%(m.group(1),RNO,', '.join(num(v[k]) for k in '0123'))
    t=re.sub(r'^( *)m_Rno\d = [^;]*;\n(?:\1m_Rno\d = [^;]*;\n){3}',rno,t,flags=re.M)
    t=re.sub(r'^( *)if \(m_HpOld >= m_HpMax\) \{\n.*\n *\} else \{\n.*\n *\}\n',r'\1setHp(m_HpOld);\n',t,flags=re.M)
    t=re.sub(r'\(var_v0 = \d+, (\([^()]*(?:\([^()]*(?:\([^()]*\)[^()]*)*\)[^()]*)*\))\)',r'\1',t)
    t=re.sub(r'\(var_v0 = \d+, (!.*?\))\)(?= [&|])',r'\1',t)
    # the arms of ? : and copies of a vector
    t=re.sub(r'^( *)(temp_\w+) = (?:this \+ (0x\w+)|(\S+));\n((?:.*\n){0,2}?) *if \(\2 != ([^)]*)\) \{\n.* = .*x;\n.*\n.*\n *\}\n',lambda m:'%s%s%s = %s;\n'%(m.group(5),m.group(1),off.get(('v',int(m.group(3),16)),off.get(int(m.group(3),16),m.group(3))) if m.group(3) else m.group(4),m.group(6)),t,flags=re.M)
    t=t.replace('(bitwise f32) ','').replace('D_005CB010','g_HeatSys.m_HeatMode').replace('m_pDamageTake->unk46','m_pDamageTake->field_0x46')
    t=re.sub(r'\(\((\w+) \^ (\d+)\) != 0\) \? 0 : 1',r'\1 == \2',t)
    t=re.sub(r'func_0012C748\((.*?)\) == 0',r'!\1->func_0012C748()',t)
    t=re.sub(r'(?<!:)\b(isDizzy|isKind)\(([^()]*)\) == 0',r'!\1(\2)',t)
    t=re.sub(r'\(Getplayer\(\)\)',r'Getplayer()',t).replace('g_EmManage.unk5B5 != 0','g_EmManage.field_0x5b5').replace('unk54A','m_Hp')
    t=re.sub(r'g_EmManage\.(\w+)\(\) != 0',r'g_EmManage.\1()',t)
    t=re.sub(r'(?<=[ (])(\d+|0x[0-9A-F]+)U\b',r'\1',t)
    return t
def names():
    """address -> method of the other classes"""
    import glob
    d={}
    for f in glob.glob('config/symbols/*.csv')+['config/symbols.csv']:
        for l in open(f):
            q=l.strip().split(',')
            m=len(q)>2 and re.match(r'(\w+?)__(F|\d+)([a-zA-Z]\w*)',q[2])
            if m and q[1].startswith('0x') and q[0]=='main' and not m.group(1).startswith('func_'): d['%08X'%int(q[1],16)]=(m.group(1),m.group(2)=='F')
    return d
def hurt(t):
    """The states after a blow: energy, player, the things that hang on it, the code behind the switch."""
    t=re.sub(r'\b0U\b','0',t).replace('g_HeatSys->','g_HeatSys.')
    for x in set(re.findall(r'^ *(temp_\w+) = Getplayer\(\);',t,re.M)):
        t=re.sub(r'\b%s->unk([0-9A-F]+)'%x,lambda m:'pPl->'+mem(m),t); t=re.sub(r'\b%s\b'%x,'pPl',t)
    t=re.sub(r'pPl->unk([0-9A-F]+)',lambda m:'pPl->'+('m_MotionSpeed' if m.group(1)=='5A8' else mem(m)),t)
    t=re.sub(r'\((?:u8|s32|u16)\) (pPl->m_Rno\d|field_0x\w+|m_\w+)',r'\1',t)
    for o,n in ((0xA8,'decHp'),(0xB0,'getDamageTake'),(0xC0,'setAnger'),(0xC8,'isDamage'),(0xE0,'isDeadHit')):
        t=re.sub(r'\bunk214->unk%X\(this \+ unk214->unk%X(?:, )?'%(o+4,o),n+'(',t)
    t=re.sub(r'\bunk1644\b','m_Set.m_Flag',t).replace('m_Set.m_Flag & 0x800000','m_Set.m_Flag & SET_FLAG_DEVIL_EVENT')
    t=re.sub(r'(?<=decHp\()0x(\w+)',lambda m:str(int(m.group(1),16)),t)
    t=re.sub(r'(?<=m_Hp )([<>=]+ )0x(\w+)',lambda m:m.group(1)+str(int(m.group(2),16)),t)
    t=re.sub(r'^( *)(temp_\w+) = pPl->m_MotionSpeed;\n *m_MotionSpeed = \2;\n *SetMotionStep\(this, \2\);',r'\1m_MotionSpeed = pPl->m_MotionSpeed;\n\1SetMotionStep(this, m_MotionSpeed);',t,flags=re.M)
    t=t.replace('zbufEnd','m_pEm63').replace('(->unk740','(m_pEm63')
    # its place moves with the player
    t=re.sub(r'^( *)M2C_ERROR\(/\* unknown instruction: lqc2 \$vf4, \((\$\w+)\) \*/\);\n.*lqc2 \$vf5, .*\n.*vadd\.xyz \$vf4, \$vf4, \$vf5.*\n.*sqc2 \$vf4, \(\2\) \*/\);',r'\1*m_pPos += pPl->m_FramePosDiff;',t,flags=re.M)
    d=names()
    t=re.sub(r'\bfunc_(00\w{6})\((m_pEm\w+|field_0x\w+|pPl|m_pDamageTake)(?:, )?',lambda m:'%s->%s('%(m.group(2),d.get(m.group(1),('func_'+m.group(1),))[0]),t)
    t=re.sub(r'\bfunc_(00\w{6})\(&(g_\w+|Snd|Sys|CoreSave)(?:, )?',lambda m:'%s.%s('%(m.group(2),d.get(m.group(1),('func_'+m.group(1),))[0]),t)
    t=re.sub(r'\bfunc_(00\w{6})\(this(?:, )?',lambda m:m.group(0) if m.group(1) not in d else d[m.group(1)][0]+('('+m.group(0).split('(')[1] if d[m.group(1)][1] else '('),t)
    t=re.sub(r'\bfunc_(00\w{6})\(',lambda m:d[m.group(1)][0]+'(' if m.group(1) in d else m.group(0),t)
    t=re.sub(r'SetMotionEffect\(this, 0x(\w+), (\w+)',lambda m:'SetMotionEffect(this, eEffDataType_%s, (eEffId)%s'%(m.group(1),m.group(2)),t)
    t=re.sub(r'\b(KillEffect\(this, \w+), (\d)\)',r'\1, eEspEraseMode_\2)',t); t=t.replace('pPl->clearMotionCam(0, 1U)','((pl00 *)pPl)->clearMotionCam(0, 1)').replace(', 0, 2, 0);',', 0, eEspEraseMode_2, 0);')
    t=re.sub(r'\(s16\) (m_Hp|m_Stun)\b',r'\1',t)
    # sounds
    for x in set(re.findall(r'^ *(var_\w+) = (?:&Snd|\(cSnd \*\)0x\w+);',t,re.M)):
        t=re.sub(r'^ *%s = (?:&Snd|\(cSnd \*\)0x\w+);\n'%x,'',t,flags=re.M); t=re.sub(r'\b%s->'%x,'Snd.',t)
    t=re.sub(r'\(s16\) \(GetSeqSEBase\(this\) \+ (\w+)\)',lambda m:'(s16)(GetSeqSEBase(this) + %d)'%int(m.group(1),0),t)
    t=re.sub(r'SeCall\(([01]), (.*?), this,',lambda m:'SeCall(%s, %s, *this,'%(('SE_BLK_0','SE_BLK_EM')[int(m.group(1))],m.group(2)),t)
    # a member that is loaded once, tested or handed on
    for _ in range(2):
        for x in set(re.findall(r'^ *(temp_\w+) = [\w\[\]\.]+;$',t,re.M)):
            v=set(re.findall(r'^ *%s = (.*);$'%x,t,re.M))
            if len(v)==1 and len(re.findall(r'^ *%s = '%x,t,re.M))==1 and not re.match(r'\d|sp',min(v)):
                t=re.sub(r'^ *%s = .*;\n'%x,'',t,flags=re.M); t=re.sub(r'\b%s\b'%x,min(v).replace('\\','\\\\'),t)
    t=re.sub(r'^( *)(temp_\w+) = (.*);\n *(\w+(?:\[\d\])?) = \2;\n( *(?:if|switch) \()\2\b',r'\1\4 = \3;\n\5\4',t,flags=re.M)
    # the end that the arms share: behind the switch
    m=re.search(r'^    default:\n(?:block_(\d+):\n)?((?: {8}.*\n|block_\d+:\n)+)(?=    (?:case|\}))',t,re.M)
    if m and re.search(r'^    switch \(m_Rno2',t,re.M) and '    case' in t[m.end():]:
        h=t[:m.start()]; r=t[m.end():]; b=m.group(1); body=re.sub(r'^        (?:break;|return[^;]*;)\n\Z','',m.group(2),flags=re.M)
        if not re.search(r'(?:break|return);\n$',h): h+='        break;\n'
        if b: h=h.replace('goto block_%s;'%b,'break;'); r=r.replace('goto block_%s;'%b,'break;')
        k=r.rstrip()
        if k.endswith('    }\n}'): t=h+k[:-1]+re.sub(r'^    ','',body,flags=re.M)+'}\n'
    # a function without a result
    if re.search(r'^void ',t,re.M):
        t=re.sub(r'^( *)return (\w[\w.]*\(.*\));',r'\1\2;\n\1return;',t,flags=re.M); t=re.sub(r'^( *)return [^;\n]+;',r'\1return;',t,flags=re.M)
        t=re.sub(r'\n    return;\n\}\s*$','\n}\n',t)
    t=re.sub(r'^( *)\} else \{\n *return;\n *\}\n( *)break;\n    \}\n\}',r'\1}\n\2break;\n    }\n}',t,flags=re.M)
    for _ in range(4):
        t=re.sub(r'^( *)goto (block_\d+);\n((?: *\}\n)*)\2:\n',r'\3\2:\n',t,flags=re.M)
        for b in set(re.findall(r'^(block_\d+):$',t,re.M)):
            if not re.search('goto %s;'%b,t): t=re.sub(r'^%s:\n'%b,'',t,flags=re.M)
    t=re.sub(r'^( *)m_Rno(\d) = (\w+);\n *m_Rno(\d) = (\w+);\n *m_Rno(\d) = (\w+);\n *m_Rno(\d) = (\w+);',rno,t,flags=re.M)
    t=re.sub(r'((?:isDizzy|ckDown|moveMotion|setNextAttack|func_00\w+|irand|decHp)\((?:this)?\)) != 0\)',r'\1)',t)
    t=re.sub(r'^( *)(\w+(?:\[\d\])?) = \2 - 1;',r'\1\2--;',t,flags=re.M)
    t=re.sub(r'\((!?\w+\([^()]*\)|\w+(?:\[\d\])?)\) (&&|\|\|)',r'\1 \2',t); t=re.sub(r'(&&|\|\|) \((!?\w+\([^()]*\)|\w+(?:\[\d\])?)\)(?=\)| [&|])',r'\1 \2',t)
    for x,n in re.findall(r'^ *(temp_\w+) = (getDamageTake)\(\);',t,re.M): t=re.sub(r'\b%s\b'%x,'pTake',t).replace('    pTake = ','    cDamageTake *pTake = ',1)
    t=re.sub(r'if \(m_PartsNum > (\w+)\) \{\n *(\w+) = m_ppParts->unk\w+;\n *\} else \{\n *\2 = 0;\n *\}',lambda m:'%s = getParts(%d);'%(m.group(2),int(m.group(1),0)),t)
    t=re.sub(r'(\w+) = m_PartsNum > (\w+);\n *if \(\1 != 0\) \{\n *\1 = m_ppParts;\n *(\w+) = \1->unk\w+;\n *\} else \{\n *\3 = 0;\n *\}',lambda m:'%s = getParts(%d);'%(m.group(3),int(m.group(2),0)),t)
    if 'pPl' in t: t=t.replace('{\n','{\n    cPlBase *pPl;\n',1); t=re.sub(r'    cPlBase \*pPl;\n((?:    .*;\n)*?)    pPl = Getplayer\(\);\n',r'\1    cPlBase *pPl = Getplayer();\n',t)
    return t
def rno(m):
    d=dict(zip(m.groups()[1::2],m.groups()[2::2]))
    return '%ssetRno(this, %s);'%(m.group(1),', '.join(num(d[k]) for k in '0123')) if len(d)==4 else m.group(0)
if __name__=='__main__':
    sys.path.insert(0,'tools')
    os.makedirs('scratch/d',exist_ok=True)
    from concurrent.futures import ThreadPoolExecutor
    def one(a):
        t=raw(a)
        m=re.search(r'^[\w ?]+\**func_\w+\([^;]*\{',t,re.M); i=m.start() if m else 0
        x=late(tidy(conv(late0(t[i:]))))
        open('scratch/d/%s.c'%a[2:].upper(),'w',encoding='utf-8').write(jumps(player(x) if PL else hurt(x)))
    with ThreadPoolExecutor(4) as e: list(e.map(one,sys.argv[1:]))
