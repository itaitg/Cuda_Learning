//
// Created by itaitg on 10/12/25.
//

#ifndef CUDA_LEARNING_GPUMATRIX_CUH
#define CUDA_LEARNING_GPUMATRIX_CUH

#include <cstddef>

class GPUMatrix
{
public:
    GPUMatrix(const float* mat, size_t N);
    ~GPUMatrix();

    void Multiply(float* mat, float* result) const;

private:
    float* m_mat;
    const size_t N;
};

#endif //CUDA_LEARNING_GPUMATRIX_CUH