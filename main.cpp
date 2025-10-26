#include <iostream>
#include <string>
#include <stdexcept>      // For std::exception
#include <limits>         // For std::numeric_limits
#include <vector>         // For Fourier sim
#include <iomanip>        // For Fourier sim
#include <thread>         // For Fourier sim (if not using Windows.h)
#include <chrono>         // For Fourier sim (if not using Windows.h)
#include <cmath>          // For Fourier sim
#include <algorithm>      // For Fourier sim
#include <sstream>        // For Logic Gate sim
#include <conio.h>        // For Fourier sim _kbhit()
#include <windows.h>      // For Fourier sim Sleep()
#include <fstream>        // <-- NEW: For reading the .cir file
#include <cctype>         // <-- NEW: For std::toupper

// --- Project Headers ---
// We assume these are findable via the include paths (-I)
#include "circuit.hpp"
#include "matrix.hpp"
#include "vector.hpp"
#include "logicgate/loggatearraysim.hpp"
// Note: fouriersim.cpp logic is all in this file

// ------------------------------------------------------------------
// --- START: FOURIER SIMULATOR (Copied from fouriersim.cpp) ---
// ------------------------------------------------------------------
// We must put the class definition here since it was in fouriersim.cpp
class wavePlotter {
// ... (wavePlotter class code is unchanged, so it's hidden for brevity) ...
private:
    const double pi;
    double frequency;
    int plotWidth;
    double plotScale;
    double a0;
    std::vector<double> a_coeffs;
    std::vector<double> b_coeffs;
    double currentX;

    double calculateY(double x) const {
        double y_sum = a0 / 2.0;
        double base_theta_rad = (x * frequency * pi) / 180.0;
        size_t num_harmonics = std::min(a_coeffs.size(), b_coeffs.size());

        for (size_t i = 0; i < num_harmonics; ++i) {
            double n = static_cast<double>(i + 1);
            double an = a_coeffs[i];
            double bn = b_coeffs[i];
            y_sum += (an * cos(n * base_theta_rad)) + (bn * sin(n * base_theta_rad));
        }
        return y_sum;
    }

    void plotValue(double value) const {
        double normalized_value = value / plotScale;
        if (normalized_value > 1.0)  normalized_value = 1.0;
        if (normalized_value < -1.0) normalized_value = -1.0; 

        int position = static_cast<int>((normalized_value + 1.0) * (plotWidth - 1.0) / 2.0);
        int center = (plotWidth - 1) / 2;

        for (int i = 0; i < plotWidth; ++i) {
            if (i == position) std::cout << "*";
            else if (i == center) std::cout << "|";
            else std::cout << " ";
        }
    }

public:
    explicit wavePlotter(double freq, int width, double scale, double dc_offset,
                         const std::vector<double>& a, const std::vector<double>& b)
        : pi(3.14159265358979323846),
          frequency(freq),
          plotWidth(width),
          plotScale(scale > 0.0 ? scale : 1.0),
          a0(dc_offset),
          a_coeffs(a),
          b_coeffs(b),
          currentX(0.0) {}

    void printValues() const {
        double currentY = getCurrentY();
        std::cout << "X = " << std::fixed << std::setprecision(2) << currentX;
        std::cout << std::setw(10) << " Y = " << std::fixed << std::setprecision(6) << currentY << " ";
    }

    void run() {
        bool keepRunning = true;
        while (keepRunning) {
            printValues();
            plotValue(getCurrentY());
            std::cout << std::endl;
            currentX += 1.0;
            Sleep(50); // Windows-native sleep
            if (_kbhit()) {
                char key = _getch();
                if (key == 'x' || key == 'q') {
                    keepRunning = false;
                }
            }
        }
    }

    double getCurrentX() const { return currentX; }
    double getCurrentY() const { return calculateY(currentX); }
};
// ----------------------------------------------------------------
// --- END: FOURIER SIMULATOR ---
// ----------------------------------------------------------------


// ----------------------------------------------------------------
// --- NEW HELPER FUNCTION for CircuitSim ---
// ----------------------------------------------------------------
/**
 * @brief Opens a .cir file, parses it, and prints a human-readable summary.
 * @param filename The path to the .cir file to read.
 */
void printCircuitSummary(const std::string& filename) {
    std::cout << "\n--- Circuit File Summary ---\n";
    std::ifstream summaryFile(filename);

    if (!summaryFile.is_open()) {
        std::cerr << "  Error: Could not open file '" << filename << "' to read summary.\n";
        std::cout << "--- End of Summary ---\n\n";
        return; // Exit the function
    }

    std::string line;
    int lineNum = 1;
    bool hasComponents = false;

    // Set up formatting for numbers
    std::cout << std::fixed << std::setprecision(2);

    while (std::getline(summaryFile, line)) {
        // Skip empty lines
        if (line.empty()) continue;
        
        // Skip SPICE comment lines (which start with '*')
        if (line[0] == '*') continue; 

        std::stringstream ss(line);
        std::string componentName;
        std::string node1, node2;
        double value;

        // Try to parse the line
        ss >> componentName >> node1 >> node2 >> value;

        if (ss.fail()) {
            // Check if it's just a malformed line or end of useful data
            if (!componentName.empty()) {
                std::cout << "  Line " << lineNum << ": Malformed component (skipping summary).\n";
            }
        } else {
            hasComponents = true;
            char type = std::toupper(componentName[0]); // Get 'R', 'V', 'I'

            std::cout << "  - " << std::setw(4) << std::left << componentName << ": ";

            if (type == 'R') {
                std::cout << "Resistor,         " << std::setw(10) << std::right << value << " Ohms, ";
            } else if (type == 'V') {
                std::cout << "Voltage Source,    " << std::setw(10) << std::right << value << " Volts, ";
            } else if (type == 'I') {
                std::cout << "Current Source,   " << std::setw(10) << std::right << value << " Amps,  ";
            } else {
                std::cout << "Unknown Component, " << std::setw(10) << std::right << value << ",       ";
            }
            std::cout << "connected between Node " << node1 << " and Node " << node2 << ".\n";
        }
        lineNum++;
    }

    if (!hasComponents) {
        std::cout << "  File appears to be empty or contains no valid components.\n";
    }

    summaryFile.close();
    
    // Reset formatting for the rest of the app
    std::cout << std::defaultfloat << std::setprecision(6); 
    std::cout << "--- End of Summary ---\n\n";
}


// ----------------------------------------------------------------
// --- Main Application Menu ---
// ----------------------------------------------------------------
int main() {
    
    while (true) {
        std::cout << "\n--- Main Application Menu ---\n\n";
        std::cout << "  1. Load Resistor Simulator (CircuitSim)\n";
        std::cout << "  2. Load Fourier Simulator (FourierSim)\n";
        std::cout << "  3. Load Logic Gate Simulator (LogicGateSim)\n";
        std::cout << "  4. Exit\n\n";
        std::cout << "Enter choice (1-4): ";

        int choice;
        std::cin >> choice;

        // Input validation
        if (std::cin.fail() || choice < 1 || choice > 4) {
            std::cout << "\nInvalid input. Please enter a number between 1 and 4.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        // Clear the newline character from the input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


        switch (choice) {
            case 1: {
                // --- Logic from circuitsim.cpp ---
                std::cout << "\n--- Circuit Simulator ---\n";
                std::cout << "Enter path to .cir file (e.g., C5cpp/example1.cir): ";
                std::string filename;
                std::getline(std::cin, filename); // Use getline to allow spaces in path

                if (filename.empty()) {
                    std::cerr << "No filename provided. Returning to menu.\n";
                    break; // break from case, back to menu
                }

                // --- !! NEW FEATURE !! ---
                // Print the digestible summary before running the analysis
                printCircuitSummary(filename);
                // --- !! END NEW FEATURE !! ---


                try {
                    // 1. Create a Circuit Object. Constructor handles file loading.
                    Circuit circuitInstance(filename);

                    // 2. Tell the object to analyze itself.
                    // std::cout << "--- Analysis Results ---\n"; // <-- REDUNDANT LINE REMOVED
                    circuitInstance.analyzeCircuit();

                    // 3. Tell the object to display its results.
                    circuitInstance.displayResults();

                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << std::endl;
                    std::cerr << "Returning to menu.\n";
                }
                std::cout << "\nPress Enter to return to menu...";
                std::cin.get(); // Wait for user
                break;
            }

            case 2: {
                // --- Logic from fouriersim.cpp ---
                std::cout << "\n--- Fourier Series Simulator ---\n";
                std::cout << "f(t) = a0/2 + SUM[ an*cos(n*w*t) + bn*sin(n*w*t) ]\n";

                int num_harmonics = 0;
                std::cout << "\nEnter number of harmonics (e.g., 3 for 6 coefficients): ";
                std::cin >> num_harmonics;

                if (num_harmonics < 0) num_harmonics = 0;
                if (num_harmonics > 10) {
                    std::cout << "Clamping to 10 harmonics.\n";
                    num_harmonics = 10;
                }

                double a0 = 0.0;
                std::cout << "Enter DC offset (a0): ";
                std::cin >> a0;

                std::vector<double> a_coeffs;
                std::vector<double> b_coeffs;

                for (int n = 1; n <= num_harmonics; ++n) {
                    double a_val, b_val;
                    std::cout << "Enter cos coefficient (a" << n << "): ";
                    std::cin >> a_val;
                    std::cout << "Enter sin coefficient (b" << n << "): ";
                    std::cin >> b_val;
                    a_coeffs.push_back(a_val);
                    b_coeffs.push_back(b_val);
                }

                double y_scale = 1.0;
                std::cout << "Enter Y-axis max (e.g., 5.0 to plot from -5.0 to +5.0): ";
                std::cin >> y_scale;
                if (y_scale <= 0.0) y_scale = 1.0;

                std::cout << "\nStarting plotter... (Press 'x' or 'q' to stop)\n";

                wavePlotter plotter(2.0, 80, y_scale, a0, a_coeffs, b_coeffs);
                plotter.run(); // This loop will run until the user presses 'x' or 'q'
                
                std::cout << "\n\nPlotter stopped. Returning to menu." << std::endl;
                break;
            }

            case 3: {
                // --- Logic from logicgate/logicmain.cpp ---
                std::cout << "\n--- Logic Gate Simulator ---\n";
                LogicGateArray pla;
                // Path is relative to where rhosim.exe is run (RHO2 root)
                std::string configPath = "C5cpp/example.pla"; 
                
                // 1. Load the config file
                if (!pla.loadConfig(configPath)) {
                    std::cerr << "Main: Failed to load PLA configuration from: " 
                              << configPath << ". Returning to menu." << std::endl;
                    std::cout << "\nPress Enter to return to menu...";
                    std::cin.get(); // Wait for user
                    break; // Back to menu
                }

                // 2. Run the new interactive visual mode!
                // This single function now handles the clear screen,
                // drawing, and key presses ('a', 'b', 'c', 'm').
                pla.runInteractive();
                
                // When runInteractive() returns (user pressed 'm'),
                // we just fall through to the end of the case.
                std::cout << "Returning to main menu...\n";
                break;
            }
              
            case 4: {
                std::cout << "Exiting application. Goodbye!\n";
                return 0; // This is the only place we return from main
            }

            default: {
                // This case should be impossible due to our input check,
                // but it's good practice to have it.
                std::cout << "Invalid choice. Please try again.\n";
                break;
            }
        }
    }
    
    // Unreachable, but good practice
    return 0;
}

