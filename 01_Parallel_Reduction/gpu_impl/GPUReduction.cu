//
// Created by bender on 05/10/2025.
//

#include <vector>

#include "GPUReduction.cuh"


__global__
void GPUReduce(float* arr, float* partial, size_t N)
{
    __shared__ float cache[256];
    int tid = threadIdx.x + blockIdx.x * blockDim.x;
    int cacheIndex = threadIdx.x;

    float temp = 0;
    while (tid < N)
    {
        temp += arr[tid];
        tid += blockDim.x * gridDim.x;
    }
    cache[cacheIndex] = temp;

    __syncthreads();

    int i = blockDim.x / 2;
    while (i != 0)
    {
        if (cacheIndex < i)
            cache[cacheIndex] += cache[cacheIndex + i];
        __syncthreads();
        i /= 2;
    }

    if (cacheIndex == 0)
        partial[blockIdx.x] = cache[0];
}




GPU_Reduction::GPU_Reduction(const float* arr, const size_t n): N(n)
{
    cudaMalloc(&m_arr, n * sizeof(float));
    cudaMalloc(&m_partial, 256 * sizeof(float));
    cudaMemcpy(m_arr, arr, n * sizeof(float), cudaMemcpyHostToDevice);
}

GPU_Reduction::~GPU_Reduction()
{
    cudaFree(m_arr);
    cudaFree(m_partial);
}

float GPU_Reduction::Reduce() const
{
    int threadsPerBlock = 256;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;

    GPUReduce<<<blocksPerGrid, threadsPerBlock>>>(m_arr, m_partial, N);

    std::vector<float> ress_arr(blocksPerGrid);
    cudaMemcpy(ress_arr.data(), m_partial, blocksPerGrid * sizeof(float), cudaMemcpyDeviceToHost);

    float result = 0;
    for (auto v : ress_arr)
        result += v;

    return result;
}



