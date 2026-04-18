/**
* @file main.cpp
 * @brief Entry point for the cpp-oop-review project demonstrating OOP concepts.
 * @author IoT Solution Development Staff
 * @date 2026-04-01
 * @version 1.0
 * @license MIT
 *
 * This file serves as the entry point for cpp-oop-review, a C++ console application designed to
 * illustrate Object-Oriented Programming (OOP) concepts. It simulates a compilation process where
 * a Process manages Tasks (scanning, parsing, etc.), using Consumable (Memory) and Usable (CPU)
 * resources, showcasing encapsulation, inheritance, polymorphism, and abstraction.
 */

#include "Process.h"
#include "Task.h"
#include "UsableResource.h"
#include "ConsumableResource.h"
#include <iostream>
#include <memory>

/**
 * @brief Main function to demonstrate OOP concepts via process simulation.
 * @return 0 on successful execution, 1 if a critical error occurs.
 */
int main() {
    try {
        // Compilation process for main.c
        const auto compilationProcess = std::make_unique<Process>(
            "CompileMain", "Compile main.c to main.exe", std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 15);

        // Add resources to the pool
        compilationProcess->
                addResource(std::make_unique<UsableResource>("CentralProcessingUnit", 3));
        compilationProcess->addResource(std::make_unique<ConsumableResource>("Memory", 4096));

        // Define compilation tasks
        compilationProcess->addTask(std::make_unique<Task>("ScanSourceCode", "Tokenize main.c",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 2));
        compilationProcess->addTask(std::make_unique<Task>("ParseSyntax", "Build syntax tree from tokens",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 3));
        compilationProcess->addTask(std::make_unique<Task>("PerformStaticAnalysis",
                                                           "Check syntax tree for errors",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 4));
        compilationProcess->addTask(std::make_unique<Task>("GenerateCode", "Generate machine code",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 3));
        compilationProcess->addTask(std::make_unique<Task>("LinkBinary", "Link object files into main.exe",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 2));

        // Run successful compilation
        std::cout << "Starting compilation simulation...\n";
        compilationProcess->run();

        // Simulate compilation with limited memory
        std::cout << "\nSimulating compilation with limited memory...\n";
        const auto limitedCompilation = std::make_unique<Process>(
            "CompileLimited", "Compile main.c with low memory", std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 15);
        limitedCompilation->
                addResource(std::make_unique<UsableResource>("CentralProcessingUnit", 3));
        limitedCompilation->addResource(std::make_unique<ConsumableResource>("Memory", 2));
        limitedCompilation->addTask(std::make_unique<Task>("ScanSourceCode", "Tokenize main.c",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 2));
        limitedCompilation->addTask(std::make_unique<Task>("ParseSyntax", "Build syntax tree from tokens",
                                                           std::vector<std::string>{"CentralProcessingUnit", "Memory"}, 3));
        limitedCompilation->run();
    } catch (const std::exception &e) {
        std::cerr << "Critical error in main: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
