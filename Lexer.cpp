#include "Lexer.h"
#include <iostream>
#include <cctype>

Lexer::Lexer(std::string src) : file(src) 
{
    initKeys();
}

void Lexer::initKeys() 
{
    keys["var"] = TOKEN_VAR;
    keys["fun"] = TOKEN_FUN;
    keys["return"] = TOKEN_RETURN;
    keys["struct"] = TOKEN_STRUCT;
    keys["match"] = TOKEN_MATCH;
    keys["with"] = TOKEN_WITH;
    keys["if"] = TOKEN_IF;
    keys["else"] = TOKEN_ELSE;
    keys["while"] = TOKEN_WHILE;
    keys["do"] = TOKEN_DO;
    keys["done"] = TOKEN_DONE;
    keys["exit"] = TOKEN_EXIT;
    keys["Print"] = TOKEN_PRINT;
    keys["start"] = TOKEN_START;
    keys["end"] = TOKEN_END;
    keys["main"] = TOKEN_MAIN;
    keys["Z"] = TOKEN_TYPE_Z;
    keys["R"] = TOKEN_TYPE_R;
    keys["str"] = TOKEN_TYPE_STR;
}

bool Lexer::isAtEnd() 
{ 
    return current >= file.length(); 
}

char Lexer::advance() 
{ 
    return file[current++]; 
}

char Lexer::peek() 
{ 
    return isAtEnd() ? '\0' : file[current]; 
}

char Lexer::peekNext() 
{ 
    return (current + 1 >= file.length()) ? '\0' : file[current + 1]; 
}

void Lexer::skipWhitespace() 
{
    while (true) 
    {
        char c = peek();
        if (c == ' ' || c == '\r' || c == '\t') 
            advance();
        else if (c == '\n') 
        { 
            line++; 
            advance(); 
        }
        else if (c == '/' && peekNext() == '\\') 
        { 
             while (!(peek() == '\\' && peekNext() == '/') && !isAtEnd()) 
             {
                 if (peek() == '\n') line++;
                 advance();
             }
             if (!isAtEnd()) { advance(); advance(); } 
        }
        else return;
    }
}

std::vector<Tokens> Lexer::tokenize() 
{
    std::vector<Tokens> tokens;
    while (!isAtEnd()) 
    {
        skipWhitespace();
        if (isAtEnd()) break;
        char c = peek();

        if (isalpha(c) || c == '_') 
        {
            int start = current;
            advance();
            while (isalnum(peek()) || peek() == '_') advance();
            std::string text = file.substr(start, current - start);
            TokensType type = TOKEN_ID;
            if (keys.find(text) != keys.end()) type = keys[text];
            tokens.push_back(Tokens(type, text, line));
            continue;
        }

        if (isdigit(c)) 
        {
            int start = current;
            advance();
            while (isdigit(peek())) advance();
            TokensType type = TOKEN_NR_Z;
            if (peek() == '.') 
            {
                advance();
                while (isdigit(peek())) advance();
                type = TOKEN_NR_R;
            }
            tokens.push_back(Tokens(type, file.substr(start, current - start), line));
            continue;
        }

        if (c == '\'') 
        {
            advance();
            std::string val = "";
            while (peek() != '\'' && !isAtEnd()) 
            {
                if (peek() == '\\' && peekNext() == 'n') 
                {
                    val += '\n'; current += 2;
                } 
                else if (peek() == '\\' && peekNext() == 't') 
                {
                    val += '\t'; current += 2;
                } 
                else 
                {
                    val += advance();
                }
            }
            tokens.push_back(Tokens(TOKEN_STR_CONST, val, line));
            if (!isAtEnd()) advance();
            continue;
        }

        advance(); 
        switch (c) 
        {
            case '(': tokens.push_back(Tokens(TOKEN_LPAR, "(", line)); break;
            case ')': tokens.push_back(Tokens(TOKEN_RPAR, ")", line)); break;
            case '[': tokens.push_back(Tokens(TOKEN_LBRACKET, "[", line)); break;
            case ']': tokens.push_back(Tokens(TOKEN_RBRACKET, "]", line)); break;
            case ',': tokens.push_back(Tokens(TOKEN_COMMA, ",", line)); break;
            case '.': tokens.push_back(Tokens(TOKEN_DOT, ".", line)); break;
            case '!': 
                if (peek() == '=') { advance(); tokens.push_back(Tokens(TOKEN_NEQ, "!=", line)); }
                else tokens.push_back(Tokens(TOKEN_EXCLAMATION, "!", line)); break;
            case '+': tokens.push_back(Tokens(TOKEN_PLUS, "+", line)); break;
            case '-': 
                if (peek() == '>') { advance(); tokens.push_back(Tokens(TOKEN_ARROW, "->", line)); }
                else tokens.push_back(Tokens(TOKEN_MINUS, "-", line)); break;
            case '*': tokens.push_back(Tokens(TOKEN_MUL, "*", line)); break;
            case '/': tokens.push_back(Tokens(TOKEN_DIV, "/", line)); break;
            case '=':
                if (peek() == '=') { advance(); tokens.push_back(Tokens(TOKEN_EQ, "==", line)); }
                else tokens.push_back(Tokens(TOKEN_ASSIGN, "=", line)); break;
            case '<':
                if (peek() == '=') { advance(); tokens.push_back(Tokens(TOKEN_LTE, "<=", line)); }
                else tokens.push_back(Tokens(TOKEN_LT, "<", line)); break;
            case '>':
                if (peek() == '=') { advance(); tokens.push_back(Tokens(TOKEN_GTE, ">=", line)); }
                else tokens.push_back(Tokens(TOKEN_GT, ">", line)); break;
            case '|':
                tokens.push_back(Tokens(TOKEN_BAR, "|", line)); break;
            default: break;
        }
    }
    tokens.push_back(Tokens(TOKEN_EOF, "", line));
    return tokens;
}