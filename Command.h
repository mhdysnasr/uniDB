#pragma once
#include <string>
#include "models/Student.h"

struct Command {
    std::string type; 
    Student student;
    int intParam;
    std::string stringParam;
    std::string field;
    std::string value;

    Command(const std::string& t = "") : type(t), intParam(0) {}
};