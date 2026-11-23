"""Evaluate the chromatic polynomial at 6 by vertex elimination."""
from collections import defaultdict
from itertools import combinations

def triangle(n):
    vertices = [(r,c) for r in reversed(range(n)) for c in range(r+1)]
    edges = {(v,w) for i,v in enumerate(vertices) for w in vertices[i+1:]
             if (v[0]-w[0],v[1]-w[1]) in {(0,-1),(1,0),(1,1)}}
    # Equality constraints on future vertices; only nonsingleton blocks stored.
    weights = {(): 1}
    for v in vertices:
        neighbors = [w for a,w in edges if a==v]
        future = {frozenset(e) for e in edges if v not in e}
        result = defaultdict(int)
        for state,ways in weights.items():
            if not ways: continue
            for size in range(len(neighbors)+1):
                for subset in combinations(neighbors,size):
                    merged = {v,*subset}
                    keep = []
                    for block in state:
                        if merged.intersection(block): merged.update(block)
                        else: keep.append(block)
                    merged.remove(v)
                    if any(frozenset(pair) in future for pair in combinations(merged,2)): continue
                    if len(merged)>1: keep.append(tuple(sorted(merged)))
                    result[tuple(sorted(keep))] += ways*(-1)**size*(1 if merged else 6)
        weights = result
    return weights[()]//6

if __name__ == '__main__':
    for n in range(1,15): print(n,triangle(n),flush=True)
