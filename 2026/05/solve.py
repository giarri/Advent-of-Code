from itertools import product
from string import digits

def parse_input(file:str)->str:
    with open(file, 'r') as f:
        input = f.readline()
    input = input.strip()\
            .replace('[','')\
            .replace(']','')\
            .split(' ')
    return input

def create_lambdas(input):
    lambdas = []
    for i in input:
        if i=="bksp":
            def delete(IN):
                if len(IN)==1:
                    return "0"
                else:
                    return IN[:-1]
            lambdas += [delete]
        elif i in "0123456789":
            lambdas += [lambda IN, val=i : str(IN)+str(val)]
        elif i[0]=="/":
            val = int(i[1])
            lambdas += [lambda IN, val=val : str(int(int(IN)/val))]
        elif i[0]=="*":
            lambdas += [lambda IN, i=i : str(int(IN)*int(i[1]))]
        elif i=="oct":
            lambdas += [lambda IN : format(int(IN), 'o')]
        elif i[1:3]=="->":
            v1, v2 = i[0], i[3]
            lambdas += [lambda IN,v1=v1,v2=v2 : IN.replace(v1,v2)]
        else:
            raise ValueError(f"input {i} not recognized")
    return lambdas

def main():
    lambdas = create_lambdas(parse_input("puzzle.txt"))
    # lambdas = create_lambdas(parse_input("example.txt"))
    # lambdas = create_lambdas(["9", "/2", "*9"])
    values = set({"0"})
    for C in product(lambdas,repeat=3):
        val="0"
        for c in C:
            val = c(val)
        values = values.union({val.lstrip('0')})
    values.remove("")

    print("problem 1: ", sum(map(int, values)))
    S = 0
    nv2 = values
    while(True):
        new_values = set()
        S = len(values)
        for l in lambdas:
            for val in nv2:
                val = l(val)
                if len(val)>4 or val in values:
                    continue
                else:
                    new_values = new_values.union({val})
            if "" in new_values: new_values.remove("")
        nv2=new_values
        values = values.union(new_values)
        if(not len(new_values)): break

    print("problem 2: ", sum(set(map(int, values))))
    return 0;


if __name__=="__main__":
    main()
