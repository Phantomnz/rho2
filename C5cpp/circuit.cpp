#include "circuit.hpp" // Should include matrix.hpp and vector.hpp
#include "matrix.hpp"
#include "vector.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>      // Often needed by included headers
#include <string>
#include <stdexcept>
#include <cmath>       // For std::fabs
#include <iomanip>     // For std::fixed, std::setprecision
#include <algorithm>   // For std::max
#include <cctype>      // For toupper

// --- Circuit Class Member Function Implementations ---

// Private helper to load circuit from file
void Circuit::loadFromFile(const std::string& filename) {
    std::ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        throw std::runtime_error("Could not open file: " + filename);
    }

    components.clear(); // Use std::vector's clear
    numNodes = 0;
    numVoltageSources = 0;
    int maxNode = -1;

    std::string line;
    int lineNum = 0;
    while (std::getline(inputFile, line)) {
        lineNum++;
        if (line.empty() || line[0] == '*' || line[0] == '#') {
            continue;
        }

        std::stringstream ss(line);
        Component comp;
        char typeChar = '\0'; // Initialize to null character
        int n1_read = -1, n2_read = -1; // Initialize to invalid node numbers

        // Try reading - handle potential short lines or missing values gracefully
        if (!(ss >> typeChar >> comp.name >> n1_read >> n2_read >> comp.value)) {
            // Check if it failed immediately or after reading some parts
             if(typeChar == '\0') continue; // Likely just an empty/whitespace line parsed incorrectly
            std::cerr << "Warning: Skipping potentially malformed line " << lineNum << ": \"" << line << "\"" << std::endl;
            continue;
        }

        // Check node validity (non-negative)
        if (n1_read < 0 || n2_read < 0) {
            std::cerr << "Warning: Invalid negative node number on line " << lineNum << ". Skipping component " << comp.name << std::endl;
            continue;
        }
        comp.n1 = n1_read;
        comp.n2 = n2_read;

        bool componentValid = true;
        switch (toupper(typeChar)) {
            case 'V':
                comp.type = ComponentType::VOLTAGE;
                numVoltageSources++;
                break;
            case 'R':
                comp.type = ComponentType::RESISTOR;
                 if (comp.value <= 1e-12) { // Use tolerance for resistance check
                      std::cerr << "Warning: Non-positive or zero resistance on line " << lineNum << ". Skipping component " << comp.name << std::endl;
                      componentValid = false;
                 }
                break;
            case 'I':
                comp.type = ComponentType::CURRENT;
                break;
            default:
                comp.type = ComponentType::UNKNOWN;
                std::cerr << "Warning: Unknown component type '" << typeChar << "' on line " << lineNum << ". Skipping." << std::endl;
                componentValid = false;
        }

        if (componentValid) {
            components.push_back(comp);
            maxNode = std::max({maxNode, comp.n1, comp.n2});
        }

    } // End while getline

    if (inputFile.bad()){
         std::cerr << "Error: IO error while reading file: " << filename << std::endl;
         throw std::runtime_error("IO error reading file: " + filename);
    }

    if (maxNode < 0 && components.empty()) {
         throw std::runtime_error("Circuit file is empty or contains no valid components/nodes.");
    } else if (maxNode < 0) { // Components exist but maybe only connected to ground?
        numNodes = 0; // Only ground
    }
    else {
        numNodes = maxNode + 1; // Number includes node 0 up to maxNode
    }

     analyzed = false;
     solutionX.clear(); // Use Vector's clear method
}

// Constructor implementation
Circuit::Circuit(const std::string& filename) {
    // Initialize members before potentially throwing
    numNodes = 0;
    numVoltageSources = 0;
    analyzed = false;
    // Call loadFromFile which might throw
    loadFromFile(filename);
}

// Perform Modified Nodal Analysis
void Circuit::analyzeCircuit() {
    // Check if there's anything to analyze
    // Need at least one node beyond ground OR a voltage source for a solvable system
    if (numNodes <= 1 && numVoltageSources == 0) {
         std::cout << "Circuit analysis skipped: No nodes beyond ground and no voltage sources." << std::endl;
         analyzed = false;
         solutionX.clear();
         return;
    }

    int m = numNodes + numVoltageSources; // Size of the MNA system

    // Correctly initialize Matrix and Vector using constructors
    // Assumes Matrix(rows, cols) initializes to 0.0
    // Assumes Vector(size) initializes to 0.0
    Matrix A(m, m);
    Vector Z(m);

    int currentVoltageSourceIndex = 0; // Index offset for VSource equations

    // Build MNA equations
    for (const auto& comp : components) {
        int n1 = comp.n1;
        int n2 = comp.n2;

        try { // Add try block for safe access using .at()
            switch (comp.type) {
                case ComponentType::RESISTOR: {
                    double conductance = 1.0 / comp.value; // Value already checked > 0
                    if (n1 != 0) A.at(n1, n1) += conductance;
                    if (n2 != 0) A.at(n2, n2) += conductance;
                    if (n1 != 0 && n2 != 0) {
                        A.at(n1, n2) -= conductance;
                        A.at(n2, n1) -= conductance;
                    }
                    break;
                }

                case ComponentType::VOLTAGE: {
                    int vSourceEqIndex = numNodes + currentVoltageSourceIndex;
                    if (n1 != 0) {
                        A.at(n1, vSourceEqIndex) += 1.0; // B matrix part
                        A.at(vSourceEqIndex, n1) += 1.0; // C matrix part
                    }
                    if (n2 != 0) {
                        A.at(n2, vSourceEqIndex) -= 1.0; // B matrix part
                        A.at(vSourceEqIndex, n2) -= 1.0; // C matrix part
                    }
                    Z.at(vSourceEqIndex) += comp.value; // Voltage value in Z
                    currentVoltageSourceIndex++;
                    break;
                }

                case ComponentType::CURRENT: {
                    double current = comp.value;
                    if (n1 != 0) Z.at(n1) -= current; // Current flows OUT of n1
                    if (n2 != 0) Z.at(n2) += current; // Current flows INTO n2
                    break;
                }

                case ComponentType::UNKNOWN:
                     // Should have been skipped during load, but ignore here too.
                     break;
            } // End switch
        } catch (const std::out_of_range& oor) {
            // Catch access errors if node numbers are unexpectedly large
            std::cerr << "Error: Node index out of range while processing component " << comp.name
                      << ". Max node expected: " << numNodes -1 << ", Indices used: " << n1 << ", " << n2 << std::endl;
             throw std::runtime_error("Node index out of bounds during MNA setup.");
        }
    } // End for components

    // Apply Ground Node Constraint (Node 0) ONLY if node 0 exists (numNodes > 0)
    if (numNodes > 0) {
         try {
             // Clear Row 0 and Col 0 (except A[0][0])
             for(int i = 0; i < m; ++i) {
                 A.at(0, i) = 0.0; // Clear row 0
                 A.at(i, 0) = 0.0; // Clear col 0
             }
             A.at(0, 0) = 1.0; // Set A[0][0] = 1 for V[0] = 0 equation
             Z.at(0) = 0.0;    // Set Z[0] = 0
         } catch (const std::out_of_range& oor) {
              std::cerr << "Error: Out of range access while applying ground constraint." << std::endl;
              throw; // Rethrow
         }
    }


    // Solve the linear system AX = Z
    try {
        solutionX = solveLinearSystem(A, Z);
        analyzed = true;
    } catch (const std::exception& e) { // Catch potential exceptions (singular matrix etc.)
        std::cerr << "Error solving linear system: " << e.what() << std::endl;
        analyzed = false;
        solutionX.clear();
        // Optionally re-throw or handle differently
        throw; // Re-throwing allows main to catch it
    }
}

// Print the results
void Circuit::displayResults() const {
    if (!analyzed) {
        std::cout << "\nCircuit analysis has not been run or failed." << std::endl;
        return;
    }

    std::cout << "\n--- Analysis Results ---" << std::endl;
    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Node Voltages:" << std::endl;
    if (numNodes == 0) {
        std::cout << "  Only ground node exists (0 V)." << std::endl;
    }
    // Print voltages for nodes 0 to numNodes-1
    for (int i = 0; i < numNodes; ++i) {
        try {
            std::cout << "  Node " << i << ": " << solutionX.at(i) << " V" << std::endl;
        } catch (const std::out_of_range& oor) {
             std::cerr << "Error accessing solution vector for node " << i << std::endl;
        }
    }

    std::cout << "\nVoltage Source Currents:" << std::endl;
    if (numVoltageSources == 0) {
        std::cout << "  No voltage sources in the circuit." << std::endl;
    }
    int vSourceCount = 0;
    for (const auto& comp : components) {
        if (comp.type == ComponentType::VOLTAGE) {
            int solutionIndex = numNodes + vSourceCount;
             try {
                 std::cout << "  Current through " << comp.name << " ("
                           << comp.n1 << "->" << comp.n2 << "): "
                           << solutionX.at(solutionIndex) << " A" << std::endl;
             } catch (const std::out_of_range& oor) {
                  std::cerr << "Error accessing solution vector for VSource " << comp.name << std::endl;
             }
            vSourceCount++;
        }
    }
    std::cout << "------------------------" << std::endl;
}

// --- Gaussian Elimination Solver Implementation ---
Vector solveLinearSystem(Matrix& A, Vector& b) {
    size_t n = b.size();
    if (A.rows() != n || A.cols() != n) {
        throw std::invalid_argument("Matrix A dimensions must match vector b size for solveLinearSystem.");
    }
    if (n == 0) {
        return Vector();
    }

    // --- Forward elimination ---
    for (size_t i = 0; i < n; ++i) {
        size_t pivot = i;
        for (size_t k = i + 1; k < n; ++k) {
            if (std::fabs(A.at(k, i)) > std::fabs(A.at(pivot, i))) {
                pivot = k;
            }
        }

        if (pivot != i) {
            // Manual swap using .at()
            for (size_t col = 0; col < n; ++col) {
                double tempA = A.at(i, col);
                A.at(i, col) = A.at(pivot, col);
                A.at(pivot, col) = tempA;
            }
            double tempB = b.at(i);
            b.at(i) = b.at(pivot);
            b.at(pivot) = tempB;
        }

        if (std::fabs(A.at(i, i)) < 1e-12) {
            throw std::runtime_error("Matrix is singular or near-singular during elimination.");
        }

        for (size_t j = i + 1; j < n; ++j) {
            double mult = A.at(j, i) / A.at(i, i);
            // Optimization: If mult is very close to zero, skip the row operation
             if (std::fabs(mult) < 1e-15) continue; // Skip if multiplier is negligible
            for (size_t k = i; k < n; ++k) { // Start from column i
                A.at(j, k) -= mult * A.at(i, k);
            }
            b.at(j) -= mult * b.at(i);
        }
    } // End forward elimination

    // --- Back substitution ---
    Vector x(n);
    for (int i = n - 1; i >= 0; --i) {
        double sum = 0.0;
        for (size_t j = i + 1; j < n; ++j) {
            sum += A.at(i, j) * x.at(j);
        }
        if (std::fabs(A.at(i, i)) < 1e-12) {
             throw std::runtime_error("Zero pivot encountered during back substitution (Singular Matrix).");
        }
        x.at(i) = (b.at(i) - sum) / A.at(i, i);
    } // End back substitution

    return x;
}