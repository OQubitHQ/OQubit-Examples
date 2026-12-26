#include <iostream>
#include <oqubit.hpp>
int main() {
    const double gamma = 0.3;
    oq::QuantumChannel::KrausOperators operators = {{{1.0, 0.0},{0.0, std::sqrt(1.0 - gamma)}},{{0.0, std::sqrt(gamma)},{0.0, 0.0}}};
    oq::QuantumChannel channel(2, operators);
    oq::Qubit q = oq::Qubit::plus();
    oq::DensityMatrix rho(q);
    std::cout << "Original Density Matrix:\n";
    rho.print();
    std::cout << "\nKraus operators: "<< channel.kraus_count() << '\n';
    auto result = channel.apply(rho);
    std::cout << "\nAfter Quantum Channel:\n";
    result.print();
    std::cout << "\nTrace: " << result.trace() << '\n';
    return 0;
}