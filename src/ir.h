
#ifndef IR_H
#define IR_H

#include "ast.h"

#include <string>
#include <vector>

// Represents one Three-Address Code instruction
struct IRInstruction {
    std::string op;
    std::string result;
    std::vector<std::string> args;
};

// Generates intermediate code from the AST
class IRGenerator {
private:
    std::vector<IRInstruction> instructions;
    int tempCount = 0;

    std::string newTemp();

    std::string generateExpression(const Expr* expression);
    void generateStatement(const Stmt* statement);

public:
    std::vector<IRInstruction> generate(const Program& program);

    void printInstructions() const;
};

#endif
