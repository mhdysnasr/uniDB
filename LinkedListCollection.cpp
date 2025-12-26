#include "LinkedListCollection.h"
#include <stdexcept>
#include <string>

LinkedListCollection::LinkedListCollection()
    : head(nullptr), tail(nullptr), listSize(0) {
}

LinkedListCollection::~LinkedListCollection() {
    clear();
}

void LinkedListCollection::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
    listSize = 0;
}

void LinkedListCollection::insertOne(const Student& student) {
    Node* newNode = new Node(student);

    if (head == nullptr) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    listSize++;
}

void LinkedListCollection::deleteOne(int id) {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == id) {
            
            if (current->prev != nullptr) {
                current->prev->next = current->next;
            }
            else {
                head = current->next;
            }

            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }
            else {
                tail = current->prev;
            }

            delete current;
            listSize--;
            return;
        }
        current = current->next;
    }
}

Student* LinkedListCollection::findByID(int id) {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.id == id) {
            return &(current->data);
        }
        current = current->next;
    }

    return nullptr;
}

Student* LinkedListCollection::findAll() {
    Student* result = new Student[listSize];
    Node* current = head;
    int index = 0;

    while (current != nullptr) {
        result[index++] = current->data;
        current = current->next;
    }

    return result;
}

int LinkedListCollection::getSize() const {
    return listSize;
}

Student* LinkedListCollection::filter(const std::string& field, const std::string& value, int& resultSize) {
    
    int count = 0;
    Node* current = head;

    while (current != nullptr) {
        const Student& s = current->data;
        if (field == "_id" && std::to_string(s.id) == value) {
            count++;
        }
        else if (field == "name" && s.name == value) {
            count++;
        }
        else if (field == "gpa") {
            try {
                double val = std::stod(value);
                if (s.gpa == val) {
                    count++;
                }
            }
            catch (...) {
                
            }
        }
        current = current->next;
    }

    
    Student* results = new Student[count];
    int index = 0;
    current = head;

    while (current != nullptr) {
        const Student& s = current->data;
        if (field == "_id" && std::to_string(s.id) == value) {
            results[index++] = s;
        }
        else if (field == "name" && s.name == value) {
            results[index++] = s;
        }
        else if (field == "gpa") {
            try {
                double val = std::stod(value);
                if (s.gpa == val) {
                    results[index++] = s;
                }
            }
            catch (...) {
                
            }
        }
        current = current->next;
    }

    resultSize = count;
    return results;
}

int LinkedListCollection::count() const {
    return listSize;
}

double LinkedListCollection::sum(const std::string& field) const {
    if (field != "gpa") {
        throw std::invalid_argument("Only gpa sum supported");
    }

    double total = 0.0;
    Node* current = head;

    while (current != nullptr) {
        total += current->data.gpa;
        current = current->next;
    }

    return total;
}

double LinkedListCollection::average(const std::string& field) const {
    if (listSize == 0) return 0.0;
    return sum(field) / listSize;
}