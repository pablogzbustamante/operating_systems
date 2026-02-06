#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <fstream>
#include <limits>

namespace fs = std::filesystem;
// to use filesystem you need to use c++17 or c++20


int main() {
    std::vector<fs::path> text_files;
    fs::path current_path = fs::current_path();

    for (const auto& entry : fs::directory_iterator(current_path)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            text_files.push_back(entry.path());
        }
    }

    if (text_files.empty()) {
        std::cout << "There are no .txt files. Creating one." << std::endl;
        std::ofstream newFile(current_path / "new.txt");
        if (!newFile) {
            std::cout << "Could not create new.txt\n";
            return 0;
        }
        newFile.close();
        text_files.push_back(current_path / "new.txt");
    }

    
    std::cout << "Available files:\n";
    for (size_t i = 0; i < text_files.size(); ++i) {
        std::cout << (i + 1) << ". " << text_files[i].filename().string() << "\n";
    }

    int choice;
    std::cout << "\nSelect the file to modify: ";
    if (!(std::cin >> choice)) {
        std::cout << "Non valid input.\n";
        return 0;
    }

    if (choice < 1 || static_cast<size_t>(choice) > text_files.size()) {
        std::cout << "Not valid choice\n";
        return 0;
    }

    fs::path selected = text_files[static_cast<size_t>(choice) - 1];

    std::ifstream inFile(selected);
    if (!inFile) {
        std::cout << "Could not open file for reading.\n";
        return 0;
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(inFile, line)) {
        lines.push_back(line);
    }
    inFile.close();

    if (lines.empty()) {
        lines.push_back("");
    }

    std::cout << "\nContent:\n";
    for (size_t i = 0; i < lines.size(); ++i) {
        std::cout << (i + 1) << ": " << lines[i] << "\n";
    }

    int lineNumber;
    std::cout << "\nSelect the line to modify: ";
    if (!(std::cin >> lineNumber)) {
        std::cout << "Non valid input.\n";
        return 0;
    }

    if (lineNumber < 1 || static_cast<size_t>(lineNumber) > lines.size()) {
        std::cout << "NOn valid line\n";
        return 0;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string newContent;
    std::cout << "New content: ";
    std::getline(std::cin, newContent);

    lines[static_cast<size_t>(lineNumber) - 1] = newContent;

    std::ofstream outFile(selected);
    if (!outFile) {
        std::cout << "Could not open file for writing.\n";
        return 0;
    }

    for (const auto& l : lines) {
        outFile << l << "\n";
    }
    outFile.close();

    std::cout << "\nFile updated\n";
    return 0;
}
