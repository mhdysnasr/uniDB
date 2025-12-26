#pragma once

template <typename T>
class CustomStack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

    Node* topNode;

public:
    CustomStack() : topNode(nullptr) {}

    ~CustomStack() {
        while (!empty()) pop();
    }

    void push(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = topNode;
        topNode = newNode;
    }

    void pop() {
        if (empty()) return;
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }

    T& peek() {
        if (empty()) throw "Stack empty";
        return topNode->data;
    }

    bool empty() const {
        return topNode == nullptr;
    }
};