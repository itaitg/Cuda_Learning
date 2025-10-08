//
// Created by bender on 05/10/2025.
//

#include <iostream>

#include "CPUReduction.hpp"
#include "GPUReduction.cuh"
#include "Helper.hpp"




int main()
{
    const size_t SIZE = 10;
    Helper init;
    auto arr = init.VectorInit<float>(SIZE);

    //CPU_Reduction test(arr);
    GPU_Reduction test(arr.data(), SIZE);

    std::cout << "the result is: " << test.Reduce() << std::endl;




    return 0;
}