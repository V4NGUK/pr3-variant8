# Tests from the specification (variant 8).
acc = 240
acc = mem[acc + 95]
mem[368] = acc
mem[606] = (mem[606] <= acc)
