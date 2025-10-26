#pragma once // Include guard
#include <vector>
#include <string>
#include <cstddef> // For size_t

// Forward declare Vector class if Matrix needs to know about it
// class Vector;

class Matrix {
private:
    std::vector<std::vector<double>> data; // Use std::vector internally
    size_t nRows;
    size_t nCols;

    // Helper to clear and reset dimensions
    void clearInternal();
     // Helper function to handle the actual file loading logic
    bool loadFromFileInternal(const std::string& filename);


public:
    // --- Type Alias (Optional but can be convenient) ---
    using RowType = std::vector<double>;

    // --- Constructors ---

    // Default constructor (empty matrix)
    Matrix();

    // Constructor for specific size (optional, initialized to 0.0)
    explicit Matrix(size_t rows, size_t cols);

    // Constructor that mimics createMatrixFromFile
    explicit Matrix(const std::string& filename); // Calls loadFromFileInternal

    // --- Member Functions ---

    // Public interface to load data, potentially overwriting existing data
    // Mirrors the old createMatrixFromFile functionality more directly if needed outside constructor
    bool loadFromFile(const std::string& filename);

    // Member function to print the matrix - replaces the global printMatrix
    void printMatrix() const; // Renamed from print()

    // --- Accessors (Examples - Add as needed) ---

    size_t rows() const;
    size_t cols() const;

    // Access element by index (with bounds checking)
    double at(size_t r, size_t c) const; // Read-only
    double& at(size_t r, size_t c);      // Read/write

    // Access element using operator() (common for matrices)
    double operator()(size_t r, size_t c) const; // Read-only
    double& operator()(size_t r, size_t c);      // Read/write

    // --- Modifiers (Examples - Add as needed) ---
    void resize(size_t newRows, size_t newCols);
    void clear();

    // Static Member Function (Alternative for createMatrixFromFile)
    static Matrix createMatrixFromFile(const std::string& filename);

    // --- Static Member Function (Alternative for createMatrixFromFile) ---
    // static Matrix createMatrixFromFile(const std::string& filename);

    // --- Destructor ---
    // ~Matrix(); // Usually not needed
};