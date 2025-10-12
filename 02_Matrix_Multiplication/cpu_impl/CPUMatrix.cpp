//
// Created by bender on 08/10/2025.
//

#include "CPUMatrix.hpp"



CPUMatrix::CPUMatrix(const float* mat, const size_t N): m_mat(mat), N(N)
{}

void CPUMatrix::Multiply(float* mat, float* result) const
{
    for(size_t i = 0; i < N; ++i)
    {
        for(size_t j = 0; j < N; ++j)
        {
            size_t counter = 0;
            result[i * N + j] = 0;
            while(counter < N)
            {
                result[i * N + j] += m_mat[i * N + counter] * mat[j + counter * N];
                ++counter;
            }
        }
    }
}
