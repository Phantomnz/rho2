#include "loggatearraysim.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <iomanip>      // For std::setw
#include <cmath>        // For pow()
#include <conio.h>      // For _kbhit() and _getch()
#include <windows.h>    // For system("cls")
#include <cctype>       // For std::isspace

// --- Constructor ---
LogicGateArray::LogicGateArray()
    : m_numInputs(0), m_numInputLines(0), m_numProductTerms(0), m_numOutputs(0) {
    // All vectors/matrices are empty by default
}

// --- File Loading ---
bool LogicGateArray::loadConfig(const std::string& configFilename) {
    std::ifstream configFile(configFilename);
    if (!configFile.is_open()) {
        std::cerr << "Error: Could not open config file: " << configFilename << std::endl;
        return false;
    }

    std::string line, section;
    bool dimensions_loaded = false;
    size_t and_row_index = 0;
    size_t or_row_index = 0;

    while (std::getline(configFile, line)) {
        // Skip empty lines or full-line comments
        if (line.empty() || line[0] == '#') continue;

        // Check for whitespace-only lines
        bool is_whitespace = true;
        for(char c : line) {
            // Use static_cast to handle char values correctly with isspace
            if(!std::isspace(static_cast<unsigned char>(c))) {
                is_whitespace = false;
                break;
            }
        }
        if (is_whitespace) continue; // Skip this line

        // Check for section headers
        if (line[0] == '[') {
            section = line;
            continue;
        }

        // Parse key-value pairs in [Dimensions]
        if (section == "[Dimensions]") {
            std::stringstream ss(line);
            std::string key, eq;
            size_t value;
            ss >> key >> eq >> value;
            if (eq != "=") continue;

            if (key == "INPUTS") m_numInputs = value;
            else if (key == "PRODUCT_TERMS") m_numProductTerms = value;
            else if (key == "OUTPUTS") m_numOutputs = value;
            
            dimensions_loaded = true;
        }
        else if (section == "[AND_ARRAY]") {
            // Check if dimensions were loaded first
            if (!dimensions_loaded || m_numInputs == 0 || m_numProductTerms == 0) {
                std::cerr << "Error: [Dimensions] must be defined before [AND_ARRAY] in config file.\n";
                return false;
            }
            
            m_numInputLines = m_numInputs * 2;
            if (m_andArray.rows() == 0) {
                m_andArray.resize(m_numProductTerms, m_numInputLines);
            }

            // --- Robust line parsing ---
            size_t commentPos = line.find('#');
            if (commentPos != std::string::npos) {
                line = line.substr(0, commentPos);
            }
            // --- End robust parsing ---

            std::stringstream ss(line);

            // --- FINAL FIX: Check if line starts with a number ---
            double firstValCheck;
            if (!(ss >> firstValCheck)) {
                // Doesn't start with a number, probably a sub-header or junk.
                // Skip this line.
                continue; 
            }
            // --- END FINAL FIX ---

            if (and_row_index >= m_numProductTerms) continue; 

            size_t col_count = 1; // We already read one value
            m_andArray(and_row_index, 0) = firstValCheck; // Store it

            double val;
            while (ss >> val) {
                if (col_count < m_numInputLines) {
                    m_andArray(and_row_index, col_count) = val;
                }
                col_count++;
            }

            if (col_count != m_numInputLines) {
                std::cerr << "Error: AND array row " << and_row_index << " has " << col_count << " cols, expected " << m_numInputLines << std::endl;
                return false;
            }
            and_row_index++;
        }
        else if (section == "[OR_ARRAY]") {
            if (!dimensions_loaded || m_numProductTerms == 0 || m_numOutputs == 0) {
                std::cerr << "Error: [Dimensions] must be defined before [OR_ARRAY] in config file.\n";
                return false;
            }

             if (m_orArray.rows() == 0) {
                m_orArray.resize(m_numProductTerms, m_numOutputs);
            }

            // --- Robust line parsing ---
            size_t commentPos = line.find('#');
            if (commentPos != std::string::npos) {
                line = line.substr(0, commentPos);
            }
            // --- End robust parsing ---

            std::stringstream ss(line);
            
            // --- FINAL FIX: Check if line starts with a number ---
            double firstValCheck;
            if (!(ss >> firstValCheck)) {
                // Doesn't start with a number, probably a sub-header or junk.
                // Skip this line.
                continue;
            }
            // --- END FINAL FIX ---

            if (or_row_index >= m_numProductTerms) continue;

            size_t col_count = 1; // We already read one value
            m_orArray(or_row_index, 0) = firstValCheck; // Store it

            double val;
            while (ss >> val) {
                if (col_count < m_numOutputs) {
                    m_orArray(or_row_index, col_count) = val;
                }
                col_count++;
            }

            if (col_count != m_numOutputs) {
                std::cerr << "Error: OR array row " << or_row_index << " has " << col_count << " cols, expected " << m_numOutputs << std::endl;
                return false;
            }
            or_row_index++;
        }
    }
    
    // --- FINAL CHECK ---
    if (m_numInputs == 0 || m_numProductTerms == 0 || m_numOutputs == 0) {
        std::cerr << "Error: Config file parsing failed. Dimensions are 0.\n";
        return false;
    }

    // --- Resize all signal vectors ---
    m_inputs.resize(m_numInputs);
    m_inputLines.resize(m_numInputLines);
    m_productTerms.resize(m_numProductTerms);
    m_outputs.resize(m_numOutputs);
    
    return true; // Success
}


// --- Simulation Logic ---

void LogicGateArray::setInputs(const Vector& inputs) {
    if (inputs.size() != m_numInputs) {
        std::cerr << "Error: Input vector size mismatch.\n";
        return;
    }
    m_inputs = inputs;

    // Run the full simulation cascade
    updateInputLines();
    updateProductTerms();
    updateOutputs();
}

void LogicGateArray::updateInputLines() {
    for (size_t i = 0; i < m_numInputs; ++i) {
        double inputVal = m_inputs[i];
        m_inputLines[i * 2]     = (inputVal == 0.0) ? 1.0 : 0.0; // Inverted (a')
        m_inputLines[i * 2 + 1] = (inputVal == 1.0) ? 1.0 : 0.0; // Non-inverted (a)
    }
}

void LogicGateArray::updateProductTerms() {
    for (size_t i = 0; i < m_numProductTerms; ++i) {
        double product_term_i = 1.0; // Start assuming TRUE

        for (size_t j = 0; j < m_numInputLines; ++j) {
            // If there's a connection at (i, j)
            if (m_andArray(i, j) == 1.0) {
                // And the corresponding input line is 0
                if (m_inputLines[j] == 0.0) {
                    // Then this AND gate is 0
                    product_term_i = 0.0;
                    break; // this AND gate is 0, no need to check other inputs
                }
            }
        }
        m_productTerms[i] = product_term_i;
    }
}

void LogicGateArray::updateOutputs() {
    for (size_t j = 0; j < m_numOutputs; ++j) {
        double output_j = 0.0; // Start assuming FALSE

        for (size_t i = 0; i < m_numProductTerms; ++i) {
            // If there's a connection from product term i to output j
            if (m_orArray(i, j) == 1.0) {
                // And that product term is 1
                if (m_productTerms[i] == 1.0) {
                    // Then this OR gate is 1
                    output_j = 1.0;
                    break; // this OR gate is 1, no need to check other terms
                }
            }
        }
        m_outputs[j] = output_j;
    }
}

Vector LogicGateArray::getOutputs() {
    return m_outputs;
}

void LogicGateArray::printTruthTable() {
    std::cout << "\n--- Truth Table ---\n";
    // Header
    std::cout << "  ";
    for (size_t i = 0; i < m_numInputs; ++i) {
        std::cout << (char)('a' + i) << " | ";
    }
    std::cout << "| ";
    for (size_t i = 0; i < m_numOutputs; ++i) {
        std::cout << (char)('x' + i) << " | ";
    }
    std::cout << "\n";
    std::cout << "---";
    for (size_t i = 0; i < m_numInputs; ++i) std::cout << "----";
    std::cout << "+-";
    for (size_t i = 0; i < m_numOutputs; ++i) std::cout << "----";
    std::cout << "\n";

    // Generate 2^n combinations
    int numCombinations = static_cast<int>(pow(2, m_numInputs));
    Vector tempInputs(m_numInputs);

    for (int i = 0; i < numCombinations; ++i) {
        std::cout << "  ";
        // Set inputs for this combination
        for (size_t j = 0; j < m_numInputs; ++j) {
            // Use bitwise logic to get j-th bit of i
            int bit = (i >> (m_numInputs - 1 - j)) & 1;
            tempInputs[j] = bit;
            std::cout << bit << " | ";
        }
        
        // Run simulation
        setInputs(tempInputs);
        
        // Print outputs
        std::cout << "| ";
        for (size_t j = 0; j < m_numOutputs; ++j) {
            std::cout << m_outputs[j] << " | ";
        }
        std::cout << "\n";
    }
}


// ----------------------------------------------------------------
// --- NEW INTERACTIVE AND VISUAL FUNCTIONS ---
// ----------------------------------------------------------------

/**
 * @brief Private helper to draw the current state of the PLA.
 * This is hard-coded to the 6x4x3 grid from example.pla.
 */
void LogicGateArray::drawVisual() const {
    
    // --- Draw Header ---
    std::cout << "         ";
    for(size_t i = 0; i < m_numInputs; ++i) {
        std::cout << (char)('a' + i) << "'  " << (char)('a' + i) << "   ";
    }
    std::cout << "\n         ";
    for (size_t j = 0; j < m_numInputLines; ++j) {
        std::cout << (m_inputLines[j] ? "1" : "0") << "   ";
    }
    std::cout << "\n         ";
    // Draw "lit" vertical input lines
    for (size_t j = 0; j < m_numInputLines; ++j) {
        std::cout << (m_inputLines[j] ? "| " : ": ") << "  ";
    }
    std::cout << "\n";

    // --- Draw AND Array & Product Terms ---
    for (size_t i = 0; i < m_numProductTerms; ++i) {
        
        // --- NEW: Draw the vertical input lines *above* the horizontal line ---
        std::cout << "         ";
        for (size_t j = 0; j < m_numInputLines; ++j) {
            std::cout << (m_inputLines[j] ? "| " : ": ") << "  ";
        }
        std::cout << "\n";
        // --- END NEW ---

        // Draw the horizontal product term line
        std::cout << "  P" << (i + 1) << ":   ";
        for (size_t j = 0; j < m_numInputLines; ++j) {
            if (m_andArray(i, j)) { // Connection exists
                // 'O' if lit, 'o' if connected but not lit
                std::cout << (m_inputLines[j] ? "O" : "o") << "---";
            } else {
                std::cout << "----"; // No connection
            }
        }
        
        // Draw AND gate and its product term line
        bool p_term_active = m_productTerms[i];
        std::cout << (p_term_active ? " [AND]--1--" : " [AND]--0--");

        // Draw horizontal connections to OR gates
        for (size_t k = 0; k < m_numOutputs; ++k) {
            if (m_orArray(i, k)) { // Connection exists
                // 'O' if lit, 'o' if connected but not lit
                std::cout << (p_term_active ? "O" : "o") << "---";
            } else {
                std::cout << "----";
            }
        }
        std::cout << "\n";
    }

    // --- Draw OR Array & Outputs ---
    // Draw "lit" vertical lines from product terms
    std::cout << "         ";
    for (size_t j = 0; j < m_numInputLines; ++j) std::cout << "    "; // Alignment
    std::cout << "          "; // Alignment
    for (size_t k = 0; k < m_numOutputs; ++k) {
        std::cout << (m_outputs[k] ? "| " : ": ") << "   ";
    }
    std::cout << "\n         ";
    for (size_t j = 0; j < m_numInputLines; ++j) std::cout << "    "; // Alignment
    std::cout << "          "; // Alignment
    for (size_t k = 0; k < m_numOutputs; ++k) {
        std::cout << "[OR]  ";
    }
    std::cout << "\n         ";
    for (size_t j = 0; j < m_numInputLines; ++j) std::cout << "    "; // Alignment
    std::cout << "          "; // Alignment
    for (size_t k = 0; k < m_numOutputs; ++k) {
        std::cout << (m_outputs[k] ? " |  " : " :  ");
    }
    std::cout << "\n  Output:  ";
    for (size_t j = 0; j < m_numInputLines; ++j) std::cout << "    "; // Alignment
    std::cout << "          "; // Alignment
    char out_name = 'x';
    for (size_t k = 0; k < m_numOutputs; ++k) {
        std::cout << " " << out_name++ << "   ";
    }
    std::cout << "\n  Value:   ";
    for (size_t j = 0; j < m_numInputLines; ++j) std::cout << "    "; // Alignment
    std::cout << "          "; // Alignment
    for (size_t k = 0; k < m_numOutputs; ++k) {
        std::cout << " " << m_outputs[k] << "   ";
    }
    std::cout << "\n\n";
}


/**
 * @brief [NEW] Runs the main interactive visual simulator loop.
 */
void LogicGateArray::runInteractive() {
    Vector currentInputs(m_numInputs);
    // Initialize to all 0s
    for (size_t i = 0; i < m_numInputs; ++i) {
        currentInputs[i] = 0.0;
    }

    bool keepRunning = true;
    while (keepRunning) {
        // 1. Run the simulation logic
        setInputs(currentInputs); // This updates all internal member variables

        // 2. Draw the visual grid
        system("cls"); // Clear screen (Windows only)
        std::cout << "--- Interactive Logic Gate Array ---\n\n";
        
        // --- DYNAMICALLY PRINT INPUTS ---
        std::cout << "  Inputs: (";
        for (size_t i = 0; i < m_numInputs; ++i) {
            std::cout << (char)('A' + i) << (i == m_numInputs - 1 ? "" : ", ");
        }
        std::cout << ") = (";
        for (size_t i = 0; i < m_numInputs; ++i) {
            std::cout << currentInputs[i] << (i == m_numInputs - 1 ? "" : ", ");
        }
        std::cout << ")\n\n";
        // --- END DYNAMIC PRINT ---

        drawVisual(); // Call the private draw function

        // 3. Print Instructions
        std::cout << "--- Toggle inputs: ";
        for (size_t i = 0; i < m_numInputs; ++i) {
            std::cout << "'" << (char)('1' + i) << "'=" << (char)('A' + i) << " | ";
        }
        std::cout << "Return to Menu: 'm' ---\n";

        // 4. Handle Input (wait for a keypress)
        char key = _getch();
        
        if (key == 'm' || key == 'M') {
             keepRunning = false; // Exit loop, will return to main menu
        } else {
            // Check if the key is a number between '1' and the max input num
            // Use static_cast for the comparison to avoid signed/unsigned warning
            size_t input_index = static_cast<size_t>(key - '1'); // '1' -> 0, '2' -> 1, '3' -> 2
            
            if (input_index < m_numInputs) { // This check is now safe
                // Toggle the correct input
                currentInputs[input_index] = (currentInputs[input_index] == 0.0) ? 1.0 : 0.0;
            }
        }
        // Do nothing on other key presses, just loop and redraw
    }
}

