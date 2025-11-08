#pragma once

#include <string>
#include <sstream>
#include <exception>

class bad_from_string : public std::exception {
private:
    std::string message;

public:
    bad_from_string(const char* msg) : message(msg) {}
    
    bad_from_string(const std::string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

template<class T>
T from_string(const std::string& s) {
    std::istringstream iss(s);
    T result;
    
    iss >> std::noskipws >> result;
    
    if (iss.fail() || !iss.eof()) {
        throw bad_from_string("Conversion failed");
    }
    
    return result;
}