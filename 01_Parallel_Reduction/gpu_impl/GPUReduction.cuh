//
// Created by bender on 05/10/2025.
//

#ifndef CUDA_LEARNING_GPUREDUCTION_HPP
#define CUDA_LEARNING_GPUREDUCTION_HPP


class GPU_Reduction
{
public:
    GPU_Reduction(const float* arr, size_t n);
    ~GPU_Reduction();

    float Reduce() const;

private:


    const size_t N;

    float* m_arr;
    float* m_partial;

};


#endif //CUDA_LEARNING_GPUREDUCTION_HPP