"""Check the prime-quotient obstruction, using disjoint signed orbit assignments."""
from math import gcd, isqrt

CASES = [(516,11,3),(728,19,7),(819,19,7),(920,17,5),(969,13,19)]

def prime(n):
    return n >= 2 and all(n % d for d in range(2,isqrt(n)+1))

def possibilities(lengths, positive, negative):
    reachable = {(0,0)}
    for k in lengths:
        previous = reachable
        reachable = previous | {(a+k,b) for a,b in previous if a+k<=positive}
        reachable |= {(a,b+k) for a,b in previous if b+k<=negative}
    return reachable

def certificate(v,p,q):
    assert prime(p) and prime(q) and q>2 and v%q==0 and gcd(v,p)==1 and 2*p%q
    assert {pow(p,j,q) for j in range(q-1)} == set(range(1,q))
    positive,negative = p*(p+1)//2,p*(p-1)//2
    inside,outside = [],[]
    unseen = set(range(v))
    while unseen:
        start=min(unseen)
        x=start
        size=0
        while x in unseen:
            unseen.remove(x)
            size+=1
            x=p*x%v
        assert x==start
        (outside if start%q else inside).append(size)
    I=possibilities(inside,positive,negative)
    O=possibilities(outside,negative,negative)
    a={m for m in range(1,negative+1) if (positive-m,negative-m) in I}
    b={m for m in range(1,negative+1) if (m,m) in O}
    print(v,q,'inside',sorted(a),'outside',sorted(b),'intersection',sorted(a & b))
    assert not a & b

if __name__=='__main__':
    for v,p,q in CASES: certificate(v,p,q)
