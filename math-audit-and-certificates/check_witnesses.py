"""Audit all supplied JSON, without importing the supplied verifiers."""
from itertools import combinations, combinations_with_replacement
from pathlib import Path
import json
from math import isqrt
from check_ramsey import audit
from check_cw import CASES, certificate

base=Path(__file__).resolve().parent/'certificates'
def load(prefix):
    return json.loads(next(base.glob(prefix+'*.json')).read_text())

for text,entry in load('dihedral').items():
    n=int(text)
    upper=n-(isqrt(4*n+1)+1)//2
    assert upper==entry['u_n'] and entry['a_n'] in (upper-1,upper)
    f=entry['witness']
    if f:
        assert sorted(f)==list(range(1,n+1))
        distances=[max(abs(f[j]-1-(t+s*j)%n) for j in range(n))
                   for s in (-1,1) for t in range(n)]
        assert min(distances)==entry['a_n']==upper
    else:
        assert entry['a_n']==upper-1

for text,e in load('weak').items():
    n=int(text)
    L=e['integer_weak_sidon_L']
    first=e['a_n']
    assert e['last_failing_j']==first-1
    witnesses=e['modular_witnesses']
    assert set(map(int,witnesses))==set(range(first,2*L+1))
    for modulus,S in [(None,e['integer_set']),*((int(j),x) for j,x in witnesses.items())]:
        assert len(S)==len(set(S))==n
        assert all(0<=x<(modulus or L+1) for x in S)
        sums=[a+b for a,b in combinations(S,2)]
        assert len(set(t%modulus if modulus else t for t in sums))==len(sums)

for text,e in load('sumfree').items():
    n=int(text)
    A,B=e['A'],e['B']
    assert len(set(A+B))==len(A+B)==e['a_n']
    assert all(0<x<n for x in A+B)
    for S in (A,B):
        assert all((x+y)%n not in S for x,y in combinations_with_replacement(S,2))

for text,e in load('book').items():
    n=int(text)
    assert e['r']==n-2 and e['s']==n and 2*e['m']==e['vertices']==e['exact_ramsey']-1
    red,blue=audit(e['m'],*(set(e[k]) for k in ('D11','D12','D22')))
    assert max(red)<e['r'] and max(blue)<e['s']
    print('Ramsey',n,red,blue)

parameters=set()
for k,e in load('cwm').items():
    v,p,q=e['v'],e['p'],e['q']
    assert e['k']==p*p and e['s']==p and k==f'CW({v},{p})'
    parameters.add((v,p,q))
    certificate(v,p,q)
assert parameters==set(CASES)
print('All supplied JSON witnesses checked.')
