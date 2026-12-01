import argparse

parser = argparse.ArgumentParser(
    description='Convert file of safe turning instructions to the number of times dial points to 0')
parser.add_argument('filename', help='File to read lines from')
parser.add_argument('-d', '--dial', help='Initial dial position', default=50)
parser.add_argument('-v', '--verbose', help='Print new state after each line', action="store_true")

args = parser.parse_args()

def add_mod100(a, b):
    clicks = 0
    if (a + b) % 100 == 0:
        clicks += 1
    if a == 0 and a+b<0:
        clicks -= 1
    clicks += abs((a+b)//100)
    return clicks, (a+b)%100

with open(args.filename, 'rt') as file:
    dial = args.dial
    result = 0
    if (args.verbose):
        print(f'00 {dial}')
    for i, line in enumerate(file):
        direction = 1 if line[0] == 'R' else -1
        value = int(line[1:])
        clicks, new_dial = add_mod100(dial, value*direction)
        result += clicks
        if (args.verbose):
            print (f'{i+1:02}: {dial:02} {"+" if direction > 0 else "-"} {value:02} -> {new_dial:02}, {result}')
        dial = new_dial
    print(result)
