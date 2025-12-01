from tqdm import tqdm

case = "puzzle.txt", "example.txt"

with open(case[1]) as f:
    puzzle = f.read()

x, y = puzzle.split("\n\n")
x = x.split("\n")
