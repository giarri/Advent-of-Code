import sys


def read_input(file: str) -> list[str]:
    with open(file, 'r') as f:
        return [line.strip() for line in f if line.strip()]


def count_squares(grid: list[str]) -> tuple[int, int]:
    """Return (axis-aligned squares, all squares incl. rotated)."""
    R = len(grid)
    C = len(grid[0]) if R else 0
    trees = {(i, j) for i in range(R) for j in range(C) if grid[i][j] == '#'}
    aligned = 0
    total = 0
    # Edge vector (a,b), a>=1, b>=0: each square has exactly one such edge
    # when walking its corners in order, so each is counted once.
    for (i, j) in trees:
        for a in range(1, max(R, C)):
            for b in range(0, max(R, C)):
                p2 = (i + a, j + b)
                p3 = (i + a - b, j + b + a)
                p4 = (i - b, j + a)
                if p3[0] < 0 or p3[0] >= R or p3[1] >= C:
                    continue
                if p2 in trees and p3 in trees and p4 in trees:
                    total += 1
                    if b == 0:
                        aligned += 1
    return aligned, total


def main():
    file = sys.argv[1] if len(sys.argv) > 1 else "example.txt"
    # file = "puzzle.txt"
    aligned, total = count_squares(read_input(file))
    print(aligned)
    print(total)


if __name__ == "__main__":
    main()
