#include <stdio.h>
#include <complex.h>
#include <oqubit.h>
static void print_density_matrix(const DensityMatrix *rho){
    for (size_t i = 0; i < rho->dimension; i++) {
        for (size_t j = 0; j < rho->dimension; j++) {
            double complex value =
                density_matrix_get(rho, i, j);
            printf("%8.4f %+8.4fi  ",
                   creal(value), cimag(value));
        }
        printf("\n");
    }
}
int main(void){
    DensityMatrix *rho = density_matrix_create(8);
    if (!rho) return 1;
    rho->data[0 * 8 + 0] = 0.5;
    rho->data[0 * 8 + 7] = 0.5;
    rho->data[7 * 8 + 0] = 0.5;
    rho->data[7 * 8 + 7] = 0.5;
    printf("Original GHZ Density Matrix:\n");
    print_density_matrix(rho);
    size_t dimensions[] = {2, 2, 2};
    size_t keep[] = {0, 2};
    DensityMatrix *reduced = partial_trace(rho,dimensions,3,keep,2);
    if (!reduced) {
        printf("Partial trace failed.\n");
        density_matrix_free(rho);
        return 1;
    }
    printf("\nReduced Density Matrix (A,C):\n");
    print_density_matrix(reduced);
    printf("\nReduced Trace: %.4f\n",density_matrix_trace(reduced));
    density_matrix_free(reduced);
    density_matrix_free(rho);
    return 0;
}