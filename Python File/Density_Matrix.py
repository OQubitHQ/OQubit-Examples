from oqubit import qubit, density_matrix

q = qubit.plus()
rho = density_matrix.from_qubit(q)

for i in range(2):
    for j in range(2):
        print(rho.get(i, j), end="  ")
    print()