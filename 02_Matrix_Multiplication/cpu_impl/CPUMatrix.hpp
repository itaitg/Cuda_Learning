//
// Created by bender on 08/10/2025.
//

#ifndef CUDA_LEARNING_CPUMATRIX_HPP
#define CUDA_LEARNING_CPUMATRIX_HPP

#include <cstddef>

class CPUMatrix
{
public:
    CPUMatrix(const float* mat, size_t N);

    void Multiply(float* mat, float* result) const;

private:
    const float* m_mat;
    const size_t N;
};


#endif //CUDA_LEARNING_CPUMATRIX_HPP