import re
F={0x2:('FLAG_ACTIVE','CkActive: it has noticed the player'),
0x20:('FLAG_NO_FLINCH','GUESS: the name; as SEQ_JUMP: a blow only shakes it'),
0x1000:('FLAG_NO_AREA_BLOW','the blow of setAreaBlow does not hit it'),
0x8000:('FLAG_REST','it waits at its place and has not noticed the player; far away it is not drawn'),
0x10000:('FLAG_NO_GROUND','it does not fall and is not put on the ground'),
0x20000:('FLAG_NO_WALL','walls do not stop it'),
0x40000:('FLAG_HELPLESS','GUESS: the name; every blow counts double, SEQ_WEAK, and it cannot become angry'),
0x80000:('FLAG_WAITED_NEAR','R1_waitPlayerNear was there; only once'),
0x100000:('FLAG_BLOW_ON','moveAttack: a blow can hit now'),
0x1000000:('FLAG_ARENA_DOWN','OBJ_ID_EM6A lies in R1_arenaDown'),
0x4000000:('FLAG_ON_GROUND','it stands on the ground'),
0x8000000:('FLAG_OWN_ALPHA','GUESS: the name; the state sets m_Color.w itself'),
0x10000000:('FLAG_LEFT_HANDED','GUESS: the name; OBJ_ID_EM21: its weapon is in the other hand'),
0x80000000:('FLAG_BOOMERANG_HAND','the boomerang is in its hand, not on its back')}
F2={1:('FLAG2_SEARCH','look for the player and the way at once'),
4:('FLAG2_PAIR_ATTACK','isPairAttack'),
8:('FLAG2_MOHAWK_OFF','OBJ_ID_EM28 has thrown its hair'),
0x40:('FLAG2_AT_WALL','R1_damageWall: the next blow leads to R1_damageFlyAway'),
0x80:('FLAG2_FORM1','OBJ_ID_EM75 and OBJ_ID_EM76: m_Form 1'),
0x100:('FLAG2_FORM2','m_Form 2'),
0x200:('FLAG2_FORM_EM76','either of the two, OBJ_ID_EM76 only'),
0x8000:('FLAG2_NO_WEAK_EFFECT','SEQ_WEAK without its effect'),
0x10000:('FLAG2_HAND_SHOT','R1_shootHoming2 has shot off its hand'),
0x40000:('FLAG2_STRIKE_BACK','it is in R1_strikeBack'),
0x80000:('FLAG2_JUMP_UP','GUESS: the name; gets up in R1_damageRecover; a blow leads to R1_damageThrown'),
0x100000:('FLAG2_DIE_VANISH','it dies in R1_dieVanish'),
0x400000:('FLAG2_GLOW','OBJ_ID_EM56 and OBJ_ID_EM7E while they shoot: the other texture'),
0x800000:('FLAG2_GLOW_EFFECT','the effect of it is there'),
0x8000000:('FLAG2_ROUTE','a way to the goal was found'),
0x10000000:('FLAG2_DIZZY','GUESS: the name; it has staggered in R1_damageDizzy, until m_DizzyTime ends'),
0x20000000:('FLAG2_SEPARATED','OBJ_ID_EM65 without m_pEm66: other motions'),
0x40000000:('FLAG2_TAUNT_OM80','it has mocked the player for his weapon OBJ_ID_OM80')}
S={4:('SEQ_AIR','GUESS: the name; a blow has thrown it, it does not touch the ground'),
8:('SEQ_DOWN','it lies on the ground, ckDown'),
0x20:('SEQ_JUMP','GUESS: the name; it jumps: a blow only shakes it'),
0x40:('SEQ_HAND_R1','these four choose the meshes of its hands: 1 and 2 of a side together are the number'),
0x80:('SEQ_HAND_L1',''),
0x100:('SEQ_WEAK','GUESS: the name; a blow that hits it now counts double'),
0x200:('SEQ_LIE_TURNED','GUESS: the name; it lies the other way round, the motions that follow are others'),
0x400:('SEQ_NO_IK','the feet do not follow the ground'),
0x800:('SEQ_MARK','setOutOfViewMark: a mark shows where the blow will come from'),
0x4000:('SEQ_HAND_R2',''),0x8000:('SEQ_HAND_L2','')}
D={1:('SET_FLAG_OM61','it has this weapon from the beginning'),2:('SET_FLAG_OM62',''),4:('SET_FLAG_OM63',''),8:('SET_FLAG_OM66',''),
0x10:('SET_FLAG_OM68',''),0x20:('SET_FLAG_OMB7',''),0x40:('SET_FLAG_OM79',''),0x80:('SET_FLAG_OM80',''),
0x8000:('SET_FLAG_STAY','GUESS: the name; it stays until it is angry'),
0x10000:('SET_FLAG_GOTO_EMA2','setGotoEma2'),
0x20000:('SET_FLAG_NO_ALPHA','setAlphaMode(false)'),
0x80000:('SET_FLAG_START_ACTION','StartAction at once'),
0x100000:('SET_FLAG_NO_GROUND','FLAG_NO_GROUND while it waits'),
0x400000:('SET_FLAG_APPEAR','GUESS: the name; these three for a devil: how it appears. R1_appear with another motion'),
0x1000000:('SET_FLAG_LIE','out of an enemy that lay'),
0x2000000:('SET_FLAG_LIE_TURNED','the same with SEQ_LIE_TURNED'),
0x4000000:('SET_FLAG_NO_DEVIL','never FLAG_DEVIL'),
0x8000000:('SET_FLAG_DEVIL','always FLAG_DEVIL'),
0x10000000:('SET_FLAG_NO_MOVE','clearNoMove'),
0x20000000:('SET_FLAG_MIRROR','its motions run mirrored'),
0x40000000:('SET_FLAG_NO_KEEP_POS','setGotoKeepPos does nothing')}
OLD={'m_Flag':{0x80:'FLAG_DIZZY_EFFECT',0x100:'FLAG_DARK_EFFECT',0x200:'FLAG_DEVIL',0x400:'FLAG_LOOK_PLAYER',0x800:'FLAG_ANGER_EFFECT',0x2000:'FLAG_GUARD',0x4000:'FLAG_BOMB_PROOF',0x200000:'FLAG_SEE_PLAYER',0x400000:'FLAG_NOSE_DISP',0x800000:'FLAG_ARMOR',0x20000000:'FLAG_START_ACTION',0x40000000:'FLAG_HEAD_LOST'},
'm_Flag2':{2:'FLAG2_ITEM_DROPPED',0x10:'FLAG2_EYE_OFF',0x20:'FLAG2_CLOTH_WIND',0x400:'FLAG2_BEFORE_BLOW',0x800:'FLAG2_GOTO_PL_SIDE',0x1000:'FLAG2_NO_LOST',0x2000:'FLAG2_COUNTER',0x4000:'FLAG2_COUNTER_HIT',0x20000:'FLAG2_TURN_PARTS',0x200000:'FLAG2_LOCK_OFF',0x1000000:'FLAG2_DEVIL',0x2000000:'FLAG2_BANANA_DANCE',0x4000000:'FLAG2_SUNGLASS_OFF',0x80000000:'FLAG2_NECK_OFF'},
'm_SeqFlag':{1:'SEQ_BLOW1',2:'SEQ_BLOW2',0x10:'SEQ_NEXT'},
'm_Set.m_Flag':{0x800000:'SET_FLAG_DEVIL_EVENT'}}
NEW={'m_Flag':F,'m_Flag2':F2,'m_SeqFlag':S,'m_Set.m_Flag':D}
ALL={k:{**OLD[k],**{b:n for b,(n,_) in NEW[k].items()}} for k in NEW}
MASK={('m_Flag2',0x10380):'FLAG2_FORM'}
left=[]
def conv(mem,s,q=''):
    v=int(s,0); T=ALL[mem]
    if (mem,v) in MASK: return q+MASK[mem,v]
    bs=[1<<i for i in range(32) if v>>i&1]
    if not bs or any(b not in T for b in bs):
        return None
    return ' | '.join(q+T[b] for b in sorted(bs))
def sub(t,pre='',q='',mems=('m_Set.m_Flag','m_Flag2','m_Flag','m_SeqFlag')):
    n=0
    for mem in mems:
        P=r'(?<![\w.>])'+pre+re.escape(mem)
        def f(m):
            nonlocal n
            c=conv(mem,m[4],q)
            if c is None: left.append((mem,m[0])); return m[0]
            n+=1; many='|' in c
            if m[2]=='&' or m[3]:
                if many and not m[1].endswith('('): c='('+c+')'
            return m[1]+(m[5] if False else '')+c
        t=re.sub('('+P+r' (\|=|&=|&) (~?))(0x[0-9A-Fa-f]+|\d+)\b()',f,t)
    return t,n
if __name__=='__main__':
    p='include/cEm00.h'; h=open(p,encoding='utf8',newline='').read()
    def ins(h,start,mem,extra=''):
        i=h.index(start); i=h.index('enum {\n',i)+7; j=h.index('    };',i); body=h[i:j]
        items=[]
        for l in body.rstrip('\n').split('\n'):
            m=re.match(r'        (\w+) = ([^,/]*?),?\s*(/\*.*\*/)?$',l); assert m,l
            items.append((m[1],m[2].strip(),m[3] or ''))
        items+=[(n,'0x%X'%b,'/* %s */'%c if c else '') for b,(n,c) in NEW[mem].items()]
        if extra: items.append(extra)
        def key(x):
            try: v=int(x[1],0)
            except ValueError: return (1,0)
            return (0,v) if bin(v).count('1')==1 else (1,1)
        items.sort(key=key)
        out=''
        for k,(n,v,c) in enumerate(items):
            out+=('        %s = %s%s %s'%(n,v,',' if k<len(items)-1 else '',c)).rstrip()+'\n'
        return h[:i]+out+h[j:]
    h=ins(h,'/* m_Flag */','m_Flag'); h=ins(h,'/* m_Flag2 */','m_Flag2',('FLAG2_FORM','FLAG2_FORM1 | FLAG2_FORM2 | FLAG2_FORM_EM76 | FLAG2_HAND_SHOT',''))
    h=ins(h,'/* m_Set.m_Flag */','m_Set.m_Flag'); h=ins(h,'/* what a motion marks in m_SeqFlag','m_SeqFlag')
    open(p,'w',encoding='utf8',newline='').write(h)
    p='src/cEm00.cpp'; t=open(p,encoding='utf8',newline='').read(); t,n=sub(t)
    t=t.replace('createDevil(0x1000000, 0)','createDevil(SET_FLAG_LIE, 0)').replace('createDevil(0x400000, 1)','createDevil(SET_FLAG_APPEAR, 1)').replace('if (setFlag == 0x1000000)','if (setFlag == SET_FLAG_LIE)').replace('setFlag = 0x2000000;','setFlag = SET_FLAG_LIE_TURNED;')
    open(p,'w',encoding='utf8',newline='').write(t); print(n)
    p='src/cEmManage.cpp'; t=open(p,encoding='utf8',newline='').read(); t,n=sub(t,r'\w+->','cEm00::',('m_SeqFlag',))
    open(p,'w',encoding='utf8',newline='').write(t); print(n)
    import collections
    print(collections.Counter(left))
