#pragma once
#include<iostream>
#include<iomanip>
#include<vector>
#include<cmath>
#include <fstream>
#include <string>


float Random(float lb, float ub);

class Matrix
{
private :

	int rows, cols;

	std::vector< std::vector<double> > matrix;

public :
	
	Matrix() : rows(0), cols(0) {};

	Matrix(int r, int c) : rows(r), cols(c), matrix(r, std::vector<double>(c, 0.0f)) {}

	void Fill(double value)
	{
		for (int i = 0; i < rows; ++i)
		{
			for (int j = 0; j < cols; ++j)
			{
				matrix[i][j] = value ;
			}
		}
	}

	void Display() const
	{
		std::cout << '\n';

		for (int i = 0;i < rows;i++)
		{
			std::cout << "| ";

			for (int j = 0;j < cols;j++)
			{
				std::cout
					<< std::fixed
					<< std::setprecision(6)
					<< std::setw(12)
					<< matrix[i][j];
			}

			std::cout << " |\n";
		}

		std::cout << '\n';
	}

	void RandomInitialize()
	{
		for (int i = 0; i < rows; ++i)
		{
			for (int j = 0; j < cols; ++j)
			{
				matrix[i][j] = Random(-1.0f, +1.0f);
			}
		}
	}

	int Rows() const { return rows; }

	int Cols() const { return cols; }

	int Size() const { return rows * cols; }

	double& operator()(int r, int c)
	{
		return matrix[r][c];
	}

	const double& operator()(int r, int c) const
	{
		return matrix[r][c];
	}

	double Sum() const
	{
		double sum = 0.0;

		for (int i = 0; i < rows; ++i)
		{
			for (int j = 0; j < cols; ++j)
			{
				sum += matrix[i][j];
			}
		}

		return sum;
	}

	friend Matrix operator+(const Matrix& lhs, const Matrix& rhs) {
		if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
		{
			throw std::runtime_error(" -- YOU CANNOT ADD TWO UN-EQUAL MATRIX -- \n");
		}

		Matrix result(lhs.rows , lhs.cols);

		for (int i = 0; i < lhs.rows; ++i)
		{
			for (int j = 0; j < lhs.cols; ++j)
			{
				result.matrix[i][j] = lhs.matrix[i][j] + rhs.matrix[i][j];
			}
		}

		return result;
	}

	friend Matrix operator+=(Matrix& lhs, const Matrix& rhs) {
		if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
		{
			throw std::runtime_error(" -- YOU CANNOT ADD TWO UN-EQUAL MATRIX -- \n");
		}

		for (int i = 0; i < lhs.rows; ++i)
		{
			for (int j = 0; j < lhs.cols; ++j)
			{
				lhs.matrix[i][j] += rhs.matrix[i][j];
			}
		}
		return lhs;
	}

	friend Matrix operator-(const Matrix& lhs, const Matrix& rhs) {
		if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
		{
			throw std::runtime_error(" -- YOU CANNOT ADD TWO UN-EQUAL MATRIX -- \n");
		}

		Matrix result(lhs.rows, lhs.cols);

		for (int i = 0; i < lhs.rows; ++i)
		{
			for (int j = 0; j < lhs.cols; ++j)
			{
				result.matrix[i][j] = lhs.matrix[i][j] - rhs.matrix[i][j];
			}
		}

		return result;
	}

	friend Matrix operator-=(Matrix& lhs, const Matrix& rhs) {
		if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
		{
			throw std::runtime_error(" -- YOU CANNOT ADD TWO UN-EQUAL MATRIX -- \n");
		}

		for (int i = 0; i < lhs.rows; ++i)
		{
			for (int j = 0; j < lhs.cols; ++j)
			{
				lhs.matrix[i][j] -= rhs.matrix[i][j];
			}
		}

		return lhs;
	}

	friend Matrix operator*(const Matrix& lhs, const Matrix& rhs) {

		if (lhs.cols != rhs.rows)
		{
			throw std::runtime_error("Invalid matrix dimensions for multiplication.");
		}

		Matrix result(lhs.rows, rhs.cols);


		for (int i = 0; i < lhs.rows; ++i)
		{
			for (int j = 0; j < rhs.cols; ++j)
			{
				result.matrix[i][j] = 0.0;

				for (int k = 0; k < lhs.cols; ++k)
				{
					result.matrix[i][j] += lhs.matrix[i][k] * rhs.matrix[k][j];
				}
			}
		}

		return result;
	}

	friend Matrix operator*(const double& num, const Matrix& mat) {
		
		Matrix result(mat.rows , mat.cols);

		for (int i = 0; i < mat.rows; ++i)
		{
			for (int j = 0; j < mat.cols; ++j)
			{
				result.matrix[i][j] = num * mat.matrix[i][j];
			}
		}

		return result;
	}

	friend Matrix operator*(const Matrix& mat ,const double& num) {

		Matrix result(mat.rows, mat.cols);

		for (int i = 0; i < mat.rows; ++i)
		{
			for (int j = 0; j < mat.cols; ++j)
			{
				result.matrix[i][j] = mat.matrix[i][j] * num;
			}
		}

		return result;
	}

	friend Matrix operator/(const Matrix& mat , const double& num ) {

		if (num == 0)
		{
			throw std::runtime_error("Zero devision error.\n ");
		}

		Matrix result(mat.rows, mat.cols);

		for (int i = 0; i < mat.rows; ++i)
		{
			for (int j = 0; j < mat.cols; ++j)
			{
				result.matrix[i][j] = mat.matrix[i][j] / num;
			}
		}

		return result;
	}

	Matrix Transpose() const {
		
		Matrix result(cols , rows);

		for (int i = 0; i < rows; ++i)
		{
			for (int j = 0; j < cols; ++j)
			{
				result.matrix[j][i] = matrix[i][j];
			}
		}
		return result;
	}

	void T() {

		*this = Transpose();
	}

	Matrix Hadamard(const Matrix& mat) const {

		if (rows != mat.rows || cols != mat.cols)
			throw std::runtime_error(" -- YOU CANNOT HADAMARD TWO UN-EQUAL MATRIX -- \n");

		Matrix result(rows, cols);

		for (int i = 0; i < rows; ++i)
			for (int j = 0; j < cols; ++j)
				result.matrix[i][j] = matrix[i][j] * mat.matrix[i][j];

		return result;
	}

	template<typename Function>
	void Apply(Function fun) {

		for (int i = 0;i < rows;i++)
		{
			for (int j = 0;j < cols;j++)
			{
				matrix[i][j] = fun(matrix[i][j]);
			}
		}
	}

	void Save(std::ofstream& out) const
	{
		out << rows << ' ' << cols << '\n';

		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < cols; j++)
			{
				out << matrix[i][j] << ' ';
			}

			out << '\n';
		}
	}

	void Load(std::ifstream& in)
	{
		in >> rows >> cols;

		matrix.resize(rows);

		for (int i = 0; i < rows; i++)
		{
			matrix[i].resize(cols);

			for (int j = 0; j < cols; j++)
			{
				in >> matrix[i][j];
			}
		}
	}

};