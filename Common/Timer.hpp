//
// Created by bender on 05/10/2025.
//

#ifndef CUDA_PROJECTS_TIMER_HPP
#define CUDA_PROJECTS_TIMER_HPP

#include <chrono>
class Timer
{
public:
    void tic()
    {
        start = std::chrono::high_resolution_clock::now();
    }
    double toc()
    {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end - start).count();
    }
private:
    std::chrono::high_resolution_clock::time_point start;
};




#endif //CUDA_PROJECTS_TIMER_HPP