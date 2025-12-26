#include "parser/QueryParser.h"
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

using namespace std;

vector<string> QueryParser::tokenize(const string& query) {
    vector<string> tokens;
    string token;
    bool inQuotes = false;
    bool inBraces = false;

    for (char c : query) {
        if (c == '"') {
            inQuotes = !inQuotes;
            token += c;
        }
        else if (c == '{' || c == '}') {
            if (c == '{') inBraces = true;
            else if (c == '}') inBraces = false;
            token += c;
        }
        else if (isspace(c) && !inQuotes && !inBraces) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        }
        else {
            token += c;
        }
    }

    if (!token.empty()) {
        tokens.push_back(token);
    }

    return tokens;
}

CommandType QueryParser::detectCommandType(const vector<string>& tokens) {
    if (tokens.size() < 2) return CommandType::UNKNOWN;

    string collectionName;
    string operation;

    string firstToken = tokens[0];
    size_t dot1 = firstToken.find('.');
    size_t dot2 = firstToken.find('.', dot1 + 1);

    if (dot1 != string::npos && dot2 != string::npos) {
        collectionName = firstToken.substr(dot1 + 1, dot2 - dot1 - 1);
        operation = firstToken.substr(dot2 + 1);

        
        size_t paren = operation.find('(');
        if (paren != string::npos) {
            operation = operation.substr(0, paren);
        }

        
        if (operation == "insertOne") return CommandType::INSERT_ONE;
        if (operation == "deleteOne") return CommandType::DELETE_ONE;
        if (operation == "findById") return CommandType::FIND_BY_ID;
        if (operation == "findAll") return CommandType::FIND_ALL;
        if (operation == "filter") return CommandType::FILTER;
        if (operation == "count") return CommandType::COUNT;
        if (operation == "sum") return CommandType::SUM;
        if (operation == "average") return CommandType::AVERAGE;
        if (operation == "import") return CommandType::IMPORT;
    }

    
    if (firstToken == "db.beginTransaction()") return CommandType::BEGIN_TRANSACTION;
    if (firstToken == "db.commit()") return CommandType::COMMIT;
    if (firstToken == "db.rollback()") return CommandType::ROLLBACK;
    if (firstToken == "db.batch.start()") return CommandType::START_BATCH;
    if (firstToken == "db.batch.execute()") return CommandType::EXECUTE_BATCH;

    return CommandType::UNKNOWN;
}

pair<string, string> QueryParser::parseJsonField(const string& jsonStr, const string& fieldName) {
    string pattern = "\"" + fieldName + "\":";
    size_t pos = jsonStr.find(pattern);

    if (pos == string::npos) {
        return { "", "" };
    }

    pos += pattern.length();

    
    while (pos < jsonStr.length() && isspace(jsonStr[pos])) {
        pos++;
    }

    string value;
    if (jsonStr[pos] == '"') {
        
        pos++; 
        while (pos < jsonStr.length() && jsonStr[pos] != '"') {
            value += jsonStr[pos];
            pos++;
        }
        return { fieldName, value };
    }
    else {
        
        while (pos < jsonStr.length() &&
            (isdigit(jsonStr[pos]) || jsonStr[pos] == '.' || jsonStr[pos] == '-')) {
            value += jsonStr[pos];
            pos++;
        }
        return { fieldName, value };
    }
}

Student QueryParser::extractStudentData(const string& jsonStr) {
    
    auto idPair = parseJsonField(jsonStr, "_id");
    int id = idPair.second.empty() ? 0 : stoi(idPair.second);

    
    auto namePair = parseJsonField(jsonStr, "name");
    string name = namePair.second;

    
    auto gpaPair = parseJsonField(jsonStr, "gpa");
    double gpa = gpaPair.second.empty() ? 0.0 : stod(gpaPair.second);

    return Student(id, name, gpa);
}

Command QueryParser::parse(const string& query) {
    Command cmd;
    vector<string> tokens = tokenize(query);

    if (tokens.empty()) {
        cmd.type = CommandType::UNKNOWN;
        return cmd;
    }

    cmd.type = detectCommandType(tokens);

    switch (cmd.type) {
    case CommandType::INSERT_ONE: {
        
        string jsonStr;
        for (const auto& token : tokens) {
            if (token.find('{') != string::npos) {
                jsonStr = token;
                break;
            }
        }

        if (!jsonStr.empty()) {
            cmd.student = extractStudentData(jsonStr);
        }
        break;
    }

    case CommandType::DELETE_ONE: {
        
        string jsonStr;
        for (const auto& token : tokens) {
            if (token.find('{') != string::npos) {
                jsonStr = token;
                break;
            }
        }

        if (!jsonStr.empty()) {
            auto idPair = parseJsonField(jsonStr, "_id");
            if (!idPair.second.empty()) {
                cmd.id = stoi(idPair.second);
            }
        }
        break;
    }

    case CommandType::FIND_BY_ID: {
        
        string firstToken = tokens[0];
        size_t parenOpen = firstToken.find('(');
        size_t parenClose = firstToken.find(')');

        if (parenOpen != string::npos && parenClose != string::npos) {
            string idStr = firstToken.substr(parenOpen + 1, parenClose - parenOpen - 1);
            if (!idStr.empty()) {
                cmd.id = stoi(idStr);
            }
        }
        break;
    }

    case CommandType::FILTER: {
     
        if (tokens.size() >= 2) {
            string firstToken = tokens[1]; 

            firstToken.erase(remove(firstToken.begin(), firstToken.end(), '('), firstToken.end());
            firstToken.erase(remove(firstToken.begin(), firstToken.end(), ')'), firstToken.end());
            firstToken.erase(remove(firstToken.begin(), firstToken.end(), '"'), firstToken.end());
            firstToken.erase(remove(firstToken.begin(), firstToken.end(), ','), firstToken.end());

            size_t spacePos = firstToken.find(' ');
            if (spacePos != string::npos) {
                cmd.field = firstToken.substr(0, spacePos);
                cmd.value = firstToken.substr(spacePos + 1);

                cmd.field.erase(0, cmd.field.find_first_not_of(" \t"));
                cmd.field.erase(cmd.field.find_last_not_of(" \t") + 1);
                cmd.value.erase(0, cmd.value.find_first_not_of(" \t"));
                cmd.value.erase(cmd.value.find_last_not_of(" \t") + 1);
            }
        }
        break;
    }

    case CommandType::IMPORT: {
        
        if (tokens.size() >= 2) {
            string filename = tokens[1];
         
            filename.erase(remove(filename.begin(), filename.end(), '('), filename.end());
            filename.erase(remove(filename.begin(), filename.end(), ')'), filename.end());
            filename.erase(remove(filename.begin(), filename.end(), '"'), filename.end());
            cmd.filename = filename;
        }
        break;
    }

    default:
        
        break;
    }

    return cmd;
}

vector<Student> QueryParser::parseCSV(const string& filename) {
    vector<Student> students;
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }

    string line;
   
    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string idStr, name, gpaStr;

       
        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, gpaStr, ',');

        
        if (!name.empty() && name.front() == '"' && name.back() == '"') {
            name = name.substr(1, name.length() - 2);
        }

        try {
            int id = stoi(idStr);
            double gpa = stod(gpaStr);
            students.push_back(Student(id, name, gpa));
        }
        catch (...) {
            
            continue;
        }
    }

    file.close();
    return students;
}