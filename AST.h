#pragma once
#include <string>
#include <vector>
#include <iostream>

enum NodeType 
{
    NODE_PROGRAM,
    NODE_BLOCK,
    NODE_VAR_DECL,
    NODE_FUNC_DEF,
    NODE_STRUCT_DEF,
    
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE,
    NODE_RETURN,
    NODE_MATCH,     
    NODE_EXIT,
    NODE_PRINT,

    NODE_ARRAY,
    NODE_INDEX,

    NODE_OP,
    NODE_CALL,
    NODE_MEMBER,
    
    NODE_INT,
    NODE_REAL,
    NODE_STR,
    NODE_VAR,       
    NODE_EMPTY
};

struct Node 
{
    NodeType type;
    std::string value;
    std::vector<Node*> children;

    Node(NodeType t, std::string v = "") : type(t), value(v) {}
    
    void add(Node* child) 
    { 
        if(child) children.push_back(child); 
    }
};