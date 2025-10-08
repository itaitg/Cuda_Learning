//
// Created by bender on 05/10/2025.
//


#include <iostream>

#include "CPUReduction.hpp"
#include "GPUReduction.cuh"
#include "Helper.hpp"
#include "Timer.hpp"

int main()
{
    const size_t SIZE = 1<<19;
    Helper init;
    auto cpu_arr = init.VectorInit<float>(SIZE);
    auto gpu_arr = init.VectorInit<float>(SIZE);

    Timer cpu_timer;
    Timer gpu_timer;

    CPU_Reduction cpu_test(cpu_arr);
    GPU_Reduction gpu_test(gpu_arr.data(), SIZE);


    cpu_timer.tic();
    cpu_test.Reduce();
    auto cpu_res = cpu_timer.toc();

    gpu_timer.tic();
    gpu_test.Reduce();
    auto gpu_res = gpu_timer.toc();

    std::cout << "CPU result: " << " (" << cpu_res << " ms)\n";
    std::cout << "GPU result: " << " (" << gpu_res << " ms)\n";
    std::cout << "Speedup: " << cpu_res / gpu_res << "x\n";

    return 0;
}