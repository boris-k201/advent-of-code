import argparse
import math

parser = argparse.ArgumentParser(
    description='Convert file of ranges to a sum of all invalid IDs')
parser.add_argument('filename', help='File to read ranges from')

args = parser.parse_args()

with open(args.filename, 'rt') as file:
    result = 0
    ranges = file.read().split(',')
    invalid_ids = []
    for _range in ranges:
        a, b = map(int, _range.split('-'))
        while a <= b:
            a_len = math.ceil(math.log10(a+1)) if a != 0 else 1
            if a_len % 2 == 0:
                a_l = a // math.pow(10, a_len // 2)
                a_r = a % math.pow(10, a_len // 2)
                if a_l == a_r:
                    print(a, a_len, a_l, a_r)
                    invalid_ids.append(a)
            a += 1
    print(invalid_ids, sum(invalid_ids))
