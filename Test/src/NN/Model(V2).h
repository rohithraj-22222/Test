#pragma once
#include"Dense.h"
#include"Activation.h"
#include<vector>

using ActivationFunction = double(*)(double);

struct Layer
{
	Dense dense;

	ActivationFunction activation, derivative;

	Layer(int in, int out, double (*act)(double), double (*act_D)(double)) : dense(in, out), activation(act), derivative(act_D)
	{}

	Matrix input, output, z, delta;
};

class Model {

private:

	std::vector<Layer> layers;

public:
	
	Model() = default;

	void AddLayer(int input, int output, double(*activation)(double), double(*activation_D)(double)) {

		layers.emplace_back(input, output , activation , activation_D);

	}

	Matrix Forward(const Matrix& input)
	{
		Matrix x = input;

		for (auto& layer : layers) {
			
			layer.input = x;
			layer.z = layer.dense.Forward(layer.input);
			layer.output = layer.z;
			layer.output.Apply(layer.activation);

			x = layer.output;
		}
		return x;
	}

	Matrix Predict(const Matrix& input)
	{
		return Forward(input);
	}

	double MSE(const Matrix& prediction, const Matrix& target) const // Mean Square Error
	{
		Matrix error = prediction - target ; 

		Matrix squared = error.Hadamard(error);

		return squared.Sum() / squared.Size();
	}

    void Backward(const Matrix& target, double learningRate)
    {
        //==========================
        // OUTPUT LAYER
        //==========================

        Layer& last = layers.back();

        // Error = prediction - target
        Matrix error = last.output - target;

        // sigmoid'(z)
        Matrix derivative = last.z;
        derivative.Apply(last.derivative);

        // delta = error ⊙ derivative
        last.delta = error.Hadamard(derivative);

        // Weight gradient
        Matrix dW = last.delta * last.input.Transpose();

        // Bias gradient
        Matrix dB = last.delta;

        // Update parameters
        last.dense.Update(dW, dB, learningRate);

        //==========================
        // HIDDEN LAYERS
        //==========================

        for (int i = (int)layers.size() - 2; i >= 0; --i)
        {
            Layer& current = layers[i];
            Layer& next = layers[i + 1];

            //--------------------------------------------------
            // delta = (W^T * next.delta) ⊙ activation'(z)
            //--------------------------------------------------

            Matrix propagated = next.dense.weights.Transpose() * next.delta;

            Matrix derivative = current.z;
            derivative.Apply(current.derivative);

            current.delta = propagated.Hadamard(derivative);

            //--------------------------------------------------
            // Gradients
            //--------------------------------------------------

            Matrix dW = current.delta * current.input.Transpose();

            Matrix dB = current.delta;

            //--------------------------------------------------
            // Update
            //--------------------------------------------------

            current.dense.Update(dW, dB, learningRate);
        }
    }

    void Train_S(const Matrix& input, const Matrix& target, double learningRate, int iterations, bool verbose = false)
    {
        for (int i = 0; i < iterations; i++)
        {
            Matrix output = Forward(input);

            if (verbose)
            {
                std::cout << "Iteration "
                    << i
                    << " Loss = "
                    << MSE(output, target)
                    << '\n';
            }

            Backward(target, learningRate);
        }
    }

    void Train(const std::vector<Matrix>& inputs, const std::vector<Matrix>& targets, double learningRate, int epochs)
    {
        if (inputs.size() != targets.size())
            return;

        for (int epoch = 0; epoch < epochs; epoch++)
        {
            double loss = 0.0;

            for (size_t i = 0; i < inputs.size(); i++)
            {
                Matrix output = Forward(inputs[i]);

                loss += MSE(output, targets[i]);

                Backward(targets[i], learningRate);
            }

            //std::cout << "Epoch "
            //    << epoch
            //    << "  Loss = "
            //    << loss / inputs.size()
            //    << '\n';
        }
    }

    void Save(const std::string& filename)
    {
        std::ofstream out(filename);

        if (!out)
        {
            std::cout << "\nFailed to create file!\n";
            return;
        }

        std::cout << "\nSaving model...\n";

        out << layers.size() << '\n';

        for (auto& layer : layers)
        {
            layer.dense.weights.Save(out);
            layer.dense.bias.Save(out);
        }

        out.close();

        std::cout << "\nModel saved successfully!\n";
    }

    void Load(const std::string& filename)
    {
        std::ifstream in(filename);

        if (!in) {
            std::cout << "\nNOT FOUND\n";
            return;
        }


        int numberOfLayers;

        in >> numberOfLayers;

        for (int i = 0; i < numberOfLayers; i++)
        {
            layers[i].dense.weights.Load(in);

            layers[i].dense.bias.Load(in);
        }

        in.close();
        std::cout << "LOAD SUCCESS\n";
    }
};