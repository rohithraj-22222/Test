#pragma once
#include<cmath>
#include<utility>

// Functions : 

double A_sigmoid(const double x) {
	return 1.0 / (1.0 + std::exp(-x));
}

double A_ReLU(const double x) {
	return std::max(0.0, x);
}

double A_tanh(const double x) {
	return std::tanh(x);
}

double A_leaky_relu(const double x, double alpha = 0.01) {
	return (x > 0.0) ? x : alpha * x;
}

// Function derivatives : 

double A_D_sigmoid(const double x) {
	return A_sigmoid(x) * (1 - A_sigmoid(x));
}

double A_D_ReLU(const double x) {
	if (x > 0)
		return 1.0;
	else
		return 0.0;
}

double A_D_tanh(const double x) {
	return { 1 - std::pow( std::tanh(x) , 2 ) };
} 

double A_D_leaky_relu(const double x, double alpha = 0.01) {
	if (x > 0)
		return 1.0;
	else
		return alpha;
}