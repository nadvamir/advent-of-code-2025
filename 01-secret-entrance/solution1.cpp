#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Error: No input file provided" << std::endl;
        return 1;
    }
    
    std::ifstream input(argv[1]);
    if (!input.is_open()) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return 1;
    }
    
    std::string line;
    int line_count = 0;
    while (std::getline(input, line)) {
        line_count++;
    }
    
    std::cout << "Number of lines in data.in: " << line_count << std::endl;
    
    return 0;
}

