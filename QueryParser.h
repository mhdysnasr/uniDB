
#pragma once
#include <string>
#include <vector>
#include "engine/Command.h"

class QueryParser {
private:
   
    std::vector<std::string> tokenize(const std::string& query);

 
    CommandType detectCommandType(const std::vector<std::string>& tokens);

  
    Student extractStudentData(const std::string& jsonStr);

    std::pair<std::string, std::string> parseJsonField(const std::string& jsonStr, const std::string& fieldName);

public:
    QueryParser() = default;

    
    Command parse(const std::string& query);

 
    std::vector<Student> parseCSV(const std::string& filename);
};