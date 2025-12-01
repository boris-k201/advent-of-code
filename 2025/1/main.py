with open('input.txt', 'rt') as file:
    dial = 50
    result = 0
    print('-- 50')
    for i, line in enumerate(file):
        direction = line[0]
        value = int(line[1:])
        dial = (dial + value * (1 if direction == 'R' else -1) + 100) % 100
        if dial == 0:
            result += 1
        print (f'{i:02}: {direction} {value} -> {dial}')
    print(result)
