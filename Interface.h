#pragma once

#include "Expression.h"
// #include "Interface.cpp"
#include <map>
#include <string>
using namespace std;

struct FormulaContext 
{
    ExpressionBuilder builder;
    map<std::string, double> vars; // для збереження змінних

    void result() const 
    {
        builder.getFinalExpression();
        std::cout << " = ";
        builder.result(vars); // передає map у evaluate
    }

    void printVar() const 
    {
        for (const auto& pair : vars) 
        {
            cout << pair.first << " = " << pair.second << " |" << "\t";
        }
    }
};

Expression* parseInput(const std::string& input, std::string* content, FormulaContext& formula);
FormulaContext& Expression_interface(int* choise, std::string* content, FormulaContext& formula);
void Start_Panel(FormulaContext& formula);

class Expression;
class ExpressionBuilder;