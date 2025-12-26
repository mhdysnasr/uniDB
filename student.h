#pragma once
#include <string>
#include <sstream>

struct Student {
    int id;
    std::string name;
    double gpa;

    Student(int i = 0, const std::string& n = "", double g = 0.0)
        : id(i), name(n), gpa(g) {
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << "{_id: " << id << ", name: \"" << name << "\", gpa: " << gpa << "}";
        return oss.str();
    }
};