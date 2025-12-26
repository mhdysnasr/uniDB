#pragma once

template <typename T>
class CustomQueue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;

public:
    CustomQueue() : frontNode(nullptr), rearNode(nullptr) {}

    ~CustomQueue() {
        while (!empty()) dequeue();
    }

    void enqueue(const T& value) {
        Node* newNode = new Node(value);
        if (rearNode) rearNode->next = newNode;
        rearNode = newNode;
        if (!frontNode) frontNode = newNode;
    }

    void dequeue() {
        if (empty()) return;
        Node* temp = frontNode;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
    }

    T& peek() {
        if (empty()) throw "Queue empty";
        return frontNode->data;
    }

    bool empty() const {
        return frontNode == nullptr;
    }
};