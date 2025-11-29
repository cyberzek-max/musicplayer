#pragma once

#include<stdexcept>
#include<string>

using namespace std;

class FileNotFound : public runtime_error{
public:
    explicit FileNotFound(const string& message) : runtime_error(message){
    }
};

class ParsingError : public runtime_error{
public:
    explicit ParsingError(const string& message) : runtime_error(message){
    }
};

class DataExportError : public runtime_error{
public:
    explicit DataExportError(const string& message) : runtime_error(message){
    }
};
