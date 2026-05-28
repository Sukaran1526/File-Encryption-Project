#include <iostream>
#include <string>
#include "Cryption.hpp"

// Make sure this entry function is spelled exactly 'main' in lowercase!
int main(int argc, char* argv[]) {
    // Your worker process entry logic goes here
    // For example, reading the serialized string from IPC pipes/arguments:
    if (argc > 1) {
        std::string taskData = argv[1];
        executeCryption(taskData);
    }
    return 0;
}