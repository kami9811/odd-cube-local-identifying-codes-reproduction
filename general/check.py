from fractions import Fraction
from math import ceil,floor

def isolate_budget(n):
    k=ceil(Fraction(2**n,n-1))
    surplus=(n-1)*k-2**n
    f=Fraction(n*n-8*n+8,4*(n-1))
    return k,surplus,floor(surplus/f)
small=[(n,*isolate_budget(n)) for n in range(7,22,2) if isolate_budget(n)[0]%2]
assert small==[(11,205,2,1),(13,683,4,2),(15,2341,6,2)]
print('small dimensions with odd ceiling:',small)
assert 23**2-24*23+28==5
assert all(ceil(Fraction(2**n,n-1))%2==1 for n in [3*4**r+1 for r in range(1,7)])
assert 2*ceil(Fraction(2**12,12))==684
assert 14*2342-2**15==20 and floor(Fraction(20*56,113))==9
assert 2*1172==2344
print('Q13 lower 684, Q15 lower 2343')

def verify_cover_transfer(n, covering_lower, candidate, expected):
    from math import isqrt

    surplus = (n-1)*candidate - 2**n
    cost = Fraction(n*n - 8*n + 8, 4*(n-1))
    isolates = floor(surplus/cost)
    w = (isqrt(9 + 8*isolates) - 3)//2
    if w*(w+3)//2 < isolates:
        w += 1
    assert (w-1)*(w+2)//2 < isolates <= w*(w+3)//2
    repaired = candidate + (isolates-w)//2
    assert (isolates, w, repaired) == expected
    assert repaired < 2*covering_lower
    print(f'Q{n} lower {candidate+1}, repaired at most {repaired}, '
          f'total dominating needs at least {2*covering_lower}')

verify_cover_transfer(21, 52618, 104960, (583,33,105235))
verify_cover_transfer(29, 9587084, 19174022, (309,24,19174164))

def verify_degree_transfer(n, covering_lower, candidate, expected):
    f = Fraction(n*n - 8*n + 8, 4*(n-1))
    s = floor(((n-1)*candidate - 2**n)/f)
    coefficient = Fraction(n+1, 2*(n+3))
    repaired = candidate + floor(coefficient*s)
    assert (s, repaired) == expected and repaired < 2*covering_lower
    print(f'Q{n} bounded-degree argument gives {candidate+1}, '
          f'repaired at most {repaired} vs {2*covering_lower}')

verify_degree_transfer(21, 52618, 104962, (594, 105234))
verify_degree_transfer(29, 9587084, 19174022, (309, 19174166))

def check_progression(n, reference_lower, claimed):
    d = n-1
    B = Fraction(2**n,d)
    f = Fraction(n*n-8*n+8,4*d)
    c = Fraction(n+1,2*(n+3))
    if d%6 == 0:
        wc = Fraction((d-2)*2**d, d*d-2*d-2)
        assert 2*wc-B == 2*B/(d*d-2*d-2)
        covering_lower = ceil(wc)
    else:
        covering_lower = reference_lower
    raw = B + f*(2*covering_lower-B)/(f+c*d)
    def repaired(k):
        isolates = floor((d*k-2**n)/f)
        return k + floor(c*isolates)
    assert repaired(claimed-1) < 2*covering_lower <= repaired(claimed)
    assert ceil(raw) <= claimed
    print(f'Q{n}: covering input {covering_lower}, local lower {claimed}, '
          f'gain {claimed-2*ceil(B/2)} over even rounding')

for row in [(13,0,686),(15,1185,2348),(19,0,29183),(21,52618,104963),
            (23,191501,381783),(25,0,1399634),(27,2589179,5166937),
            (29,9587084,19174023),(31,0,71633792),(49,0,11731450237969)]:
    check_progression(*row)
