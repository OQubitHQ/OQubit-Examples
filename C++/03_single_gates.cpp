#include <oqubit.hpp>
#include<iostream>
int main() {
    oq::Gate::init();
    oq::Qubit q = oq::Qubit::zero();
    oq::Gate::H(q);
    oq::Gate::X(q);
    oq::Gate::Z(q);
    oq::Gate::S(q);
    oq::Gate::T(q);
    oq::Gate::S_DAGGER(q);
    oq::Gate::T_DAGGER(q);
    q = oq::Gate::R(q, 3);
    std::cout<<q.alpha_real()<<"\t"<<q.alpha_imag()<<"\n";
    std::cout<<q.beta_real()<<"\t"<<q.beta_imag();
    oq::Gate::S(q);
    oq::Gate::shutdown();
}