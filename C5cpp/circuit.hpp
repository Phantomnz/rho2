#ifndef CIRCUIT_HPP
#define CIRCUIT_HPP

#include <vector>
#include <string>
#include <stdexcept> // For exceptions
#include "matrix.hpp" // Assuming matrix.hpp defines 'Matrix' and 'Vector' types
#include "vector.hpp" // (or define Vector = std::vector<double> here)

// Enum for better type safety
enum class ComponentType {
    VOLTAGE,
    RESISTOR,
    CURRENT,
    UNKNOWN // Default/Error state
};

// Structure to hold component data
struct Component {
    std::string name;
    ComponentType type = ComponentType::UNKNOWN;
    int n1 = -1; // Node 1 (use -1 to indicate unset)
    int n2 = -1; // Node 2
    double value = 0.0;
};

// Class to represent and analyze the circuit
class Circuit {
private:
    std::vector<Component> components;
    int numNodes = 0;           // Highest node number + 1
    int numVoltageSources = 0;  // Count of voltage sources (for MNA matrix size)
    Vector solutionX;           // Store the results (node voltages and VSource currents)
    bool analyzed = false;      // Flag to check if analysis has been run

    // Private helper to load from file (called by constructor)
    void loadFromFile(const std::string& filename);

public:
    // Constructor: Creates a Circuit object by reading from a file
    explicit Circuit(const std::string& filename);

    // Perform Modified Nodal Analysis
    void analyzeCircuit();

    // Print the results of the analysis
    void displayResults() const; // const because it doesn't change the circuit state

    // --- Optional Getters ---
    int getNodeCount() const { return numNodes; }
    int getComponentCount() const { return components.size(); }
    int getVoltageSourceCount() const { return numVoltageSources; }
    const std::vector<Component>& getComponents() const { return components; }

};

// --- Standalone Solver Function Declaration ---
// Solves AX = Z for X using Gaussian elimination.
// NOTE: This function MODIFIES A and Z (pass by reference).
Vector solveLinearSystem(Matrix& A, Vector& Z);


#endif // CIRCUIT_HPP