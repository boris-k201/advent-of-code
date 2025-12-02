import argparse
import math

parser = argparse.ArgumentParser(
    description='Convert file of ranges to a sum of all invalid IDs')
parser.add_argument('filename', help='File to read ranges from')

args = parser.parse_args()

def is_invalid(id):
    id_len = math.ceil(math.log10(id+1)) if id != 0 else 1
    if id_len == 1:
        return False
    divisors = [1]
    for i in range(2, id_len//2+1):
        if id_len % i == 0:
            divisors.append(i)
            if i != id_len//i:
                divisors.append(id_len//i)
    for divisor in divisors:
        this_divisor = True
        if id_len % divisor == 0:
            subnumbers = [
                int(id // math.pow(10, (id_len // divisor - i - 1)*divisor) % math.pow(10, divisor))
                for i in range(id_len // divisor) ]
            for i in range(1, len(subnumbers)):
                if subnumbers[i] != subnumbers[0]:
                    # print(id, subnumbers, i)
                    this_divisor = False
                    break
            if this_divisor:
                return True
    return False

with open(args.filename, 'rt') as file:
    result = 0
    ranges = file.read().split(',')
    invalid_ids = []
    for _range in ranges:
        a, b = map(int, _range.split('-'))
        while a <= b:
            if is_invalid(a):
                invalid_ids.append(a)
            a += 1
    print(invalid_ids, sum(invalid_ids))
