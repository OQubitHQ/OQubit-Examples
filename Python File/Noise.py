from oqubit import qubit,density_matrix,noise

q = qubit.plus()
rho = density_matrix.from_qubit(q)

noisy =noise.amplitude_damping(rho, 0.3)

print(noisy.trace())

for i in range(2):
    for j in range(2):
        print(noisy.get(i, j), end="  ")
    print()