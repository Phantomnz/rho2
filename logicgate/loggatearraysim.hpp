/**
 * @file loggatearraysim.hpp
 * @brief Header for the LogicGateArray (PLA) simulator class.
 */

#pragma once // Include guard

#include <string>
#include "../C5cpp/matrix.hpp" // Use relative path to C5cpp
#include "../C5cpp/vector.hpp" // Use relative path to C5cpp

/**
 * @class LogicGateArray
 * @brief Simulates a two-level AND-OR Programmable Logic Array (PLA).
 *
 * This class loads a configuration file defining the connections for
 * an AND array and an OR array. It can then take inputs, simulate
 * the logic, and produce the final outputs.
 */
class LogicGateArray {
private:
    // --- Configuration Matrices ---
    Matrix m_andArray; // Maps Inputs (a', a, b', b, ...) to Product Terms
    Matrix m_orArray;  // Maps Product Terms to Outputs (x, y, z, ...)

    // --- Dimensions ---
    size_t m_numInputs;        // Number of inputs (e.g., 3 for a, b, c)
    size_t m_numInputLines;    // Number of input lines (e.g., 6 for a', a, ...)
    size_t m_numProductTerms;  // Number of AND gates (e.g., 4)
    size_t m_numOutputs;       // Number of OR gates / final outputs (e.g., 3)

    // --- Signal Vectors (The "live wires") ---
    Vector m_inputs;         // Stores current inputs (a, b, c)
    Vector m_inputLines;     // Stores (a', a, b', b, c', c)
    Vector m_productTerms;   // Stores the output of each AND gate
    Vector m_outputs;        // Stores final outputs (x, y, z)

    // --- Private Helper Methods ---

    /**
     * @brief Updates the 6-element m_inputLines vector
     * based on the 3-element m_inputs vector.
     */
    void updateInputLines();

    /**
     * @brief Calculates the output of the AND array (m_productTerms)
     * based on m_inputLines and m_andArray.
     */
    void updateProductTerms();

    /**
     * @brief Calculates the final output (m_outputs)
     * based on m_productTerms and m_orArray.
     */
    void updateOutputs();

    /**
     * @brief The new private function to draw the visual grid.
     * This function is const because runInteractive() will update
     * the state, and this will just read that state to draw.
     */
    void drawVisual() const;


public:
    /**
     * @brief Default constructor.
     */
    LogicGateArray();

    /**
     * @brief Loads a PLA configuration from a specified text file.
     * @param configFilename The path to the configuration file.
     * @return true if loading was successful, false otherwise.
     */
    bool loadConfig(const std::string& configFilename);

    /**
     * @brief Sets the primary inputs (a, b, c).
     * This runs the full simulation (input lines -> product terms -> outputs).
     * @param inputs A Vector containing the input values (1.0 or 0.0).
     */
    void setInputs(const Vector& inputs);

    /**
     * @brief Gets the final calculated outputs.
     * @return A Vector containing the final output values (x, y, z...).
     */
    Vector getOutputs();

    /**
     * @brief Prints the entire truth table for the loaded logic.
     */
    void printTruthTable();
    
    /**
     * @brief [NEW] Runs the main interactive visual simulator loop.
     * This will take over the console, draw the grid, and handle
     * key presses ('a', 'b', 'c', 'm') in real-time.
     */
    void runInteractive();

    // --- Getters for dimensions ---
    // These are already defined inline in your header
    size_t getNumInputs() const { return m_numInputs; }
    size_t getNumProductTerms() const { return m_numProductTerms; }
    size_t getNumOutputs() const { return m_numOutputs; }
};
