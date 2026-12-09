#pragma once
#include <iostream>
#include <string>
#include <exception>
namespace jingahyun2693303
{
    class myException : public std::exception
    {
        std::string message;
    public:
        myException(const std::string& m = "exception message")
        : message{m}{}
        const std::string& getMessage() const {return message;}
    };
}