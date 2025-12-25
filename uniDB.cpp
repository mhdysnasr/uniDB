#include <iostream>
#include <string>
#include "models/Student.h"
#include "storage/ArrayCollection.h"
#include "engine/ExecutionEngine.h"

int main() {
    ArrayCollection coll;
    ExecutionEngine engine(&coll);

    std::cout << "UniDB Shell - type 'exit' to quit\n> ";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "exit") break;

       
        if (line == "test") {
            coll.insertOne(Student(1, "Ali", 19.5));
            coll.insertOne(Student(2, "Reza", 18.0));
            auto all = coll.findAll();
            for (const auto& s : all) std::cout << s.toString() << std::endl;
            std::cout << "Count: " << coll.count() << std::endl;
        }

        std::cout << "> ";
    }
    return 0;
}