// ---------------------------------
// Includes
// ---------------------------------
#include "matrix.hpp"  // The class header file

#include <iostream>    // For std::cout, std::cerr, std::endl
#include <fstream>     // For std::ifstream
#include <sstream>     // For std::stringstream
#include <string>      // For std::string, std::getline
#include <vector>      // For std::vector
#include <stdexcept>   // For std::out_of_range
#include <iomanip>     // For std::setprecision, std::fixed
#include <limits>      // For std::numeric_limits
#include <cctype>      // For std::isspace
#include <utility>     // For std::move
#include <cstdlib>     // For EXIT_FAILURE (though not ideal)


// ---------------------------------
// ---------------------------------
// PART 1: MATRIX CLASS IMPLEMENTATION
// ---------------------------------
// ---------------------------------

// ---------------------------------
// Private Helper Functions
// ---------------------------------

void Matrix::clearInternal() {
    this->data.clear();
    this->nRows = 0;
    this->nCols = 0;
}

bool Matrix::loadFromFileInternal(const std::string& filename) {
    this->clearInternal();
    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        return false;
    }

    std::vector<std::vector<double>> tempMatrix;
    std::string line;
    int lineNumber = 0;
    size_t expectedCols = 0;

    while (std::getline(inputFile, line)) {
        lineNumber++;
        std::vector<double> currentRow;
        std::stringstream ss(line);
        double value;

        while (ss >> value) {
            currentRow.push_back(value);
        }

        if (ss.fail() && !ss.eof()) {
            ss.clear();
            std::string remaining;
            std::getline(ss, remaining);
            
            bool whiteSpaceOnly = true;
            for (char c : remaining) {
                if (!std::isspace(c)) {
                    whiteSpaceOnly = false;
                    break;
                }
            }

            if (!whiteSpaceOnly) {
                std::cerr << "Error: Invalid data format on line " << lineNumber
                          << " in file: " << filename << std::endl;
                return false;
            }
        }

        if (!currentRow.empty()) {
            if (tempMatrix.empty()) {
                expectedCols = currentRow.size();
            } else if (currentRow.size() != expectedCols) {
                std::cerr << "Error: Inconsistent number of columns on line " << lineNumber
                          << ". Expected " << expectedCols << ", found " << currentRow.size()
                          << " in file: " << filename << std::endl;
                return false;
            }
            tempMatrix.push_back(std::move(currentRow));
        }
    }

    if (inputFile.bad()) {
        std::cerr << "Error: Critical error reading file: " << filename << std::endl;
        return false;
    }
    
    if (tempMatrix.empty()) {
        std::cout << "Matrix created from file (" << filename 
                  << ") is empty (0 rows, 0 cols)." << std::endl;
    } else {
        this->data = std::move(tempMatrix);
        this->nRows = this->data.size();
        this->nCols = this->data[0].size();

        std::cout << "Matrix created from file (" << filename 
                  << ") successfully (" << this->nRows << " rows, " 
                  << this->nCols << " cols)." << std::endl;
    }

    return true;
}

// ---------------------------------
// Constructors
// ---------------------------------

Matrix::Matrix() {
    this->clearInternal();
}

Matrix::Matrix(size_t rows, size_t cols) {
    this->resize(rows, cols);
}

Matrix::Matrix(const std::string& filename) {
    if (!this->loadFromFileInternal(filename)) {
        // If loading fails, state is already cleared.
    }
}

// ---------------------------------
// Public Member Functions
// ---------------------------------

bool Matrix::loadFromFile(const std::string& filename) {
    return this->loadFromFileInternal(filename);
}

void Matrix::printMatrix() const {
    if (this->nRows == 0 || this->nCols == 0) {
        std::cout << "Matrix is empty" << std::endl;
        return;
    }

    std::cout << "Matrix (" << this->nRows << " rows, " 
              << this->nCols << " cols):" << std::endl;

    std::cout << std::fixed << std::setprecision(6);

    for (size_t i = 0; i < this->nRows; ++i) {
        for (size_t j = 0; j < this->nCols; ++j) {
            std::cout << this->data[i][j] << "\t";
        }
        std::cout << std::endl;
    }
}

// ---------------------------------
// Accessors (Getters)
// ---------------------------------

size_t Matrix::rows() const {
    return this->nRows;
}

size_t Matrix::cols() const {
    return this->nCols;
}

// ---------------------------------
// Accessors (Element Access)
// ---------------------------------

double Matrix::at(size_t r, size_t c) const {
    try {
        return this->data.at(r).at(c);
    } catch (const std::out_of_range& e) {
        throw std::out_of_range("Matrix::at() access out of bounds");
    }
}

double& Matrix::at(size_t r, size_t c) {
    try {
        return this->data.at(r).at(c);
    } catch (const std::out_of_range& e) {
        throw std::out_of_range("Matrix::at() access out of bounds");
    }
}

double Matrix::operator()(size_t r, size_t c) const {
    return this->data[r][c];
}

double& Matrix::operator()(size_t r, size_t c) {
    return this->data[r][c];
}

// ---------------------------------
// Modifiers
// ---------------------------------

void Matrix::resize(size_t newRows, size_t newCols) {
    this->data = std::vector<std::vector<double>>(newRows, std::vector<double>(newCols, 0.0));
    this->nRows = newRows;
    this->nCols = newCols;
}

void Matrix::clear() {
    this->clearInternal();
}

// ---------------------------------
// Static Member Function
// ---------------------------------

Matrix Matrix::createMatrixFromFile(const std::string& filename) {
    return Matrix(filename); // Calls the file-loading constructor
}


// ---------------------------------
// ---------------------------------
// PART 2: [DEPRECATED] FREE FUNCTIONS (Wrappers for compatibility)
// ---------------------------------
// ---------------------------------

/**
 * @brief [DEPRECATED] free function to create a matrix from a file.
 * * This is kept for compatibility with main.cpp.
 * * It now calls the static Matrix class method.
 */
Matrix createMatrixFromFile(const std::string& filename) {
    // Just delegate to the static class method
    // This will print its own success/error messages.
    return Matrix::createMatrixFromFile(filename);
}

/**
 * @brief [DEPRECATED] free function to print a matrix.
 * * This is kept for compatibility with main.cpp.
 * * It now calls the .printMatrix() member function.
 *
 * @param mat A constant reference to the Matrix to print.
 */
void printMatrix(const Matrix& mat) {
    // Just delegate to the member function
    mat.printMatrix();
}
