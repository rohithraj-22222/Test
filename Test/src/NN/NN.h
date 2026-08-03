#pragma once
#include"Activation.h"
#include"Model(V2).h"

Matrix GetInput(int size)
{
	Matrix input(size, 1);

	std::cout << "\nEnter Input\n";
	std::cout << "----------------------\n";

	for (int i = 0;i < size;i++)
	{
		std::cout << "Input[" << i << "] : ";
		std::cin >> input(i, 0);
	}

	return input;
}

#pragma once

#include "NN.h"

void TrainTruthTable(Model& brain,double learningRate = 0.01,int epochs = 100000)
{
    std::vector<Matrix> inputs;
    std::vector<Matrix> targets;

    int samples;

    std::cout << "\n=====================================\n";
    std::cout << "      Truth Table Trainer\n";
    std::cout << "=====================================\n";

    std::cout << "\nNumber of samples : ";
    std::cin >> samples;

    for (int i = 0; i < samples; i++)
    {
        Matrix input(2, 1);
        Matrix target(1, 1);

        std::cout << "\nSample " << i + 1 << '\n';

        std::cout << "Input 1 : ";
        std::cin >> input(0, 0);

        std::cout << "Input 2 : ";
        std::cin >> input(1, 0);

        std::cout << "Output  : ";
        std::cin >> target(0, 0);

        inputs.push_back(input);
        targets.push_back(target);
    }

    std::cout << "\nTraining...\n\n";

    brain.Train(inputs, targets, learningRate, epochs);
    brain.Train(inputs, targets, learningRate, epochs);
    brain.Train(inputs, targets, learningRate, epochs);
    brain.Train(inputs, targets, learningRate, epochs);

    std::cout << "\nTraining Complete!\n";
}