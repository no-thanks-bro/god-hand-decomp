"""Every type function of main against the file that holds its type name: 289 checked, 0 differ (25 December 2026).
To be built into tools/units.py (part F7); then this file goes."""
import sys,csv
sys.path.insert(0,'/work/tools')
import image as im, units, split
m=im.load('main'); us=units.load(); places=dict(split.units())
ro={u['unit']:places[u['unit']]['.rodata'] for u in us if '.rodata' in places.get(u['unit'],{})}
lo=min(a for a,_ in ro.values()); hi=max(b for _,b in ro.values())
of={f.addr:u['unit'] for u in us for f in u['funcs']}; order={u['unit']:i for i,u in enumerate(us)}
def unit(t): return next((u for u,(a,b) in ro.items() if a<=t<b),None)
n=0;bad=[];miss=[];multi=0
for r in csv.DictReader(open('config/symbols.csv')):
    if not r['name'].startswith('__tf') or r['image']!='main': continue
    a=int(r['addr'],16); c=r['name'][4:].encode(); hits=[]; k=lo-m.bias
    while True:
        k=m.data.find(c+b'\0',k,hi-m.bias)
        if k<0: break
        if (k+m.bias)%8==0: hits.append(k+m.bias)
        k+=1
    if a not in of or not hits: miss.append((r['name'],a in of)); continue
    n+=1; multi+=len(hits)>1
    hs={unit(t) for t in hits}
    if of[a] not in hs: bad.append((hex(a),r['name'],of[a],sorted(map(str,hs)),[order[of[a]]-order[h] for h in hs if h]))
print(n,'checked,',multi,'with several strings,',len(miss),'not checkable,',len(bad),'differ')
print(miss[:12])
for b in bad[:45]: print(b)
