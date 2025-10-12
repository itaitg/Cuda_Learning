//
// Created by bender on 05/10/2025.
//

#include "CPUReduction.hpp"

CPU_Reduction::CPU_Reduction(const std::vector<float>& arr): m_arr(arr)
{}

float CPU_Reduction::Reduce() const
{
    float result = 0;

    for(const auto num : m_arr)
    {
        result += num;
    }

    return result;
}
