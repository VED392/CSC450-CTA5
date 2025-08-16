/*This program will obtain input from a user and store it in CSC450_CT5_mod5.txt file
the program should append it to the provided text file without deleting the exting data.
Store the provided data in the file
create a reversal method that reverse all of the characters in the CSC450_CT5_mod5.txt file and store result in a different file called CSC450_CT5_mod5-reverse.textfile */
#include <iostream> // For input/output operations
#include <fstream> // For file operations
#include <string> // For string operations
#include <algorithm> // For algorithms like std::sort
#include <limits> // For numeric limits

//Constants for file names
const std::string INPUT_FILE = "CSC450_CT5_mod5.txt";
const std::string REVERSE_FILE = "CSC450_CT5_mod5-reverse.txt";

// Function to reverse the contents of a file and write to another file
void reverseFILEContent(const std::string& originalFile, const std::string& newFile) {
    std::ifstream inputFile(originalFile, std::ios::in);
    if (!inputFile.is_open()){
        std::cerr << "ERROR: opening source file: " << originalFile << std::endl;
        return;
    }

    std::ofstream outputFile(newFile, std::ios::out | std::ios::trunc);
    if (!outputFile.is_open()) {
        std::cerr << "ERROR: opening destination file: " << newFile << std::endl;
        inputFile.close(); // good practice
        return;
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        std::reverse(line.begin(), line.end()); // reverse the current line
        outputFile << line << '\n'; // write to output
    }

    inputFile.close();
    outputFile.close();
}

int main () {
    try {
        std::string userInput;

        std::cout << "Enter text to add to the file: " << INPUT_FILE << ": ";
        std::getline(std::cin, userInput);

        //Append user input tto the file
        std::ofstream outFile (INPUT_FILE, std::ios::app);
        if (!outFile.is_open()){
            std::cerr << "ERROR: opening file: " << INPUT_FILE << std::endl;
            return 1;
        }

        outFile << userInput << std::endl;
        outFile.close();

        //Call function to reverse the file content
        reverseFILEContent(INPUT_FILE, REVERSE_FILE);
        std::cout << "Content input appended to " << INPUT_FILE << " and reversed content stored in " << REVERSE_FILE << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}