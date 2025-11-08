#pragma once

#include <string>
#include <exception>

class MathException : public std::exception {
private:
    std::string message;
    
public:
    MathException() : message("Math error occurred") {}
    
    MathException(const std::string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

