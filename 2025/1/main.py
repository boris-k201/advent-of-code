import argparse

parser = argparse.ArgumentParser(
    description='Convert file of safe turning instructions to the number of times dial points to 0')
parser.add_argument('filename', help='File to read lines from')
parser.add_argument('-d', '--dial', help='Initial dial position', default=50)
parser.add_argument('-v', '--verbose', help='Print new state after each line', action="store_true")

args = parser.parse_args()

with open(args.filename, 'rt') as file:
    dial = args.dial
    result = 0
    if (args.verbose):
        print(f'00 {dial}')
    for i, line in enumerate(file):
        direction = line[0]
        value = int(line[1:])
        dial = (dial + value * (1 if direction == 'R' else -1) + 100) % 100
        if dial == 0:
            result += 1
        if (args.verbose):
            print (f'{i+1:02}: {direction} {value:02} -> {dial}')
    print(result)
