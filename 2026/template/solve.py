from itertools import product
from string import digits

def parse_input(file:str)->str:
    with open(file, 'r') as f:
        input = f.readline()

    return input

def main():
    A = create_lambdas(parse_input("puzzle.txt"))
    # lambdas = create_lambdas(parse_input("example.txt"))
    # lambdas = create_lambdas(["9", "/2", "*9"])

    print("problem 1: ", )


    print("problem 2: ",)


if __name__=="__main__":
    main()
