#include "Expression.h"
#include "Interface.h"
#include <iostream>
#include <map>

int main()
{
    /* (x+4)^(y*5)
    x = 10;
    y = 1;
    */
    Expression* firstTestEver = new Power(
        new Sum(
            new Variable("x"), new Constant(4)),
        new Product(
            new Variable("y"), new Constant(5)));
    map < string, double> map1 =
    {
        {"x", 10 },
        {"y", 1 }
    };
    cout << "Expression: " << firstTestEver->toString() << " = " << firstTestEver->evaluate(map1) << endl;

    FormulaContext formula;
    ExpressionBuilder builder;
    Start_Panel(formula);
    //builder.toString();
    //builder.getFinalExpression();
    //builder.result(formula.vars);
    return 0;
}