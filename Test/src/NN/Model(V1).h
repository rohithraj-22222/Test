#pragma once
#include"Dense.h"
#include"Activation.h"

class Model {

private:

	Dense hidden;
	Dense output;

public:

	Model(int inputs, int hidden, int outputs) : hidden(inputs, hidden), output(hidden, outputs)
	{
	}

	Matrix Predict(const Matrix& input)
	{
		Matrix x = hidden.Forward(input);

		x.Apply(A_ReLU);

		x = output.Forward(x);

		x.Apply(A_sigmoid);

		return x;
	}

};