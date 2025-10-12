//
// Created by bender on 05/10/2025.
//

#ifndef CUDA_LEARNING_CPUREDUCTION_HPP
#define CUDA_LEARNING_CPUREDUCTION_HPP


#include <cstddef>
#include <vector>

class CPU_Reduction
{
public:
    CPU_Reduction(const std::vector<float>& arr);

    float Reduce() const;

private:
    const std::vector<float>& m_arr;

};

#endif //CUDA_LEARNING_CPUREDUCTION_HPP