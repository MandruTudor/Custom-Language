#pragma once
#include "Lexer.h"
#include "AST.h"
#include <vector>

class Parser 
{
    std::vector<Tokens> tokens;
    int current = 0;

public:
    Parser(std::vector<Tokens> t) : tokens(t) {}
    Node* parse();

private:
    Tokens peek();
    Tokens previous();
    bool isAtEnd();
    Tokens advance();
    bool check(TokensType type);
    bool match(std::vector<TokensType> types);
    Tokens consume(TokensType type, std::string err);

    Node* parseExpression();
    Node* parseEquality();
    Node* parseComparison();
    Node* parseTerm();
    Node* parseFactor();
    Node* parseCallOrMember();
    Node* parsePrimary();

    Node* parseStatement();
    Node* parseVarDecl();
    Node* parseFunDecl();
    Node* parseStructDecl();
    Node* parseBlock();
    Node* parseIf();
    Node* parseWhile();
    Node* parseMatch();
    Node* parseReturn();
};