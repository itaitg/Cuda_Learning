//
// Created by bender on 08/10/2025.
//

#include <iostream>

#include "CPUMatrix.hpp"
#include "GPUMatrix.cuh"


void PrintMat(const float* mat, size_t N)
{
    for(size_t i = 0; i < N*N; ++i)
    {
        std::cout << mat[i] << " ";
        if(i % N == N-1)
        {
            std::cout << std::endl;
        }
    }
}

void CPU()
{
    const size_t SIZE = 2;
    float matA[SIZE*SIZE] = {2, 2, 2, 2};
    float matB[SIZE*SIZE] = {1, 1, 1, 1};
    float matC[SIZE*SIZE] = {};

    CPUMatrix test(matA, SIZE);

    std::cout << "CPU Test" << std::endl;
    test.Multiply(matB, matC);

    PrintMat(matC, SIZE);
}


void GPU()
{
    const size_t SIZE = 2;
    float matA[SIZE*SIZE] = {2, 2, 2, 2};
    float matB[SIZE*SIZE] = {1, 1, 1, 1};
    float matC[SIZE*SIZE] = {};

    GPUMatrix test(matA, SIZE);
    std::cout << "GPU Test" << std::endl;

    test.Multiply(matB, matC);

    PrintMat(matC, SIZE);
}


int main()
{
    CPU();
    GPU();

    return 0;
}