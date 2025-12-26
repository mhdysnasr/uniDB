#pragma once
#include "models/Student.h"
#include <vector>
#include <string>

class Collection {
public:
    virtual ~Collection() = default;

    virtual void insertOne(const Student& student) = 0;
    virtual void deleteOne(int id) = 0;
    virtual Student* findByID(int id) = 0;
    virtual std::vector<Student> findAll() const = 0;
    virtual std::vector<Student> filter(const std::string& field, const std::string& value) const = 0;
    virtual int count() const = 0;
    virtual double sum(const std::string& field) const = 0;
    virtual double average(const std::string& field) const = 0;
};