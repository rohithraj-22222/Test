#pragma once
#include"matrix.h"

class Dense
{
    

public:
    
    Matrix weights, bias;

    Dense(int input_size, int output_size) : weights(output_size, input_size) , bias(output_size, 1)
    {
        weights.RandomInitialize();
        bias.RandomInitialize();
    }

    Matrix Forward(const Matrix & Input) const 
    {
        return (weights * Input) + bias;
    }

	void Display() const
	{
        std::cout << "\nWeights : \n";
        weights.Display();

        std::cout << "\nBias : \n";
        bias.Display();
        std::cout << '\n';
	}

    void Update(const Matrix& dW, const Matrix& dB, double learningRate)
    {
        weights -= dW * learningRate;

        bias -= dB * learningRate;
    }

};