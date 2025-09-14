#include <iostream>     // For input/output operations
#include <fstream>      // For file operations
#include <string>       // For string operations
#include <algorithm>    // For std::reverse
#include <sstream>      // For std::istringstream

// Constants for file names
const std::string INPUT_FILE = "CSC450_CT5_mod5.txt";
const std::string REVERSE_FILE = "CSC450_CT5_mod5-reverse.txt";

// Function to reverse each word in the file and write to another file
void reverseFILEContent(const std::string& originalFile, const std::string& newFile) {
    std::ifstream inputFile(originalFile, std::ios::in);
    if (!inputFile.is_open()) {
        std::cerr << "ERROR: opening source file: " << originalFile << std::endl;
        return;
    }

    std::ofstream outputFile(newFile, std::ios::out | std::ios::trunc);
    if (!outputFile.is_open()) {
        std::cerr << "ERROR: opening destination file: " << newFile << std::endl;
        inputFile.close();
        return;
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        std::istringstream iss(line);
        std::string word;
        bool firstWord = true;

        while (iss >> word) {
            std::reverse(word.begin(), word.end()); // Reverse each word
            if (!firstWord) {
                outputFile << " ";
            }
            outputFile << word;
            firstWord = false;
        }

        outputFile << '\n'; // Preserve line breaks
    }

    inputFile.close();
    outputFile.close();
}

int main() {
    try {
        std::string userInput;

        std::cout << "Enter text to add to the file " << INPUT_FILE << ": ";
        std::getline(std::cin, userInput);

        // Append user input to the file
        std::ofstream outFile(INPUT_FILE, std::ios::app);
        if (!outFile.is_open()) {
            std::cerr << "ERROR: opening file: " << INPUT_FILE << std::endl;
            return 1;
        }

        outFile << userInput << std::endl;
        outFile.close();

        // Call function to reverse the file content word by word
        reverseFILEContent(INPUT_FILE, REVERSE_FILE);

        std::cout << "Content appended to " << INPUT_FILE
                  << " and reversed word content stored in " << REVERSE_FILE << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}