#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <random>

namespace fs = std::filesystem;

void makeFiles(const std::string& path) {
    // 1. Create directory if it doesn't exist (equivalent to os.makedirs(path, exist_ok=True))
    fs::create_directories(path);
    
    // 2. Setup random number generation alphanumeric pool
    const std::string characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    // Initialize random engine
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(0, characters.size() - 1);
    
    // 3. Generate 1000 files
    for (int i = 0; i < 100; ++i) {
        // Construct filename path safely: e.g., "test/test1.txt"
        std::string filename = path + "/test" + std::to_string(i + 1) + ".txt";
        
        std::ofstream file(filename);
        if (file.is_open()) {
            // Generate a random string of 1000 characters
            std::string random_string = "";
            random_string.reserve(100); // Reserve memory for performance
            
            for (int k = 0; k < 100; ++k) {
                random_string += characters[distribution(generator)];
            }
            
            // Write to file and close
            file << random_string;
            file.close();
        } else {
            std::cerr << "Failed to create file: " << filename << std::endl;
        }
    }
}

int main() {
    makeFiles("test");
    std::cout << "Successfully generated 100 random files inside the 'test' directory!" << std::endl;
    return 0;
}