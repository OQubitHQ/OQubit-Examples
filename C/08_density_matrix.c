#include<oqubit.h>
int main(void){
Qubit *q = zero();
DensityMatrix *rho = density_matrix_from_qubit(q);
for (size_t i = 0; i < rho->dimension; i++) {
    for (size_t j = 0; j < rho->dimension; j++) {
        double complex value =
            density_matrix_get(rho, i, j);
        printf("%lf + %lfi\t",creal(value), cimag(value));
    }
    printf("\n");
}
density_matrix_free(rho);
    return 0;
}