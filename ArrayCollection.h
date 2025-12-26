#pragma once
#include "storage/Collection.h"

class ArrayCollection : public Collection {
private:
    Student* data;
    int size;
    int capacity;

    void resize();

public:
    ArrayCollection();
    ~ArrayCollection() override;
    void insertOne(const Student& student) override;
    void deleteOne(int id) override;
    Student* findByID(int id) override;
    std::vector<Student> findAll() const override;
    std::vector<Student> filter(const std::string& field, const std::string& value) const override;
    int count() const override;
    double sum(const std::string& field) const override;
    double average(const std::string& field) const override;
};