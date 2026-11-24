"""Count maximal independent sets in each non-axis prime torus quotient."""
from pathlib import Path
terms=dict(tuple(map(int,line.split())) for line in Path(__file__).with_name('b321250.txt').read_text().splitlines())

def quotient(p,k):
    vertices=set(range(p))
    neighbors=[{(v+d)%p for d in (1,-1,k,-k)} for v in vertices]
    def extend(chosen,remaining,dominated):
        if not remaining:
            return int(dominated==vertices)
        x=min(remaining)
        rest=remaining-{x}
        return (extend(chosen,rest,dominated)
                +extend(chosen|{x},rest-neighbors[x],dominated|{x}|neighbors[x]))
    return extend(set(),vertices,set())

for p in (3,5,7,11,13,17,19):
    total=sum(quotient(p,k) for k in range(1,p))
    assert total%(p*p)==terms[p]%(p*p)
    print(p,total%(p*p))
