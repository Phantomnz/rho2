// ---------------------------------
// Includes
// ---------------------------------
#include "vector.hpp"  // The class header file

#include <iostream>    // For std::cout, std::cerr, std::endl
#include <fstream>     // For std::ifstream
#include <string>      // For std::string
#include <vector>      // For std::vector
#include <stdexcept>   // For std::out_of_range (used by .at())
#include <iomanip>     // For std::setprecision, std::fixed

// ---------------------------------
// ---------------------------------
// PART 1: VECTOR CLASS IMPLEMENTATION
// ---------------------------------
// ---------------------------------

// ---------------------------------
// Constructors
// ---------------------------------

/**
 * @brief Default constructor. Creates an empty vector.
 */
Vector::Vector() {
    // The default constructor of std::vector<double> data
    // is called automatically, creating an empty vector.
}

/**
 * @brief Constructor for a specific size, initialized to 0.0.
 * @param size Number of elements.
 */
Vector::Vector(size_t size) {
    // Use the std::vector constructor that takes a size and a default value
    this->data = std::vector<double>(size, 0.0);
}

/**
 * @brief Constructor that loads data from a file.
 * * Creates an empty vector if loading fails.
 *
 * @param filename The path to the file to read.
 */
Vector::Vector(const std::string& filename) {
    // Delegate the work to the loadFromFile member function
    if (!this->loadFromFile(filename)) {
        // If loading fails, loadFromFile already cleared the data,
        // so we are left with a valid, empty vector.
    }
}

// ---------------------------------
// Public Member Functions
// ---------------------------------

/**
 * @brief Loads data from a file, overwriting any existing data.
 * * This adapts the logic from your original createVectorFromFile.
 *
 * @param filename The path to the file to read.
 * @return true if loading was successful, false otherwise.
 */
bool Vector::loadFromFile(const std::string& filename) {
    // 1. Start by clearing any existing data
    this->data.clear();

    std::ifstream inputFile(filename);

    // 2. Check if the file opened successfully
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        return false; // Return failure
    }

    // 3. Read values directly into the internal data vector
    double value;
    while (inputFile >> value) {
        this->data.push_back(value);
    }

    // 4. Check for errors after the loop
    if (inputFile.bad()) {
        std::cerr << "Error: Critical error reading file: " << filename << std::endl;
        this->data.clear(); // Clear partial data on error
        return false; // Return failure
    } else if (!inputFile.eof()) {
        // This means the loop stopped, but not at the end-of-file.
        // This happens on "Invalid data format" (e.g., text in the file).
        std::cerr << "Error: Invalid data format in file: " << filename << std::endl;
        this->data.clear(); // Clear partial data on error
        return false; // Return failure
    }

    // 5. Success!
    // (inputFile closes automatically here due to RAII)
    std::cout << "Vector created from file (" << filename 
              << ") successfully. Size: " << this->data.size() << std::endl;
    return true; // Return success
}

/**
 * @brief Member function to print the vector to the console.
 */
void Vector::printVector() const {
    if (this->data.empty()) {
        std::cout << "Vector is empty" << std::endl;
        return;
    }

    std::cout << "Vector (Size: " << this->data.size() << "):" << std::endl;
    std::cout << std::fixed << std::setprecision(6); // For consistent output

    for (double element : this->data) {
        std::cout << element << " ";
    }
    std::cout << std::endl;
}

// ---------------------------------
// Accessors & Modifiers
// ---------------------------------

/**
 * @brief Get the number of elements.
 * @return Number of elements (size_t).
 */
size_t Vector::size() const {
    return this->data.size();
}

/**
 * @brief Access element with bounds checking (read-only).
 * @param index Element index.
 * @return const double value at index.
 * @throws std::out_of_range if index is out of bounds.
 */
double Vector::at(size_t index) const {
    // Delegate to std::vector::at, which provides bounds checking
    return this->data.at(index);
}

/**
 * @brief Access element with bounds checking (read/write).
 * @param index Element index.
 * @return double& reference to the value at index.
 * @throws std::out_of_range if index is out of bounds.
 */
double& Vector::at(size_t index) {
    // Delegate to std::vector::at, which provides bounds checking
    return this->data.at(index);
}

/**
 * @brief Access element using operator[] (no bounds checking, read-only).
 * @param index Element index.
 * @return const double value at index.
 */
double Vector::operator[](size_t index) const {
    // Delegate to std::vector::operator[]
    return this->data[index];
}

/**
 * @brief Access element using operator[] (no bounds checking, read/write).
 * @param index Element index.
 * @return double& reference to the value at index.
 */
double& Vector::operator[](size_t index) {
    // Delegate to std::vector::operator[]
    return this->data[index];
}

/**
 * @brief Add an element to the end of the vector.
 * @param value The double value to add.
 */
void Vector::push_back(double value) {
    this->data.push_back(value);
}

/**
 * @brief Clear the vector, setting its size to 0.
 */
void Vector::clear() {
    this->data.clear();
}

/**
 * @brief Resize the vector. New elements are initialized to 0.0.
 * @param newSize The new size of the vector.
 */
void Vector::resize(size_t newSize) {
    // std::vector::resize will fill with default-constructed doubles (0.0)
    this->data.resize(newSize, 0.0);
}

// ---------------------------------
// Static Member Function
// ---------------------------------

/**
 * @brief Static factory method to create a Vector from a file.
 * @param filename The path to the file to read.
 * @return A new Vector object.
 */
Vector Vector::createVectorFromFile(const std::string& filename) {
    // We can simply call the file constructor
    return Vector(filename);
}


// ---------------------------------
// ---------------------------------
// PART 2: [DEPRECATED] FREE FUNCTIONS (Wrappers for compatibility)
// ---------------------------------
// ---------------------------------

/**
 * @brief [DEPRECATED] free function to create a vector from a file.
 * * This is kept for compatibility with main.cpp.
 * * It now calls the static Vector class method.
 */
Vector createVectorFromFile(const std::string& filename) {
    // Just delegate to the static class method
    return Vector::createVectorFromFile(filename);
}

/**
 * @brief [DEPRECATED] free function to print a vector.
 * * This is kept for compatibility with main.cpp.
 * * It now calls the .printVector() member function.
 *
 * @param vec A constant reference to the Vector to print.
 */
void printVector(const Vector& vec) {
    // Just delegate to the member function
    vec.printVector();
}