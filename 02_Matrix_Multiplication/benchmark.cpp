//
// Created by itaitg on 10/12/25.
//


#include <iostream>

#include "GPUMatrix.cuh"
#include "CPUMatrix.hpp"
#include "Timer.hpp"
#include "Helper.hpp"

int main()
{
    const size_t SIZE = 100;
    Helper init;
    auto cpu_matA = init.VectorInit<float>(SIZE);
    auto cpu_matB = init.VectorInit<float>(SIZE);
    float cpu_matC[SIZE*SIZE] = {};
    CPUMatrix cpu_test(cpu_matA.data(), SIZE/2);
    Timer cpu_timer;


    auto gpu_matA = init.VectorInit<float>(SIZE);
    auto gpu_matB = init.VectorInit<float>(SIZE);
    float gpu_matC[SIZE*SIZE] = {};
    GPUMatrix gpu_test(gpu_matA.data(), SIZE/2);
    Timer gpu_timer;

    cpu_timer.tic();
    cpu_test.Multiply(cpu_matB.data(), cpu_matC);
    auto cpu_res = cpu_timer.toc();

    gpu_timer.tic();
    gpu_test.Multiply(gpu_matB.data(), gpu_matC);
    auto gpu_res = gpu_timer.toc();

    std::cout << "CPU result: " << " (" << cpu_res << " ms)\n";
    std::cout << "GPU result: " << " (" << gpu_res << " ms)\n";
    std::cout << "Speedup: " << cpu_res / gpu_res << "x\n";


    return 0;
}
