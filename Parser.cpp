#include "Parser.h"
#include <iostream>

Tokens Parser::peek() { return tokens[current]; }
Tokens Parser::previous() { return tokens[current - 1]; }
bool Parser::isAtEnd() { return peek().type == TOKEN_EOF; }
Tokens Parser::advance() { if (!isAtEnd()) current++; return previous(); }
bool Parser::check(TokensType type) { if (isAtEnd()) return false; return peek().type == type; }
bool Parser::match(std::vector<TokensType> types) 
{
    for (auto t : types) 
        if (check(t)) { advance(); return true; }
    return false;
}
Tokens Parser::consume(TokensType type, std::string err) 
{
    if (check(type)) return advance();
    std::cout << "Eroare sintaxa linia " << peek().line << ": " << err << "\n";
    exit(1);
}

Node* Parser::parse() 
{
    Node* root = new Node(NODE_BLOCK, "ROOT");
    while (!isAtEnd()) 
    {
        root->add(parseStatement());
    }
    return root;
}

Node* Parser::parseStatement() 
{
    if (match({TOKEN_VAR, TOKEN_TYPE_Z, TOKEN_TYPE_R, TOKEN_TYPE_STR})) return parseVarDecl();
    if (match({TOKEN_FUN})) return parseFunDecl();
    if (match({TOKEN_STRUCT})) return parseStructDecl();
    if (match({TOKEN_IF})) return parseIf();
    if (match({TOKEN_WHILE})) return parseWhile();
    if (match({TOKEN_MATCH})) return parseMatch();
    if (match({TOKEN_RETURN})) return parseReturn();
    if (match({TOKEN_EXIT})) { consume(TOKEN_EXCLAMATION,""); return new Node(NODE_EXIT); }
    if (match({TOKEN_PRINT})) 
    {
        Node* n = new Node(NODE_PRINT);
        consume(TOKEN_LPAR, "(");
        if (!check(TOKEN_RPAR)) 
        {
            do 
            {
                n->add(parseExpression());
            } while (match({TOKEN_COMMA}));
        }
        consume(TOKEN_RPAR, "lipseste )");
        consume(TOKEN_EXCLAMATION, "!"); 
        return n;
    }
    if (match({TOKEN_MAIN})) 
    { 
        consume(TOKEN_LPAR,"("); 
        consume(TOKEN_RPAR,")"); 
        return parseBlock(); 
    }
    
    Node* expr = parseExpression();
    if (match({TOKEN_ASSIGN})) 
    {
        Node* assign = new Node(NODE_ASSIGN);
        assign->add(expr);
        assign->add(parseExpression());
        consume(TOKEN_EXCLAMATION, "lipseste !");
        return assign;
    }
    consume(TOKEN_EXCLAMATION, "lipseste !");
    return expr;
}

Node* Parser::parseExpression() 
{
    return parseEquality();
}

Node* Parser::parseCallOrMember() 
{
    Node* expr = parsePrimary();
    while (true) 
    {
        if (match({TOKEN_LPAR})) 
        {
            Node* call = new Node(NODE_CALL);
            call->add(expr);
            if (!check(TOKEN_RPAR)) 
            {
                do { call->add(parseExpression()); } while (match({TOKEN_COMMA}));
            }
            consume(TOKEN_RPAR, "lipseste )");
            expr = call;
        } 
        else if (match({TOKEN_DOT})) 
        {
            Tokens name = consume(TOKEN_ID, "nume proprietate");
            Node* member = new Node(NODE_MEMBER, name.value);
            member->add(expr);
            expr = member;
        } 
        else if (match({TOKEN_LBRACKET})) 
        {
            Node* idxNode = new Node(NODE_INDEX);
            idxNode->add(expr);
            idxNode->add(parseExpression());
            consume(TOKEN_RBRACKET, "lipseste ]");
            expr = idxNode;
        }
        else break;
    }
    return expr;
}

Node* Parser::parseEquality() 
{
    Node* expr = parseComparison();
    while(match({TOKEN_EQ, TOKEN_NEQ})) 
    {
        Node* op = new Node(NODE_OP, previous().value);
        op->add(expr); op->add(parseComparison());
        expr = op;
    }
    return expr;
}

Node* Parser::parseComparison() 
{
    Node* expr = parseTerm();
    while(match({TOKEN_LT, TOKEN_LTE, TOKEN_GT, TOKEN_GTE})) 
    {
        Node* op = new Node(NODE_OP, previous().value);
        op->add(expr); op->add(parseTerm());
        expr = op;
    }
    return expr;
}

Node* Parser::parseTerm() 
{
    Node* expr = parseFactor();
    while(match({TOKEN_PLUS, TOKEN_MINUS})) 
    {
        Node* op = new Node(NODE_OP, previous().value);
        op->add(expr); op->add(parseFactor());
        expr = op;
    }
    return expr;
}

Node* Parser::parseFactor() 
{
    Node* expr = parseCallOrMember();
    while(match({TOKEN_MUL, TOKEN_DIV})) 
    {
        Node* op = new Node(NODE_OP, previous().value);
        op->add(expr); op->add(parseCallOrMember());
        expr = op;
    }
    return expr;
}

Node* Parser::parsePrimary() 
{
    if (match({TOKEN_NR_Z})) return new Node(NODE_INT, previous().value);
    if (match({TOKEN_NR_R})) return new Node(NODE_REAL, previous().value);
    if (match({TOKEN_STR_CONST})) return new Node(NODE_STR, previous().value);
    if (match({TOKEN_ID})) return new Node(NODE_VAR, previous().value);
    
    if (match({TOKEN_LBRACKET})) 
    {
        Node* arr = new Node(NODE_ARRAY);
        if (!check(TOKEN_RBRACKET)) 
        {
            do 
            {
                arr->add(parseExpression());
            } while (match({TOKEN_COMMA}));
        }
        consume(TOKEN_RBRACKET, "lipseste ]");
        return arr;
    }

    if (match({TOKEN_PRINT})) return new Node(NODE_VAR, "Print");

    if (match({TOKEN_LPAR})) 
    {
        Node* e = parseExpression(); consume(TOKEN_RPAR, ")"); return e;
    }
    std::cout << "Token neasteptat: " << peek().value << "\n"; exit(1);
}

Node* Parser::parseFunDecl() 
{
    Tokens name = consume(TOKEN_ID, "nume functie");
    Node* fun = new Node(NODE_FUNC_DEF, name.value);
    consume(TOKEN_LPAR, "(");
    if (!check(TOKEN_RPAR)) 
    {
        do 
        {
             match({TOKEN_TYPE_Z, TOKEN_TYPE_R, TOKEN_TYPE_STR});
             Tokens param = consume(TOKEN_ID, "nume parametru");
             fun->add(new Node(NODE_VAR, param.value));
        } while (match({TOKEN_COMMA}));
    }
    consume(TOKEN_RPAR, ")");
    
    if (match({TOKEN_ARROW})) 
    {
        if (!match({TOKEN_TYPE_Z, TOKEN_TYPE_R, TOKEN_TYPE_STR, TOKEN_ID})) 
        {
             std::cout << "Eroare tip return\n";
             exit(1);
        }
    }
    
    fun->add(parseBlock());
    return fun;
}

Node* Parser::parseStructDecl() 
{
    Tokens name = consume(TOKEN_ID, "Nume struct");
    Node* str = new Node(NODE_STRUCT_DEF, name.value);
    consume(TOKEN_START, "start");
    while(!check(TOKEN_END) && !isAtEnd()) 
    {
        match({TOKEN_TYPE_Z, TOKEN_TYPE_R, TOKEN_TYPE_STR});
        Tokens field = consume(TOKEN_ID, "nume camp");
        str->add(new Node(NODE_VAR, field.value));
        consume(TOKEN_EXCLAMATION, "!");
    }
    consume(TOKEN_END, "end");
    return str;
}

Node* Parser::parseMatch() 
{
    Node* matchNode = new Node(NODE_MATCH);
    matchNode->add(parseExpression());
    consume(TOKEN_WITH, "with");
    while(match({TOKEN_BAR})) 
    {
        Node* val = parseExpression();
        consume(TOKEN_ARROW, "->");
        Node* stmt = parseStatement();
        Node* caseNode = new Node(NODE_BLOCK, "CASE");
        caseNode->add(val);
        caseNode->add(stmt);
        matchNode->add(caseNode);
    }
    consume(TOKEN_DONE, "done");
    return matchNode;
}

Node* Parser::parseReturn() 
{
    consume(TOKEN_ASSIGN, "=");
    Node* ret = new Node(NODE_RETURN);
    ret->add(parseExpression());
    consume(TOKEN_EXCLAMATION, "!");
    return ret;
}

Node* Parser::parseVarDecl() 
{
    Tokens name = consume(TOKEN_ID, "Nume variabila");
    Node* decl = new Node(NODE_VAR_DECL, name.value);
    if (match({TOKEN_ASSIGN})) decl->add(parseExpression());
    consume(TOKEN_EXCLAMATION, "!");
    return decl;
}

Node* Parser::parseBlock() 
{
    consume(TOKEN_START, "start");
    Node* blk = new Node(NODE_BLOCK);
    while (!check(TOKEN_END) && !isAtEnd()) blk->add(parseStatement());
    consume(TOKEN_END, "end");
    return blk;
}

Node* Parser::parseIf() 
{
    Node* n = new Node(NODE_IF);
    n->add(parseExpression());
    consume(TOKEN_DO, "do");
    
    Node* thenBlock = new Node(NODE_BLOCK, "THEN");
    while (!check(TOKEN_ELSE) && !check(TOKEN_DONE) && !isAtEnd()) 
    {
        thenBlock->add(parseStatement());
    }
    n->add(thenBlock);

    if (match({TOKEN_ELSE})) 
    {
        if (check(TOKEN_DO)) advance();
        Node* elseBlock = new Node(NODE_BLOCK, "ELSE");
        while (!check(TOKEN_DONE) && !isAtEnd()) 
        {
            elseBlock->add(parseStatement());
        }
        n->add(elseBlock);
    }
    consume(TOKEN_DONE, "done lipsa"); 
    return n;
}

Node* Parser::parseWhile() 
{
    Node* n = new Node(NODE_WHILE);
    n->add(parseExpression());
    consume(TOKEN_DO, "do");
    
    Node* body = new Node(NODE_BLOCK, "BODY");
    while (!check(TOKEN_DONE) && !isAtEnd()) 
    {
        body->add(parseStatement());
    }
    n->add(body);

    consume(TOKEN_DONE, "done lipsa");
    return n;
}