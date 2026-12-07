#pragma once
#include "pch.h"

class FileNotFoundException: public std::exception {
private:
    std::string m_message;
    //se pot pune diverse date si informatii pt mecanisme pe cazul concret de exceptie
public:
    FileNotFoundException(const char* message): m_message(message) {}
    const char* what() const noexcept{
        return m_message.c_str();
    }
};