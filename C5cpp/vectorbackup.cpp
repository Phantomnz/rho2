#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib> // For EXIT_FAILURE

using namespace std;

vector<double> createVectorFromFile(const string& filename) {
    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        cerr << "Could not open file: " << filename << endl;
        exit(EXIT_FAILURE); // Or throw an exception
    }

    vector<double> vec;
    double value;
    // Read values directly into the vector
    while (inputFile >> value) {
        vec.push_back(value);
    }

    if (inputFile.bad()) {
         std::cerr << "Error reading file: " << filename << std::endl;
         // Handle error, maybe clear vector or exit
    } else if (!inputFile.eof()) {
         std::cerr << "Invalid data format in file: " << filename << std::endl;
         // Handle error
    }


    // inputFile closes automatically when it goes out of scope (RAII)
    return vec;
}

void printVector(const std::vector<double>& vec) {
    cout << "Vector Printed:\n";
    // Range-based for loop
    for (double element : vec) {
        cout << element << " ";
    }
    cout << endl;
}



int main() {
    vector myVector = createVectorFromFile("example1.vec");
    printVector(myVector);
    return 0;
}