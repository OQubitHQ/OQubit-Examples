#include <oqubit.hpp>
#include <iostream>
int main() {
    try {
        oq::Gate::init();
        oq::Qubit q = oq::Qubit::zero();
        std::cout << "Initial qubit:\n";
        oq::Gate::H(q);
        oq::Gate::S(q);
        oq::Gate::S_DAGGER(q);
        oq::Gate::T(q);
        oq::Gate::T_DAGGER(q);
        std::cout << "\nAfter gates:\n";
        std::cout<<q.alpha_imag()<<q.alpha_real();
        std::cout << "\nAfter R gate:\n";
        q = oq::Gate::R(q, 3);
        std::cout<<q.alpha_imag()<<q.alpha_real();
        std::cout<<q.beta_imag()<<q.beta_real();
        oq::Gate::shutdown();
        std::cout << "\nOQubit C++ test passed!\n";
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}