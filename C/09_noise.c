#include <stdio.h>
#include <complex.h>
#include <oqubit.h>
void print_density_matrix(const DensityMatrix *rho){
    for (size_t i = 0; i < rho->dimension; i++) {
        for (size_t j = 0; j < rho->dimension; j++) {
            double complex value = density_matrix_get(rho, i, j);
            printf("%8.4f %+8.4fi  ", creal(value), cimag(value));
        }
        printf("\n");
    }
}
int main(void){
    DensityMatrix *rho = density_matrix_create(2);
    if (!rho) return 1;
    density_matrix_set(rho, 0, 0, 1.0);
    printf("Initial Density Matrix:\n");
    print_density_matrix(rho);
    DensityMatrix *noisy = noise_bit_flip(rho, 0.2);
    if (!noisy) {
        density_matrix_free(rho);
        return 1;
    }
    printf("\nAfter Bit Flip Noise (p = 0.2):\n");
    print_density_matrix(noisy);
    printf("\nTrace: %.4f\n", density_matrix_trace(noisy));
    density_matrix_free(noisy);
    density_matrix_free(rho);
    return 0;
}
