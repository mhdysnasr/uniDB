#pragma once
#include "storage/Collection.h"
#include "models/Student.h"
#include <vector>
#include <string>

class ExecutionEngine {
private:
    Collection* coll;

public:
    ExecutionEngine(Collection* c);
    void insertOne(const Student& student);
    void deleteOne(int id);
    void findByID(int id);
    void findAll();
    void filter(const std::string& field, const std::string& value);
    void count();
    void sum(const std::string& field);
    void average(const std::string& field);
};