//
// Created by bender on 05/10/2025.
//

#ifndef CUDA_LEARNING_HELPER_HPP
#define CUDA_LEARNING_HELPER_HPP

#include <cstddef>
#include <vector>

class Helper
{
public:
    Helper() = default;

    template <typename T>
    std::vector<T> VectorInit(size_t N);

private:

};


template <typename T>
std::vector<T> Helper::VectorInit(size_t N)
{
    std::vector<T> arr;

    for(size_t i = 1; i <= N; ++i)
    {
        arr.emplace_back(i);
    }
    return arr;
}



#endif //CUDA_LEARNING_HELPER_HPP