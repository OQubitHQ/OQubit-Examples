#include <stdio.h>
#include <oqubit.h>
int main(void){
    // Basic Gates in Quantum Computing
    if (!gates_init()) {
        printf("Gate initialization failed\n");
        return 1;
    }
    matrix_print(H->m);
    matrix_print(CNOT->m);
    // 
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 1.0, .beta = 0.0};
    StateVector *sv = statevector_create(&q0, &q1);
    statevector_print(sv);
    StateVector *step1 =apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    statevector_print(step1);
    statevector_free(step1);
    statevector_free(sv);
    //
    Qubit qb={.alpha = 0.0, .beta = 1.0};
   // Qubit *qa=apply_single_gate(H,&qb);
    Qubit *qc=apply_single_gate(S_DAGGER,&qb);
    printf("\n%lf + %lf I\n",qubit_alpha_real(qc),qubit_alpha_imag(qc));
    printf("\n%lf + %lf I\n",qubit_beta_real(qc),qubit_beta_imag(qc));
    qubit_free(qc);
    gates_free();




    /*
    
    
    APPLY Rk Gate in Quantum Computing
    
    
    */
Qubit *qd = one(); // Use your existing initializer
Qubit *result = apply_rk(qd, 3);

if (result != NULL) {
    printf("Alpha: %lf + %lfi\n",
           qubit_alpha_real(result),
           qubit_alpha_imag(result));

    printf("Beta: %lf + %lfi\n",
           qubit_beta_real(result),
           qubit_beta_imag(result));
}

qubit_free(result);
qubit_free(qd);
    return 0;
}