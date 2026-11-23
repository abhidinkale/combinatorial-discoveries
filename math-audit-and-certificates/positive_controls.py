"""Eligible Yes/All keys read from Gordon's main/cwm.json on 2026-11-24."""
from check_cw import possibilities,prime
controls="""7,2 13,3 26,3 21,4 31,4 63,4 31,5 33,5 62,5 71,5 124,5 142,5 57,7 87,7 114,7 171,7 342,7 73,8 127,8 217,8 511,8 91,9 121,9 182,9 728,9 133,11 665,11 183,13 549,13 273,16 341,16 511,16 651,16 819,16 889,16 307,17 381,19"""
tests=0
for key in controls.split():
    v,s=map(int,key.split(','))
    p=next(x for x in range(2,s+1) if s%x==0)
    P,N=s*(s+1)//2,s*(s-1)//2
    for q in range(3,v+1):
        if v%q or not prime(q) or 2*s%q==0: continue
        if len({pow(p,i,q) for i in range(q-1)})!=q-1: continue
        tests+=1
        orbits=[[],[]]
        todo=set(range(v))
        while todo:
            start=min(todo);x=start;length=0
            while x in todo:
                todo.remove(x);length+=1;x=x*p%v
            orbits[int(start%q!=0)].append(length)
        inside=possibilities(orbits[0],P,N);outside=possibilities(orbits[1],N,N)
        assert any((m,m) in outside and (P-m,N-m) in inside for m in range(1,N+1))
print(len(controls.split()),'eligible positive entries;',tests,'applicable quotient tests; zero false exclusions')
