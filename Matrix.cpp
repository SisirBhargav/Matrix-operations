#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class Matrix {
private:
	int rows, cols;
	vector<vector<int>> data;
public:
	Matrix(int rows, int cols) : rows(rows), cols(cols) {
		data.resize(rows, vector<int> (cols));
	}

	//member functions operator overloading
	//assigning and reading induvidual data
	int& operator()(int i, int j) {
		return data[i][j];
	}
	const int& operator()(int i, int j) const {
		return data[i][j];
	}
	// add function
	Matrix operator+(const Matrix& other) const {
		if (rows == other.rows && cols == other.cols) {
			Matrix result(rows, cols);
			for (int i = 0;i < rows;i++) {
				for (int j = 0;j < cols;j++) {
					result.data[i][j] = data[i][j] + other.data[i][j];
				}
			}
			return result;
		}
		else {
			throw invalid_argument("Matrix dimensions mismatch");
		}
	}
	Matrix operator*(const Matrix& other)const {
		if (cols == other.rows) {
			Matrix b(rows, other.cols);
			for (int i = 0;i < rows;i++) {
				for (int j = 0;j < other.cols;j++) {
					b(i, j) = 0;
					for (int k = 0; k < cols; k++) {
						b(i,j)+=(*this)(i,k)*other(k,j);
					}
				}
			}
			return b;

		}
		else {
			throw invalid_argument("Matrix dimensions mismatch");
		}
	}
	//equality check
	bool operator==(const Matrix& other) const {
		if (rows != other.rows || cols != other.cols) {
			return false;
		}
		for (int i = 0;i < rows;i++) {
			for (int j = 0;j < cols;j++) {
				if (data[i][j] != other.data[i][j]) {
					return false;
				}
			}
		}
		return true;
	}
	//friend
	friend ostream& operator<<(ostream& os, const Matrix& m);
};

ostream& operator<<(ostream& os, const Matrix& m) {
	for (int i = 0;i < m.rows;i++) {
		for (int j = 0;j < m.cols;j++) {
			os << m.data[i][j] << "   ";
		}
		os << endl;
		
	}
	return os;
}

int main() {
	try {
		Matrix example(2, 2), e(3, 2);
		example(0, 0) = 56;
		example(1, 1) = 5;
		e(0, 0) = 0;
		e(0, 1);
		cout << example;
		cout << e;
		cout << example + e << endl;
		cout << example * e << endl;

		cout << example(0, 1);
	}
	catch (const exception& ex) {
		cout << "Error: " << ex.what() << endl;
	}

}