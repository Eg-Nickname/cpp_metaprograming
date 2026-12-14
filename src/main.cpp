#include <iostream>
#include <memory>
#include <ostream>

#include "type_mapper.hpp"

auto main() -> int {
    // MP::TypeIdGetter g1{};
    // MP::TypeIdGetter g2{};

    // std::cout << "G1::Int Id: " << g1.get_id<int>()
    //           << ", G1::Long Id: " << g1.get_id<long>()
    //           << ", G1::Int Id: " << g1.get_id<int>() << std::endl;

    // std::cout << "G2::Long Id: " << g2.get_id<long>()
    //           << ", G2::Int Id: " << g2.get_id<int>()
    //           << ", G2::short Id: " << g2.get_id<short>()
    //           << ", G2::Int Id: " << g2.get_id<int>() << std::endl;

    // std::cout << "Int sum: " << MP::sum(1, 2, 3, 5) << std::endl;
    // std::cout << "Double sum: " << MP::sum(1.0, 2.0, 3.1, 5.5) << std::endl;

    // MP::logMessage(1, "kot", 1.0);

    // std::cout << MP::processValue(1) << std::endl;
    // std::cout << MP::processValue(-1) << std::endl;
    // std::cout << MP::processValue(3.0) << std::endl;
    // std::cout << MP::processValue("kot") << std::endl;

    // std::cout << MP::is_pointer_v<int> << ", " << MP::is_pointer_v<int*> <<
    // ", "
    //           << MP::is_pointer_v<const int*> << ", "
    //           << MP::is_pointer_v<std::shared_ptr<int>> << std::endl;

    std::cout << MP::is_even_v<10> << ", " << MP::is_even_v<3> << ", "
              << MP::is_even_v<-10> << std::endl;

    return 0;
}