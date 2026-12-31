#!/usr/bin/env python3
"""States of cEm00 written in a third of the length, compiled and compared: only the rows that really differ are printed.

    tools/dk.sh python3 process/tools/em_short.py 218C48 [ROWS]              scratch/w/218C48.c -> scratch/h/218C48.cpp, compiled, compared
    tools/dk.sh python3 process/tools/em_short.py 218C48 --variants FILE      FILE: blocks `//== name`, old text, `=>`, new text; `+++` between two pairs of one block
    tools/dk.sh python3 process/tools/em_batch.py scratch/h --put 0x218c48    puts it into src/cEm00.cpp

The short form is what em_view.py prints, one space for each level:
K 02 03: = case OBJ_ID_EM02: case OBJ_ID_EM03:   M38 = motion and seq from m_pData[38] and [39] (M48,50: the numbers of both)   BR = break
P38,39 = both as arguments   aRN; = addNullSpeed_Rotation(1.0f); addNullSpeed(1.0f);   KND = m_EmKind
L80; = if (CoreSave.getGameLevel() == 5) { seq = .. m_pData[80] }   F80; = the same for FLAG2_SUNGLASS_OFF   W50; = m_WorkI[0] = 50;   A(..) A1(..) A2(..) = setAttack..
E13,14,3379; = if (level 5) { seq = .. m_pData[3379]; effectId = 14; } else { effectId = 13; }
TURN; = the five lines that turn m_WorkTime[0] and m_Rot.y to the player
SM 10; = SetMotion(this, motion, seq, 10, 0.0f, flag, 0);   SMf(P38,39, 10); = the same without the variables
"""
import os,re,subprocess,sys
def P(n): return 'm_pData[%s] + (u32)m_pData'%n
def conv(t):
    t=re.sub(r'^( *)TURN;',lambda m:'\n'.join(m.group(1)+x for x in (
        'ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));','m_WorkTime[0] += ang;','m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);','m_Rot.y += ang;','m_Rot.y = Adjust_theta(m_Rot.y);')),t,flags=re.M)
    t=re.sub(r'^( *)E(\d+),(\d+),(\d+);',lambda m:'\n'.join(m.group(1)+x for x in ('if (CoreSave.getGameLevel() == 5) {',' seq = %s;'%P(m.group(4)),' effectId = (eEffId)%s;'%m.group(3),'} else {',' effectId = (eEffId)%s;'%m.group(2),'}')),t,flags=re.M)
    t=re.sub(r'\bW(\d+);',r'm_WorkI[0] = \1;',t); t=re.sub(r'(?<![\w.])A([12]?)\(',r'setAttack\1(',t)
    t=re.sub(r'^( *)(.*?)\b([LF])(\d+);',lambda m:'%s%s\n%sif (%s) {\n%s seq = %s;\n%s}'%(m.group(1),m.group(2),m.group(1)+' '*(m.group(2)[:2] in ('K ','ca','de')),'CoreSave.getGameLevel() == 5' if m.group(3)=='L' else 'm_Flag2 & FLAG2_SUNGLASS_OFF',m.group(1)+' '*(m.group(2)[:2] in ('K ','ca','de')),P(m.group(4)),m.group(1)+' '*(m.group(2)[:2] in ('K ','ca','de'))),t,flags=re.M)
    t=re.sub(r'\bP(\d+),P(\d+)',lambda m:P(m.group(1))+', '+P(m.group(2)),t)
    out=[]
    for l in t.split('\n'):
        n=len(l)-len(l.lstrip(' ')); b=l.strip(); ind='    '*n
        if not b: out.append(''); continue
        post=[]
        while True:
            m=re.match(r'^(.*?)\s*\bBR$',b)
            if m: post.insert(0,'break;'); b=m.group(1).strip(); continue
            m=re.match(r'^(.*?)\s*\bM(\d+)(?:,(\d+))?$',b)
            if m: post[0:0]=['motion = '+P(m.group(2))+';','seq = '+P(m.group(3) or int(m.group(2))+1)+';']; b=m.group(1).strip(); continue
            break
        m=re.match(r'^K ([0-9A-F ]+):(.*)$',b)
        if m:
            for k in m.group(1).split(): out.append(ind+'case OBJ_ID_EM%s:'%k)
            b=m.group(2).strip(); lab=1
        else: lab=re.match(r'^(case .*|default):$',b) is not None
        if b:
            b=b.replace('aRN;','addNullSpeed_Rotation(1.0f);\n'+ind+'addNullSpeed(1.0f);')
            b=re.sub(r'\bSM (\w+);',r'SetMotion(this, motion, seq, \1, 0.0f, flag, 0);',b)
            b=re.sub(r'\bSMf\((.*?), (\w+)\);',r'SetMotion(this, \1, \2, 0.0f, flag, 0);',b)
            b=re.sub(r'\bKND\b','m_EmKind',b)
            out.append(ind+('    ' if m else '')+b)
        for p in post: out.append(ind+('    ' if lab else '')+p)
    return '\n'.join(out)

def rows(t):
    """without the rows where only the distance of a branch or the place of data differs"""
    for l in t.split('\n'):
        m=re.match(r'^\s*([0-9A-F]+|-)\s([|<> ]) (.*)$',l)
        if not m:
            if l.strip() not in ('','...'): yield l[:150]
            continue
        a,k,r=m.groups(); p=re.split(r'\s{2,}',r.strip())
        if k=='|' and len(p)==2:
            n=[re.sub(r'\. \+ 4 \+ \(\S+ << 2\)|data of this file\+0x[0-9A-F]+|main:0x[0-9A-F]+','X',q) for q in p]
            if n[0]==n[1]: continue
        yield '%s %s %s'%(a,k,' || '.join(p) if k=='|' else '    '*(k=='>')+' '.join(p))
def run(*a):
    r=subprocess.run(['python3']+list(a),stdout=subprocess.PIPE,stderr=subprocess.STDOUT,env=dict(os.environ,CAP='0')).stdout.decode()
    return '\n'.join(l for l in r.split('\n') if 'warning' not in l)
def main():
    a=sys.argv[1].upper().replace('0X',''); base=open('scratch/w/%s.c'%a).read()
    os.makedirs('scratch/h',exist_ok=True)
    open('scratch/h/%s.cpp'%a,'w').write(conv(base))
    r=run('process/tools/em_batch.py','scratch/h','0x'+a)
    f=re.search(r'\S+__5cEm00\S*',r)
    if 'DOES NOT' in r or not f: print(r[:1500]); return
    c=['tools/try.py','scratch/batch_h0.cpp','--image','main','--no-log','-f',[w for w in re.findall(r'\S+__5cEm00\S*',r)][0]]
    if '--variants' in sys.argv:
        out=''
        for b in open(sys.argv[sys.argv.index('--variants')+1]).read().split('//== ')[1:]:
            n,rest=b.split('\n',1); t=base
            for p in rest.rstrip('\n').split('\n+++\n'):
                o,_,w=p.partition('\n=>'); assert o in t,(n,o); t=t.replace(o,w.lstrip('\n'))
            out+='//== %s\n%s\n'%(n,conv(t))
        open('scratch/v_%s.cpp'%a,'w').write(out)
        print('\n'.join(l[:170] for l in run(*c,'--variants','scratch/v_%s.cpp'%a).split('\n')[:20])); return
    print('\n'.join(l[:200] for l in r.split('\n') if '%' in l or l.startswith('MATCH') and '__5cEm00' in l))
    n=int(sys.argv[2]) if len(sys.argv)>2 else 80
    print('\n'.join(list(rows(run(*c,'--diff','--short')))[1:n]))
if __name__=='__main__': main()
