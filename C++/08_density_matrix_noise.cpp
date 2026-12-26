#include<oqubit.hpp>
#include <iostream>
int main() {
    oq::Qubit q = oq::Qubit::zero();
    oq::DensityMatrix rho(q);
    std::cout << "Original Density Matrix:\n";
    rho.print();
    auto noisy = oq::Noise::bit_flip(rho, 0.1);
    std::cout << "\nAfter Bit Flip:\n";
    noisy.print();

    return 0;
}