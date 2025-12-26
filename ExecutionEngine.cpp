#include "engine/ExecutionEngine.h"
#include <iostream>

ExecutionEngine::ExecutionEngine(Collection* c) : coll(c) {}

void ExecutionEngine::insertOne(const Student& student) {
    coll->insertOne(student);
}

void ExecutionEngine::deleteOne(int id) {
    coll->deleteOne(id);
}

void ExecutionEngine::findByID(int id) {
    Student* s = coll->findByID(id);
    if (s) std::cout << s->toString() << std::endl;
    else std::cout << "Not found" << std::endl;
}

void ExecutionEngine::findAll() {
    auto all = coll->findAll();
    for (const auto& s : all) std::cout << s->toString() << std::endl;
}

void ExecutionEngine::filter(const std::string& field, const std::string& value) {
    auto res = coll->filter(field, value);
    for (const auto& s : res) std::cout << s->toString() << std::endl;
}

void ExecutionEngine::count() {
    std::cout << coll->count() << std::endl;
}

void ExecutionEngine::sum(const std::string& field) {
    std::cout << coll->sum(field) << std::endl;
}

void ExecutionEngine::average(const std::string& field) {
    std::cout << coll->average(field) << std::endl;
}