#ifndef TAST_HPP
#define TAST_HPP

#include <string>
#include <iostream>
#include"../filehandling/IO.hpp"
#include <sstream>

enum class Action{
    ENCRYPT,
    DECRYPT
};

struct Task {
    std::string file_path;
    std::fstream f_stream;
    Action action;

    Task(std::fstream &&stream, Action act,std::string file_path):
    f_stream(std::move(stream)), action(act), file_path(file_path)
    {}


    std::string toString(){
        std::ostringstream oss;
        oss << file_path << "," << (action == Action::ENCRYPT ? "Encrypt" : "Decrypt") << "\n";
        return oss.str();
    }

    static Task fromString(const std::string& str) {
        std::istringstream iss(str);
        std::string file_path, action_str;
        if (std::getline(iss, file_path, ',') && std::getline(iss, action_str)) {
            Action action = (action_str == "Encrypt") ? Action::ENCRYPT : Action::DECRYPT;
            IO io(file_path);
            std::fstream f_stream = io.getFileStream();
            if(f_stream.is_open()){ 
                return Task(std::move(f_stream), action, file_path);
            }
            else{
                throw std::runtime_error("Failed to open file: " + file_path);
            }
        }
        throw std::invalid_argument("Invalid task string format");
    }
};

#endif