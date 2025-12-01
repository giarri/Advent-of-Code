from tqdm import tqdm

case = "puzzle.txt", "example.txt"

with open(case[0]) as f:
    puzzle = f.read()

moves = puzzle.split("\n")
DIRECTIONS = [move[0] for move in moves]
STEPS = [(int(move[1:]) if move[0] == "R" else -1 * int(move[1:])) for move in moves]

position = 50
dial_stops_at_zero = 0
dial_at_zero = 0
N = 100


for d, steps in zip(DIRECTIONS, STEPS):
    sign = -1 if d == "L" else +1
    p = position
    if position + steps > N or position + steps < 0:
        dial_at_zero += (position + steps) // N * sign
        if position == 0:
            dial_at_zero -= 1
    position = (position + steps) % N
    if position == 0:
        dial_stops_at_zero += 1
    input()
    print(f"position {p}->{position}, {steps}, dial at zero {dial_at_zero}")

print(dial_stops_at_zero)
print(dial_at_zero + dial_stops_at_zero)

# easter egg
# ''.join([chr(int(x,16))for x in ["43","4C","49","43","4B"]])
# CLICK
