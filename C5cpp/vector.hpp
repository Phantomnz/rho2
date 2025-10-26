#pragma once // Include guard
#include <vector>
#include <string>
#include <cstddef> // For size_t

class Vector {
private:
    std::vector<double> data; // The underlying data storage

public:
    // --- Constructors ---

    // Default constructor (creates an empty vector)
    Vector();

    // Constructor to create a vector of a specific size (optional, initialized to 0.0)
    explicit Vector(size_t size);

    // Constructor that mimics createVectorFromFile
    explicit Vector(const std::string& filename); // Calls loadFromFile internally

    // --- Member Functions ---

    // Load data from a file - this is where the logic of createVectorFromFile goes
    // It's useful to have this separate from the constructor too.
    bool loadFromFile(const std::string& filename); // Returns true on success

    // Member function to print the vector - replaces the global printVector
    void printVector() const; // Renamed from print() to match original naming scheme

    // --- Accessors & Modifiers (Examples - Add as needed) ---

    // Get the number of elements
    size_t size() const;

    // Access element by index (with bounds checking)
    double at(size_t index) const; // Read-only access
    double& at(size_t index);      // Read/write access

    // Access element by index (without bounds checking)
    double operator[](size_t index) const;
    double& operator[](size_t index);

    // Add an element to the end
    void push_back(double value);

    // Clear the vector
    void clear();

    // Resize the vector
    void resize(size_t newSize);

    static Vector createVectorFromFile(const std::string& filename);

    // --- Static Member Function (Alternative for createVectorFromFile) ---
    // If you prefer not to use a constructor for loading:
    // static Vector createVectorFromFile(const std::string& filename);
};