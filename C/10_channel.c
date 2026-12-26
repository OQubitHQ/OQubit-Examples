#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <oqubit.h>
static void print_density_matrix(const DensityMatrix *rho){
    for (size_t i = 0; i < rho->dimension; i++) {
        for (size_t j = 0; j < rho->dimension; j++) {
            double complex value = density_matrix_get(rho, i, j);
            printf("%8.4f %+8.4fi  ", creal(value), cimag(value));
        }
        printf("\n");
    }
}
int main(void){
    const double p = 0.2;
    const double gamma = 0.1;
    DensityMatrix *rho = density_matrix_create(2);
    if (!rho) return 1;
    density_matrix_set(rho, 0, 0, 1.0);
    printf("Initial Density Matrix:\n");
    print_density_matrix(rho);
    const double complex bit_flip[] = {sqrt(1.0 - p), 0.0,0.0, sqrt(1.0 - p),0.0, sqrt(p),sqrt(p), 0.0};
    QuantumChannel *bit_channel = quantum_channel_create(2, 2, bit_flip);
    if (!bit_channel) goto cleanup;
    const double complex amplitude_damping[] = {1.0, 0.0,0.0, sqrt(1.0 - gamma),0.0, sqrt(gamma),0.0, 0.0};
    QuantumChannel *damping_channel =quantum_channel_create(2, 2, amplitude_damping);
    if (!damping_channel){
        quantum_channel_free(bit_channel);
        goto cleanup;
    }
    QuantumChannel *combined = quantum_channel_compose(damping_channel,bit_channel);
    if (!combined){
        quantum_channel_free(damping_channel);
        quantum_channel_free(bit_channel);
        goto cleanup;
    }
    printf("\nApplying composed quantum channel...\n");
    DensityMatrix *result = quantum_channel_apply(combined, rho);
    if (!result) {
        quantum_channel_free(combined);
        quantum_channel_free(damping_channel);
        quantum_channel_free(bit_channel);
        goto cleanup;
    }
    printf("\nFinal Density Matrix:\n");
    print_density_matrix(result);
    printf("\nTrace: %.6f\n",density_matrix_trace(result));
    density_matrix_free(result);
    quantum_channel_free(combined);
    quantum_channel_free(damping_channel);
    quantum_channel_free(bit_channel);
cleanup:
    density_matrix_free(rho);
    return 0;
}