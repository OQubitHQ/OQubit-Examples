#include <stdio.h>
#include <complex.h>
#include <oqubit.h>
static void print_density_matrix(const DensityMatrix *rho){
    if (!rho) {
        printf("Invalid density matrix.\n");
        return;
    }
    for (size_t i = 0; i < rho->dimension; i++) {
        for (size_t j = 0; j < rho->dimension; j++) {
            double complex value = density_matrix_get(rho, i, j);
            printf("%8.4f %+8.4fi  ",creal(value),cimag(value));
        }
        printf("\n");
    }
}
int main(void){
    DensityMatrix *rho = density_matrix_create(4);
    if (!rho) {
        printf("Failed to create density matrix.\n");
        return 1;
    }
    density_matrix_set(rho, 0, 0, 0.5);
    density_matrix_set(rho, 0, 3, 0.5);
    density_matrix_set(rho, 3, 0, 0.5);
    density_matrix_set(rho, 3, 3, 0.5);
    printf("Original Density Matrix:\n");
    print_density_matrix(rho);
    size_t dimensions[] = {2, 2};
    size_t keep[] = {0};
    DensityMatrix *reduced = partial_trace(rho,dimensions,2,keep,1);
    if (!reduced) {
        printf("Partial trace failed.\n");
        density_matrix_free(rho);
        return 1;
    }
    printf("\nReduced Density Matrix (A):\n");
    print_density_matrix(reduced);
    printf("\nOriginal Trace: %.4f\n", density_matrix_trace(rho));
    printf("Reduced Trace: %.4f\n", density_matrix_trace(reduced));
    density_matrix_free(reduced);
    density_matrix_free(rho);
    return 0;
}
