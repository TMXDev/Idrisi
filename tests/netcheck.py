"""Logical sanity only. Does not substitute for schematic ERC or board DRC."""
import csv, pathlib, collections
root=pathlib.Path(__file__).resolve().parents[1]/'hardware'
nets=collections.defaultdict(set)
pins={}
for ref,pin,note,role in list(csv.reader((root/'PinPlan.csv').open()))[1:]:
    key=ref+'.'+pin
    assert key not in pins
    pins[key]=note
    if note!='-':nets[note].add(key)
for ref,v,a,b,note in list(csv.reader((root/'Support.csv').open()))[1:]:
    assert a!=b
    for i,net in enumerate((a,b),1):
        key=ref+'.'+str(i)
        assert key not in pins
        pins[key]=net
        nets[net].add(key)
for part,n in [('PANEL',30),('U1',57),('U2',8)]:
    assert all(part+'.'+str(i) in pins for i in range(1,n+1))
assert {k for k,v in nets.items() if len(v)==1}=={'SWCLK','SWDIO'}
for a,b in [('PANEL.6','U4.1'),('PANEL.9','U3.5'),('U1.45','U1.50'),('PANEL.18','U1.4'),('PANEL.19','U1.5')]:assert pins[a]==pins[b]
assert len({pins[p] for p in ['PANEL.6','PANEL.9','PANEL.28','U1.45','J1.A4','U1.57']})==6
print('PASS plan consistency:',len(pins),'pin entries,',len(nets),'nets. SWCLK and SWDIO await pads. J2 mapping unresolved.')
