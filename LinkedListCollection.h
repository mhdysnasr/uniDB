
#pragma once
#include "Collection.h"

class LinkedListCollection : public Collection {
private:
    struct Node {
        Student data;
        Node* next;
        Node* prev;

        Node(const Student& s) : data(s), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
    int listSize;

public:
    LinkedListCollection();
    ~LinkedListCollection() override;

    void insertOne(const Student& student) override;
    void deleteOne(int id) override;
    Student* findByID(int id) override;
    Student* findAll() override;
    int getSize() const override;
    Student* filter(const std::string& field, const std::string& value, int& resultSize) override;
    int count() const override;
    double sum(const std::string& field) const override;
    double average(const std::string& field) const override;

private:
    void clear();
};