# X = [0, 255, 1, 254, 128, 127, 255, 0, 200, 50]
# Y = [255, 0, 0, 255, 127, 128, 255, 0, 199, 51]
# Result Y[i] = (X[i] <= Y[i]): [1, 0, 0, 1, 0, 1, 1, 1, 0, 1]
# X: 1000..1009; Y: 1100..1109; temporary cell: 1200.

# Initialize X.
acc = 0
mem[1000] = acc
acc = 255
mem[1001] = acc
acc = 1
mem[1002] = acc
acc = 254
mem[1003] = acc
acc = 128
mem[1004] = acc
acc = 127
mem[1005] = acc
acc = 255
mem[1006] = acc
acc = 0
mem[1007] = acc
acc = 200
mem[1008] = acc
acc = 50
mem[1009] = acc

# Initialize Y.
acc = 255
mem[1100] = acc
acc = 0
mem[1101] = acc
acc = 0
mem[1102] = acc
acc = 255
mem[1103] = acc
acc = 127
mem[1104] = acc
acc = 128
mem[1105] = acc
acc = 255
mem[1106] = acc
acc = 0
mem[1107] = acc
acc = 199
mem[1108] = acc
acc = 51
mem[1109] = acc

# Element 0: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1000]
mem[1200] = acc
acc = 0
acc = mem[acc + 1100]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1100] = acc

# Element 1: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1001]
mem[1200] = acc
acc = 0
acc = mem[acc + 1101]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1101] = acc

# Element 2: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1002]
mem[1200] = acc
acc = 0
acc = mem[acc + 1102]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1102] = acc

# Element 3: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1003]
mem[1200] = acc
acc = 0
acc = mem[acc + 1103]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1103] = acc

# Element 4: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1004]
mem[1200] = acc
acc = 0
acc = mem[acc + 1104]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1104] = acc

# Element 5: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1005]
mem[1200] = acc
acc = 0
acc = mem[acc + 1105]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1105] = acc

# Element 6: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1006]
mem[1200] = acc
acc = 0
acc = mem[acc + 1106]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1106] = acc

# Element 7: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1007]
mem[1200] = acc
acc = 0
acc = mem[acc + 1107]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1107] = acc

# Element 8: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1008]
mem[1200] = acc
acc = 0
acc = mem[acc + 1108]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1108] = acc

# Element 9: copy X[i] to temporary memory, compare it with Y[i], save to Y[i].
acc = 0
acc = mem[acc + 1009]
mem[1200] = acc
acc = 0
acc = mem[acc + 1109]
mem[1200] = (mem[1200] <= acc)
acc = 0
acc = mem[acc + 1200]
mem[1109] = acc
