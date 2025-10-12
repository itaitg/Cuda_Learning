//
// Created by itaitg on 10/12/25.
//

#include "GPUMatrix.cuh"

#define TILE_SIZE 16

__global__
void MatMulTiled(const float* A, const float* B, float* C, int N)
{
    __shared__ float tileA[TILE_SIZE][TILE_SIZE];
    __shared__ float tileB[TILE_SIZE][TILE_SIZE];

    int row = blockIdx.y * TILE_SIZE + threadIdx.y;
    int col = blockIdx.x * TILE_SIZE + threadIdx.x;

    float sum = 0.0f;

    for (int t = 0; t < (N + TILE_SIZE - 1) / TILE_SIZE; t++)
    {
        if (row < N && (t * TILE_SIZE + threadIdx.x) < N)
            tileA[threadIdx.y][threadIdx.x] = A[row * N + t * TILE_SIZE + threadIdx.x];
        else
            tileA[threadIdx.y][threadIdx.x] = 0.0f;

        if (col < N && (t * TILE_SIZE + threadIdx.y) < N)
            tileB[threadIdx.y][threadIdx.x] = B[(t * TILE_SIZE + threadIdx.y) * N + col];
        else
            tileB[threadIdx.y][threadIdx.x] = 0.0f;

        __syncthreads();

        for (int k = 0; k < TILE_SIZE; k++)
            sum += tileA[threadIdx.y][k] * tileB[k][threadIdx.x];

        __syncthreads();
    }
    if (row < N && col < N)
        C[row * N + col] = sum;
}

GPUMatrix::GPUMatrix(const float *mat,const size_t N): N(N)
{
    cudaMalloc(&m_mat, sizeof(float) * N * N);
    cudaMemcpy(m_mat, mat, N * N * sizeof(float), cudaMemcpyHostToDevice);
}
GPUMatrix::~GPUMatrix()
{
    cudaFree(&m_mat);
}

void GPUMatrix::Multiply(float *mat, float *result) const
{
    float* d_mat;
    float* d_result;
    cudaMalloc(&d_mat, sizeof(float) * N * N);
    cudaMalloc(&d_result, sizeof(float) * N * N);
    cudaMemcpy(d_mat, mat, N * N * sizeof(float), cudaMemcpyHostToDevice);

    dim3 block(TILE_SIZE, TILE_SIZE);
    dim3 grid((N + TILE_SIZE - 1) / TILE_SIZE, (N + TILE_SIZE - 1) / TILE_SIZE);

    MatMulTiled<<<grid, block>>>(m_mat ,d_mat ,d_result , N);
    cudaDeviceSynchronize();
    cudaMemcpy(result, d_result, sizeof(float) * N * N, cudaMemcpyDeviceToHost);

    cudaFree(&d_mat);
    cudaFree(&d_result);
}


