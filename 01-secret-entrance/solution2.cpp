#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cassert>
#include <chrono>
#include <sstream>

int64_t solve(const std::vector<std::string>& input) {
    int dial = 50;
    int64_t result = 0;
    for (const auto& line : input) {
        const auto direction = line[0];
        const auto steps = std::stoi(line.substr(1));
        const bool start_positive = dial > 0;
        switch (direction) {
            case 'L':
                dial -= steps;
                break;
            case 'R':
                dial += steps;
                break;
            default:
                assert(false);
        }

        if (dial < 0) {
            result += -dial / 100 + start_positive;
            dial = (100 - (-dial) % 100) % 100;
        }
        else if (dial == 0) {
            ++result;
        }
        else {
            result += dial / 100;
            dial %= 100;
        }
    }
    return result;
}

//------------------------------------------------------------------------------
#define TEST(a) { std::cout << #a << " == " << (a) << std::endl; assert((a)); }
#define TEST_EQ(a, b) { std::cout << #a << " == " << (a) << " == " << (b) << std::endl; assert((a) == (b)); }

std::vector<std::string> read_input(std::istream& is) {
    std::vector<std::string> input;
    std::string line;
    while (getline(is, line)) {
        input.push_back(line);
    }
    return input;
}

void test() {
    const std::string input_text = R"_(L68
L30
R48
L5
R60
L55
L1
L99
R14
L82
L532)_";
    std::istringstream is(input_text);
    const auto input = read_input(is);
    TEST_EQ(solve(input), 12);
}

void run(std::istream& is) {
    const auto input = read_input(is);

    using namespace std::chrono;
    const auto start_ts = high_resolution_clock::now();

    std::cout << solve(input) << "\n";
    
    const auto end_ts = high_resolution_clock::now();
    std::cout << "Elapsed time: " << duration_cast<microseconds>(end_ts - start_ts).count() << "us\n";
}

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

    test();
    run(input);
}

