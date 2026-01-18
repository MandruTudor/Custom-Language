#pragma once
#include <string>
#include <vector>
#include <map>

enum TokensType 
{
    TOKEN_VAR, TOKEN_FUN, TOKEN_RETURN, TOKEN_STRUCT,
    TOKEN_IF, TOKEN_ELSE, TOKEN_WHILE, TOKEN_DO, TOKEN_DONE,
    TOKEN_MATCH, TOKEN_WITH, TOKEN_EXIT,
    TOKEN_PRINT, TOKEN_START, TOKEN_END, TOKEN_CLASS, TOKEN_MAIN,

    TOKEN_TYPE_Z, TOKEN_TYPE_R, TOKEN_TYPE_STR,

    TOKEN_PLUS, TOKEN_MINUS, TOKEN_MUL, TOKEN_DIV,
    TOKEN_ASSIGN, TOKEN_EQ, TOKEN_NEQ,
    TOKEN_LT, TOKEN_LTE, TOKEN_GT, TOKEN_GTE,
    
    TOKEN_ARROW,
    TOKEN_DOT,
    TOKEN_BAR,
    
    TOKEN_LBRACKET,
    TOKEN_RBRACKET,

    TOKEN_LPAR, TOKEN_RPAR, TOKEN_COMMA, TOKEN_EXCLAMATION, TOKEN_EOF,

    TOKEN_NR_Z, TOKEN_NR_R, TOKEN_STR_CONST, TOKEN_ID
};

struct Tokens 
{
    TokensType type;
    std::string value;
    int line;
    Tokens(TokensType t, std::string v, int l) : type(t), value(v), line(l) {}
};

class Lexer 
{
private:
    std::string file;
    int current = 0;
    int line = 1;
    std::map<std::string, TokensType> keys;

    void initKeys();
    bool isAtEnd();
    char advance();
    char peek();
    char peekNext();
    void skipWhitespace();

public:
    Lexer(std::string src);
    std::vector<Tokens> tokenize();
};