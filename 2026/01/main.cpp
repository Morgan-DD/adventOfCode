#include <fstream>
#include <iostream>
#include <string>

#include <filesystem>
#include <array>

namespace fs = std::filesystem;

int main() {
    fs::path p = fs::path(__FILE__).parent_path() / "data.txt";
    std::ifstream file(p);
    if (!file.is_open()) {
        std::cerr << "Could not open file\n";
        return 1;
    }

    std::array<std::pair<int, int>, 999> numbers_counter = {};

    std::string line;
    while (std::getline(file, line)) {
        numbers_counter.at(std::stoi(line)-1) = (std::pair<int,int>){std::stoi(line), numbers_counter.at(std::stoi(line)-1).second+1};
    }

    std::array<std::pair<int, int>, 3> Biggest = {(std::pair<int,int>){0,0},(std::pair<int,int>){1,0},(std::pair<int,int>){2,0}};

    bool already_Replaced = false;
    for (int i = 0; i < numbers_counter.size(); i++) {
        already_Replaced = false;
        // std::cout << numbers_counter.at(i).first << " " << numbers_counter.at(i).second << std::endl;

        for (int j = 0; j < Biggest.size(); j++) {
            if (numbers_counter.at(i).second > Biggest.at(j).second && !already_Replaced) {Biggest.at(j) = numbers_counter.at(i); already_Replaced = true;}
        }
    }

    int final_result = Biggest.at(0).first;
    std::cout << Biggest.at(0).first << " " << Biggest.at(0).second << std::endl;
    for (int i = 1; i < Biggest.size(); i++) {
        std::cout << Biggest.at(i).first << " " << Biggest.at(i).second << std::endl;
        final_result= final_result * Biggest.at(i).first;
    }

    std::cout << "Final result: " << final_result << std::endl;

    return EXIT_SUCCESS;
}
