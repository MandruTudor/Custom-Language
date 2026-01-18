#pragma once
#include "AST.h"
#include <map>
#include <vector>
#include <cmath>

struct Value 
{
    enum { V_INT, V_REAL, V_STR, V_STRUCT, V_ARRAY, V_NULL } type;
    int iVal = 0;
    double rVal = 0.0;
    std::string sVal;
    std::map<std::string, Value> members; 
    std::vector<Value> arrayVal;

    Value() : type(V_NULL) {}
    Value(int v) : type(V_INT), iVal(v) {}
    Value(double v) : type(V_REAL), rVal(v) {}
    Value(std::string v) : type(V_STR), sVal(v) {}
    Value(std::vector<Value> v) : type(V_ARRAY), arrayVal(v) {}
    
    bool isTrue() 
    {
        if (type == V_INT) return iVal != 0;
        return true; 
    }
};

class Environment 
{
    Environment* enclosing;
    std::map<std::string, Value> values;
public:
    Environment(Environment* env = nullptr) : enclosing(env) {}
    
    void define(std::string name, Value v) 
    { 
        values[name] = v; 
    }
    
    Value get(std::string name) 
    {
        if (values.count(name)) return values[name];
        if (enclosing) return enclosing->get(name);
        std::cerr << "Eroare: variabila " << name << " nu exista\n"; exit(1);
    }
    
    void assign(std::string name, Value v) 
    {
        if (values.count(name)) { values[name] = v; return; }
        if (enclosing) { enclosing->assign(name, v); return; }
        std::cerr << "Eroare assign: " << name << "\n"; exit(1);
    }
};

struct ReturnException { Value val; };

class Interpreter 
{
    Environment* globals;
    Environment* environment;
    std::map<std::string, Node*> functions; 
    std::map<std::string, Node*> structs;   

public:
    Interpreter();
    void interpret(Node* root);

private:
    Value evaluate(Node* node);
    void execute(Node* node);
    Value callFunction(Node* callNode);
};