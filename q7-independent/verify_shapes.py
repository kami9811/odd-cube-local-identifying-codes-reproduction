"""Verify the 28 supplied shapes by enumerating every labelled connected 5-set containing zero."""
from itertools import combinations, permutations
from pathlib import Path

ROOT=Path(__file__).resolve().parent
bit=[1<<x for x in range(128)]
pairs=[(1<<i)^(1<<j) for i,j in combinations(range(7),2)]
neighborhood=[sum(bit[v^e] for e in pairs) for v in range(128)]

def members(m):
    while m:
        a=m&-m
        yield a.bit_length()-1
        m^=a

def graph_census():
    current={bit[0]}
    for _ in range(4):
        following=set()
        for s in current:
            boundary=0
            for v in members(s):boundary|=neighborhood[v]
            for v in members(boundary&~s):following.add(s|bit[v])
        current=following
    return current

def main():
    shapes=[list(map(int,l.split()[1:6])) for l in (ROOT/"q7-certlp.in").read_text().splitlines()]
    listed=set()
    permutations_of_words=[]
    for p in permutations(range(7)):
        action=[0]*128
        for x in range(1,128):
            e=x&-x
            action[x]=action[x^e]^(1<<p[e.bit_length()-1])
        permutations_of_words.append(action)
    for s in shapes:
        orbit=set()
        for action in permutations_of_words:
            h=[action[x] for x in s]
            for root in h:orbit.add(sum(bit[x^root] for x in h))
        if listed&orbit:raise ValueError("duplicate orbit")
        listed.update(orbit)
    generated=graph_census()
    if len(shapes)!=28 or not listed==generated:
        raise ValueError("the supplied representatives do not partition all connected five-sets")
    print(f"verified {len(shapes)} disjoint orbits and {len(generated)} labelled connected five-sets containing zero")

if __name__=="__main__":main()
