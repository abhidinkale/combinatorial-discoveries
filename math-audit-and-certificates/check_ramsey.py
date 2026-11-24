"""Rebuild the book Ramsey graph. Uses no external data or packages."""
from collections import Counter
from itertools import combinations

M = 42
X = {1,2,3,6,8,11,12,14,18,19,21,23,24,28,30,31,34,36,39,40,41}
Y = {0,2,7,8,13,14,16,17,21,23,24,25,27,28,29,30,31,32,35,40}
Z = set(range(1,M)) - X

def audit(m, x, y, z):
    assert all(s <= set(range(m)) for s in (x,y,z))
    assert all(0 not in s and s == {-i % m for i in s} for s in (x,z))
    vertices = range(2*m)
    adj = [[False for j in vertices] for i in vertices]
    for i,j in combinations(vertices,2):
        steps = x if j<m else z if i>=m else y
        adj[i][j] = adj[j][i] = (j-i)%m in steps
    red,blue = Counter(),Counter()
    for i,j in combinations(vertices,2):
        color=adj[i][j]
        pages=sum(adj[i][t]==color and adj[j][t]==color
                  for t in vertices if t!=i and t!=j)
        (red if color else blue)[pages]+=1
    return red,blue

if __name__=='__main__':
    red,blue=audit(M,X,Y,Z)
    assert red=={17:42,18:315,19:1344}
    assert blue=={19:42,20:315,21:1428}
    print('red',dict(sorted(red.items())),'blue',dict(sorted(blue.items())))
