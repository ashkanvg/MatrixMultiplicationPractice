#include <iostream>
#include <vector>
#include <random>
#include <iomanip>

using Matrix = std::vector<std::vector<double>>;
using namespace std;


enum class FillType{
    RANDOM_INT,     // Random integer between [low, high]
    RANDOM_FLOAT,   // Random float between [low, high]
    SEQUENTIAL,     // Sequential numbers from 0 to rows * cols - 1 : 1,2,3,...,rows * cols
    ZERO,           // All zeros
    ONES,           // All ones
    IDENTITY_LIKE  // Identity matrix like: 1 0 0 0 0 0 0 0 0 0
                   //                       0 1 0 0 0 0 0 0 0 0
                   //                       0 0 1 0 0 0 0 0 0 0
                   //                       ...
                   //                       0 0 0 0 0 0 0 0 0 1
};

void printMatrix(const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (const auto& elem : row) {
            std::cout << std::setw(4) << elem << " ";
        }
        std::cout << std::endl;
    }
}

Matrix generateRandomMatrix(int rows, int cols, 
                            FillType fillType = FillType::RANDOM_INT, 
                            double low = -5.0, double high = 5.0) {

    Matrix M (rows, std::vector<double>(cols));
    
    std::random_device rd;
    std::mt19937 gen(rd());
   
    if(fillType == FillType::RANDOM_INT) {
        std::uniform_int_distribution<int> dist((int)low, (int)high);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                M[i][j] = dist(gen);
            }
        }
    }else if(fillType == FillType::RANDOM_FLOAT) {
        std::uniform_real_distribution<double> dist(low, high);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                M[i][j] = dist(gen);
            }
        }
    }else if(fillType == FillType::SEQUENTIAL) {
        int value = 1.0;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                M[i][j] = value++;
            }
        }
    }else if(fillType == FillType::ZERO) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                M[i][j] = 0.0;
            }
        }   
    }else if(fillType == FillType::ONES) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                M[i][j] = 1.0;
            }
        }
    }else if(fillType == FillType::IDENTITY_LIKE) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                M[i][j] = (i == j) ? 1.0 : 0.0;
            }
        }
    }else{
        throw std::invalid_argument("Invalid fill type");
    }

    return M;
}

pair<Matrix, Matrix> generateRandomMatrixPair(  int m, int n, int p, 
                                                FillType TypeA = FillType::RANDOM_INT, 
                                                FillType TypeB = FillType::RANDOM_INT,
                                                double lowA = -5.0, double highA = 5.0,
                                                double lowB = -1.0, double highB = 1.0) {

    Matrix A = generateRandomMatrix(m, n, TypeA, lowA, highA);
    Matrix B = generateRandomMatrix(n, p, TypeB, lowB, highB);

    return {A, B};
}

int main() {
    auto [A, B] = generateRandomMatrixPair(10, 10, 10);
    printMatrix(A);
    cout << "--------------------------------" << endl;
    printMatrix(B);
    cout << "--------------------------------" << endl;
    return 0;
}