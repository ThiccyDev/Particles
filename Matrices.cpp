#include "Matrices.h"
#include <iostream>
#include <iomanip>
using namespace std;

namespace Matrices
{
	Matrix::Matrix(int _rows, int _cols)
	{
		rows = _rows;
		cols = _cols;

		a.resize(_rows);

		for (size_t i = 0; i < rows; i++)
		{
			a.at(i).resize(_cols);
		}

		for (size_t i = 0; i < _rows; i++)
		{
			for (size_t j = 0; j < _cols; j++)
			{
				a.at(i).at(j) = 0.0;
			}
		}
	}

	Matrix operator+(const Matrix& a, const Matrix& b)
	{
		int aRows = a.getRows();
		int bCols = b.getCols();
		int aCols = a.getCols();
		int bRows = b.getRows();

		Matrix c(aRows, bCols);

		if (aCols != bCols || aRows != bRows)
		{
			throw new runtime_error("Error: dimensions must agree");
		}

		for (size_t i = 0; i < aRows; i++)
		{
			for (size_t j = 0; j < aCols; j++)
			{
				c(i, j) = a(i, j) + b(i, j);
			}
		}

		return c;
	}

	Matrix operator*(const Matrix& a, const Matrix& b)
	{
		int aRows = a.getRows();
		int bCols = b.getCols();
		int aCols = a.getCols();
		int bRows = b.getRows();

		Matrix c(aRows, bCols);

		if (aCols != bRows)
		{
			throw new runtime_error("Error: dimensions must agree");
		}

		for (size_t i = 0; i < aRows; i++)
		{
			for (size_t k = 0; k < bCols; k++)
			{
				double sum = 0;
				for (int j = 0; j < aCols; j++)
				{
					sum += a(i, j) * b(j, k);
				}
				c(i, k) = sum;
			}
		}

		return c;
	}

	bool operator==(const Matrix& a, const Matrix& b)
	{
		int aRows = a.getRows();
		int bCols = b.getCols();
		int aCols = a.getCols();
		int bRows = b.getRows();

		if (aRows != bRows || aCols != bCols)
		{
			return false;
		}

		for (size_t i = 0; i < aRows; i++)
		{
			for (size_t j = 0; j < aCols; j++)
			{
				if (abs(a(i, j) - b(i, j)) > 0.001) return false;
			}
		}

		return true;
	}

	bool operator!=(const Matrix& a, const Matrix& b)
	{
		int aRows = a.getRows();
		int bCols = b.getCols();
		int aCols = a.getCols();
		int bRows = b.getRows();

		if (aRows != bRows || aCols != bCols)
		{
			return true;
		}

		for (size_t i = 0; i < aRows; i++)
		{
			for (size_t j = 0; j < aCols; j++)
			{
				if (abs(a(i, j) - b(i, j)) > 0.001) return true;
			}
		}

		return false;
	}

	ostream& operator<<(ostream& os, const Matrix& a)
	{
		for (size_t i = 0; i < a.getRows(); i++)
		{
			for (size_t j = 0; j < a.getCols(); j++)
			{
				os << setw(10) << a(i, j);
				if (j < a.getCols() - 1) os << ", ";
			}
			cout << endl;
		}
		return os;
	}

	RotationMatrix::RotationMatrix(double theta) : Matrix(2, 2) {
		a[0][0] = cos(theta);
		a[0][1] = -sin(theta);
		a[1][0] = sin(theta);
		a[1][1] = cos(theta);
	}

	ScalingMatrix::ScalingMatrix(double scale) : Matrix(2, 2) {
		a[0][0] = scale; a[0][1] = 0;
		a[1][0] = 0;     a[1][1] = scale;
	}

	TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols) : Matrix(2, nCols) {
		for (size_t i = 0; i < nCols; i++) {
			a[0][i] = xShift;
			a[1][i] = yShift;
		}
	}
}