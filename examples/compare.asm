# 5 <= 7 -> 1
acc = 5
mem[600] = acc
acc = 7
mem[600] = (mem[600] <= acc)

# 7 <= 7 -> 1
acc = 7
mem[601] = acc
acc = 7
mem[601] = (mem[601] <= acc)

# 9 <= 7 -> 0
acc = 9
mem[602] = acc
acc = 7
mem[602] = (mem[602] <= acc)
