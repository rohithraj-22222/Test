#include<iostream>
#include"NN/NN.h"

int main()
{
    Model brain;

    brain.AddLayer(2, 4, A_sigmoid, A_D_sigmoid);
    brain.AddLayer(4, 1, A_sigmoid, A_D_sigmoid);

    brain.Load("AND.nn");

    TrainTruthTable(brain);

    brain.Save("AND.nn");

    while (true)
    {
        Matrix input = GetInput(2);

        Matrix output = brain.Predict(input);

        std::cout << "\nPrediction\n";
        output.Display();

        char again;

        std::cout
            << "\nTest another input? (y/n): ";

        std::cin >> again;

        if (again != 'y' && again != 'Y')
            break;
    }

    return 0;
}