#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "Lexer.h"
#include "Parser.h"
#include "Interpreter.h"

int main(int argc, char* argv[]) 
{
    if (argc != 2) 
    {
        std::cout << "Folosire: limbaj <fisier>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file) 
    {
        std::cout << "Nu pot deschide fisierul\n";
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string sourceCode = buffer.str();

    Lexer lexer(sourceCode);
    std::vector<Tokens> tokens = lexer.tokenize();

    Parser parser(tokens);
    Node* astRoot = parser.parse();

    Interpreter interpreter;
    interpreter.interpret(astRoot);

    return 0;
}