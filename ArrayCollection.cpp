#include "storage/ArrayCollection.h"

ArrayCollection::ArrayCollection() : data(nullptr), size(0), capacity(0) {}

void ArrayCollection::resize() {
    int newCap = capacity == 0 ? 4 : capacity * 2;
    Student* newData = new Student[newCap];
    for (int i = 0; i < size; ++i) newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCap;
}

ArrayCollection::~ArrayCollection() {
    delete[] data;
}

void ArrayCollection::insertOne(const Student& student) {
    if (size == capacity) resize();
    data[size++] = student;
}

void ArrayCollection::deleteOne(int id) {
    for (int i = 0; i < size; ++i) {
        if (data[i].id == id) {
            for (int j = i; j < size - 1; ++j) data[j] = data[j + 1];
            --size;
            return;
        }
    }
}

Student* ArrayCollection::findByID(int id) {
    for (int i = 0; i < size; ++i) if (data[i].id == id) return &data[i];
    return nullptr;
}

std::vector<Student> ArrayCollection::findAll() const {
    std::vector<Student> result;
    for (int i = 0; i < size; ++i) result.push_back(data[i]);
    return result;
}

std::vector<Student> ArrayCollection::filter(const std::string& field, const std::string& value) const {
    std::vector<Student> result;
    for (int i = 0; i < size; ++i) {
        const Student& s = data[i];
        if (field == "_id" && std::to_string(s.id) == value) result.push_back(s);
        else if (field == "name" && s.name == value) result.push_back(s);
        else if (field == "gpa" && std::to_string(s.gpa) == value) result.push_back(s);
    }
    return result;
}

int ArrayCollection::count() const {
    return size;
}

double ArrayCollection::sum(const std::string& field) const {
    if (field != "gpa") throw "Only gpa sum supported";
    double total = 0;
    for (int i = 0; i < size; ++i) total += data[i].gpa;
    return total;
}

double ArrayCollection::average(const std::string& field) const {
    if (size == 0) return 0;
    return sum(field) / size;
}