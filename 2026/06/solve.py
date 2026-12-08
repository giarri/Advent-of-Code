from collections import defaultdict
from itertools import chain
from tqdm import tqdm

def parse_input(file:str)->list[str]:
    input = []
    with open(file, 'r') as f:
        for line in f:
            input += [line.strip()]
    return input

def create_tuples_map(input: list[str]) -> dict[int,list[int]]:
    out = defaultdict(list)
    for line in input:
        connection_start, connection_end = line.split('-')
        for ce in connection_end.split(','):
            connection_start=int(connection_start)
            ce=int(ce)
            out[connection_start] += [ce]
            out[ce] += [connection_start]
    return out
        
def build_grid(T: dict[int, list[int]], n: int) -> list[list[int]]:
    """Rebuild a scrambled n x n grid graph. Orientation is arbitrary (1 of 8)."""
    corner = next(k for k, v in T.items() if len(v) == 2)
    # row 0: walk the border from a corner to the next corner
    row, cur = [corner], T[corner][0]
    while len(row) < n:
        row.append(cur)
        cur = next(c for c in T[cur] if c != row[-2] and len(T[c]) <= 3)
    grid = [row]
    # each next row: the only unplaced neighbour of the cell above
    for r in range(1, n):
        above = grid[-1]
        placed = set(above) | (set(grid[-2]) if r > 1 else set())
        grid.append([next(c for c in T[a] if c not in placed) for a in above])
    return grid

def locate(grid: list[list[int]], anchors: dict[int, tuple[int, int]], target: int) -> tuple[int, int]:
    """Find the orientation + offset mapping grid onto anchor coords, return target's coords."""
    pos = {c: (y, x) for y, row in enumerate(grid) for x, c in enumerate(row)}
    for transpose in (False, True):
        for sy in (1, -1):
            for sx in (1, -1):
                def f(p):
                    y, x = (p[1], p[0]) if transpose else p
                    return sy * y, sx * x
                (k0, a0), *rest = anchors.items()
                fy, fx = f(pos[k0])
                dy, dx = a0[0] - fy, a0[1] - fx
                if all((f(pos[k])[0] + dy, f(pos[k])[1] + dx) == a for k, a in rest):
                    ty, tx = f(pos[target])
                    return ty + dy, tx + dx
    raise ValueError("no orientation matches anchors")

def main():
    T = create_tuples_map(parse_input("example.txt"))
    T = create_tuples_map(parse_input("puzzle.txt"))

    SIZE = 21
    frames = [[] for _ in range(SIZE)]
    for el,connections in T.items():
        if len(connections) in [2,3]:
            frames[0]+=[el]

    for i in range(1,SIZE):
        for cs in frames[i-1]:
            for ce in T[cs]:
                if ce not in chain(*frames):
                    frames[i]+=[ce]

    print("problem 1: ", frames[SIZE-1])

    GRID_SIZE = 41
    grid = build_grid(T, GRID_SIZE)
    flat = [c for row in grid for c in row]
    assert len(flat) == len(set(flat)) == len(T), "grid rebuild failed"
    for row in grid:
        print(" ".join(f"{c:4}" for c in row))
    for i in [1, 2, 3]:
        print(i, "at", next((y, x) for y, row in enumerate(grid) for x, c in enumerate(row) if c == i))

    anchors = {1: (47, 30), 2: (29, 59), 3: (56, 35)}  # grid[a][b] as given
    print("problem 2: ", locate(grid, anchors, 2026))


if __name__=="__main__":
    main()
