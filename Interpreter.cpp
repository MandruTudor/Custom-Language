#include "Interpreter.h"
#include <iostream>

Interpreter::Interpreter() 
{
    globals = new Environment();
    environment = globals;
}

void Interpreter::interpret(Node* root) 
{
    try 
    { 
        execute(root); 
    }
    catch (ReturnException& e) {}
}

void Interpreter::execute(Node* node) 
{
    if (!node) return;
    switch(node->type) 
    {
        case NODE_BLOCK: 
        {
            Environment* prev = environment;
            environment = new Environment(prev); 
            for(auto c : node->children) execute(c);
            environment = prev; 
            break;
        }
        case NODE_VAR_DECL: 
        {
            Value val;
            if(!node->children.empty()) val = evaluate(node->children[0]);
            environment->define(node->value, val);
            break;
        }
        case NODE_ASSIGN: 
        {
            Value val = evaluate(node->children[1]);
            Node* target = node->children[0];
            if (target->type == NODE_VAR) 
            {
                environment->assign(target->value, val);
            } 
            else if (target->type == NODE_MEMBER) 
            {
                Value obj = evaluate(target->children[0]);
                obj.members[target->value] = val; 
                if (target->children[0]->type == NODE_VAR)
                     environment->assign(target->children[0]->value, obj);
            } 
            else if (target->type == NODE_INDEX) 
            {
                Node* arrNode = target->children[0];
                Value arr = evaluate(arrNode);
                Value idx = evaluate(target->children[1]);
                if (arr.type == Value::V_ARRAY && idx.type == Value::V_INT) 
                {
                    if (idx.iVal >= 0 && idx.iVal < arr.arrayVal.size()) 
                    {
                        arr.arrayVal[idx.iVal] = val;
                        if (arrNode->type == NODE_VAR) environment->assign(arrNode->value, arr);
                    }
                }
            }
            break;
        }
        case NODE_IF: 
        {
            if (evaluate(node->children[0]).isTrue()) execute(node->children[1]);
            else if (node->children.size() > 2) execute(node->children[2]);
            break;
        }
        case NODE_WHILE: 
        {
            while(evaluate(node->children[0]).isTrue()) execute(node->children[1]);
            break;
        }
        case NODE_FUNC_DEF: functions[node->value] = node; break;
        case NODE_STRUCT_DEF: structs[node->value] = node; break;
        case NODE_RETURN: throw ReturnException{ evaluate(node->children[0]) };
        case NODE_EXIT: exit(0);
        case NODE_PRINT: 
        {
            for (Node* arg : node->children) 
            {
                Value v = evaluate(arg);
                if(v.type==Value::V_INT) std::cout << v.iVal;
                else if(v.type==Value::V_REAL) std::cout << v.rVal;
                else if(v.type==Value::V_STR) std::cout << v.sVal;
                else if(v.type==Value::V_STRUCT) std::cout << "[Struct]";
                else if(v.type==Value::V_ARRAY) 
                {
                    std::cout << "[";
                    for(size_t i=0; i<v.arrayVal.size(); ++i) 
                    {
                        Value e = v.arrayVal[i];
                        if(e.type==Value::V_INT) std::cout << e.iVal;
                        else if(e.type==Value::V_STR) std::cout << "'" << e.sVal << "'";
                        if(i < v.arrayVal.size()-1) std::cout << ", ";
                    }
                    std::cout << "]";
                }
            }
            break;
        }
        default: evaluate(node); 
    }
}

Value Interpreter::evaluate(Node* node) 
{
    if (!node) return Value();
    
    switch(node->type) 
    {
        case NODE_INT: return Value(std::stoi(node->value));
        case NODE_REAL: return Value(std::stod(node->value));
        case NODE_STR: 
        { 
            std::string s = node->value; 
            if(s == "\\n") return Value(std::string("\n"));
            return Value(s); 
        }
        case NODE_VAR: return environment->get(node->value);
        
        case NODE_ARRAY: 
        {
            std::vector<Value> elems;
            for(Node* c : node->children) elems.push_back(evaluate(c));
            return Value(elems);
        }

        case NODE_INDEX: 
        {
            Value arr = evaluate(node->children[0]);
            Value idx = evaluate(node->children[1]);
            if(arr.type == Value::V_ARRAY && idx.type == Value::V_INT) 
            {
                if(idx.iVal >= 0 && idx.iVal < arr.arrayVal.size())
                    return arr.arrayVal[idx.iVal];
                std::cout << "Eroare index array\n"; exit(1);
            }
            std::cout << "Nu e array\n"; exit(1);
        }

        case NODE_OP: 
        {
            Value l = evaluate(node->children[0]);
            Value r = evaluate(node->children[1]);
            std::string op = node->value;
            if(op=="+") 
            {
                if(l.type==Value::V_STR || r.type==Value::V_STR) 
                    return Value((l.type==Value::V_STR?l.sVal:std::to_string(l.iVal)) + 
                                 (r.type==Value::V_STR?r.sVal:std::to_string(r.iVal)));
                return Value(l.iVal + r.iVal);
            }
            if(op=="-") return Value(l.iVal - r.iVal);
            if(op=="*") return Value(l.iVal * r.iVal);
            if(op=="/") return Value(l.iVal / (r.iVal ? r.iVal : 1));
            if(op=="<") return Value(l.iVal < r.iVal ? 1 : 0);
            if(op==">") return Value(l.iVal > r.iVal ? 1 : 0);
            if(op=="==") return Value(l.iVal == r.iVal ? 1 : 0);
            if(op=="<=") return Value(l.iVal <= r.iVal ? 1 : 0);
            return Value(0);
        }
        
        case NODE_CALL: return callFunction(node);
        case NODE_MATCH: 
        {
            Value check = evaluate(node->children[0]);
            for(size_t i=1; i<node->children.size(); i++) 
            {
                Node* caze = node->children[i];
                Node* pattern = caze->children[0];
                bool match = false;
                if (pattern->value == "_") match = true; 
                else 
                {
                    Value pVal = evaluate(pattern);
                    if (pVal.iVal == check.iVal) match = true; 
                }
                if (match) 
                { 
                    execute(caze->children[1]); 
                    return Value(); 
                }
            }
            return Value();
        }
        case NODE_MEMBER: 
        {
            Value obj = evaluate(node->children[0]);
            return obj.members[node->value];
        }
        default: return Value();
    }
}

Value Interpreter::callFunction(Node* callNode) 
{
    Node* funcNameNode = callNode->children[0];
    
    if (funcNameNode->type == NODE_MEMBER) 
    {
        Node* objNode = funcNameNode->children[0];
        Value obj = evaluate(objNode);
        std::string method = funcNameNode->value;

        if (obj.type == Value::V_ARRAY) 
        {
            if (method == "push") 
            {
                Value arg = evaluate(callNode->children[1]);
                obj.arrayVal.push_back(arg);
                if (objNode->type == NODE_VAR) environment->assign(objNode->value, obj);
                return Value();
            }
            else if (method == "pop") 
            {
                if (!obj.arrayVal.empty()) 
                {
                    obj.arrayVal.erase(obj.arrayVal.begin());
                    if (objNode->type == NODE_VAR) environment->assign(objNode->value, obj);
                }
                return Value();
            }
            else if (method == "top") 
            {
                if (!obj.arrayVal.empty()) return obj.arrayVal.front();
                return Value();
            }
            else if (method == "len") 
            {
                return Value((int)obj.arrayVal.size());
            }
        }
    }

    std::string name = funcNameNode->value;
    
    if (functions.count(name)) 
    {
        Node* def = functions[name];
        Environment* funcEnv = new Environment(globals); 
        for (size_t i = 1; i < callNode->children.size(); i++) 
        {
            Value v = evaluate(callNode->children[i]);
            Node* param = def->children[i - 1];
            funcEnv->define(param->value, v);
        }
        Environment* old = environment;
        environment = funcEnv;
        Value ret = Value();
        try 
        { 
            execute(def->children.back()); 
        } 
        catch (ReturnException& e) 
        { 
            ret = e.val; 
        }
        environment = old; delete funcEnv;
        return ret;
    } 
    else if (structs.count(name)) 
    {
        Value inst; inst.type = Value::V_STRUCT; return inst;
    }
    std::cout << "Functie inexistenta: " << name << "\n";
    exit(1);
}