#include<iostream>
#include<random>

static std::random_device device;
static std::mt19937 generator(device());

float Random(float lb, float ub) {

	std::uniform_real_distribution<float> dist(lb, ub);

	return (dist(generator));
}