"""Check the nine-cube charge inequality and its equality implications exactly."""
from typing import NamedTuple


class Role(NamedTuple):
    name: str
    code: bool
    degree: int
    rank: int
    marked: bool = False


UNIT = 1008
EXPENSE = [0, 126, 80, 273, 224]  # A, B, B', D, D', respectively.
CODE_RATE = [784, 882, 1008] + [1176] * 7
roles = [Role("C" + str(d), True, d, -1) for d in range(10)]
roles += [Role("A", False, 1, 0), Role("B", False, 2, 1),
          Role("B'", False, 2, 2, True)]
for degree in range(3, 10):
    roles.extend([Role("D" + str(degree), False, degree, 3),
                  Role("D'" + str(degree), False, degree, 4, True)])


def cost(root, neighbour):
    if root.code:
        return 0 if neighbour.code else -CODE_RATE[root.degree]
    if neighbour.code:
        return CODE_RATE[neighbour.degree]
    if neighbour.rank > root.rank:
        return EXPENSE[neighbour.rank]
    if neighbour.rank < root.rank:
        return -EXPENSE[root.rank]
    return 0


def minimum(root, choices):
    # State counts code neighbours and marked outside neighbours (capped at
    # two), tracks an isolated code neighbour, and sums degrees modulo two.
    # The value records both minimum charge and all roles occurring in any
    # minimizing sequence of neighbours, allowing rigorous equality pruning.
    table = {(0, 0, False, 0): (8 * UNIT if root.code else 0, 0)}
    steps = [(role, cost(root, role), 1 << j) for j, role in enumerate(roles)
             if j in choices]
    for used in range(9):
        next_table = {}
        for (nc, marked, isolated, parity), (charge, types) in table.items():
            for role, price, bit in steps:
                n = nc + int(role.code)
                if n > root.degree or n + 8 - used < root.degree:
                    continue
                key = (n, min(2, marked + int(role.marked)),
                       isolated or (role.code and role.degree == 0),
                       parity ^ (role.degree % 2))
                total = charge + price
                old = next_table.get(key)
                if old is None or old[0] > total:
                    next_table[key] = (total, types | bit)
                elif old[0] == total:
                    next_table[key] = (total, old[1] | types | bit)
        table = next_table
    minima = []
    for (_, marked, isolated, parity), pair in table.items():
        if parity != int(root.code):
            continue
        if not root.code and (isolated != root.marked or marked == 1):
            continue
        minima.append(pair)
    if not minima:
        return None, set()
    least = min(charge for charge, _ in minima)
    mask = 0
    for charge, types in minima:
        if charge == least:
            mask |= types
    return least, {j for j in range(len(roles)) if mask & (1 << j)}


def possible(i, j):
    root, neighbour = roles[i], roles[j]
    # An adjacent pair of codewords each has positive code degree.
    if root.code and neighbour.code:
        return root.degree > 0 and neighbour.degree > 0
    if root.code and root.degree == 0 and not neighbour.marked:
        return False
    if neighbour.code and neighbour.degree == 0 and not root.marked:
        return False
    return True


def main():
    allowed = [{j for j in range(len(roles)) if possible(i, j)}
               for i in range(len(roles))]
    stage = 0
    while True:
        optimal_types = []
        feasible = []
        for i, r in enumerate(roles):
            value, choices = minimum(r, allowed[i])
            assert value is None or value >= UNIT, (stage, r, value)
            if value != UNIT:
                choices = set()
            else:
                feasible.append(r.name)
            optimal_types.append(choices)
        print("equality profile pass", stage, *feasible)
        mutual = [{j for j in optimal_types[i] if i in optimal_types[j]}
                  for i in range(len(roles))]
        if mutual == allowed:
            break
        allowed = mutual
        stage += 1
    assert set(feasible) == {"C1", "C2", "A", "B"}
    print("Every equality code is total dominating. Only open degrees 1 and 2 survive.")


if __name__ == "__main__":
    main()
