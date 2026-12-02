# Source vector: addresses 512..516, values [0, 1, 17, 240, 255].
# Destination vector: addresses 600..604.
acc = 0
mem[512] = acc
acc = 1
mem[513] = acc
acc = 17
mem[514] = acc
acc = 240
mem[515] = acc
acc = 255
mem[516] = acc

acc = 2
acc = mem[acc + 510]
mem[600] = acc
acc = 2
acc = mem[acc + 511]
mem[601] = acc
acc = 2
acc = mem[acc + 512]
mem[602] = acc
acc = 2
acc = mem[acc + 513]
mem[603] = acc
acc = 2
acc = mem[acc + 514]
mem[604] = acc
