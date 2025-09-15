#include <iostream>

#include "A.hpp"
#include "B.hpp"
#include "Base.hpp"
#include "C.hpp"

int main() {
    std::cout << "01------------------------------------" << std::endl;
    {
        std::cout << "Directly identify instances of A, B, and C via pointers "
                     "and refs:"
                  << std::endl;
        Base* a = new A;
        Base* b = new B;
        Base* c = new C;

        std::cout << "the actual type of the object pointed to by p:"
                  << std::endl;
        identify(a);
        identify(b);
        identify(c);
        std::cout << "---------------------" << std::endl;
        std::cout << "the actual type of the object referred to by p:"
                  << std::endl;
        identify(*a);
        identify(*b);
        identify(*c);

        delete a;
        delete b;
        delete c;
    }
    std::cout << "02------------------------------------" << std::endl;
    {
        std::cout << "Directly identify instances of A, B, and C:" << std::endl;
        A a;
        B b;
        C c;

        std::cout << "the actual type of the object referred to by p:"
                  << std::endl;
        identify(a);
        identify(b);
        identify(c);
    }
    std::cout << "03------------------------------------" << std::endl;
    {
        std::cout << "Randomly generate instances of A, B, and C:" << std::endl;
        for (int i = 0; i < 10; i++) {
            Base* base = generate();
            identify(base);
            identify(*base);
            delete base;
            std::cout << "---------------------" << std::endl;
        }
    }
    return 0;
}