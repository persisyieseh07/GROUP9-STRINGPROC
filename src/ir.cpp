
#include "ir.h"

#include <iostream>
#include <sstream>

std::string IRGenerator::newTemp() {
    return "t" + std::to_string(++tempCount);
}

std::string IRGenerator::generateExpression(const Expr* expression) {

    // Handle literals
    if (const auto* literal = dynamic_cast<const LiteralExpr*>(expression)) {
        return literal->value;
    }

    // Handle variables
    if (const auto* variable = dynamic_cast<const VariableExpr*>(expression)) {
        return variable->name;
    }

    // Handle binary expressions such as string concatenation
    if (const auto* binary = dynamic_cast<const BinaryExpr*>(expression)) {
        std::string left = generateExpression(binary->left.get());
        std::string right = generateExpression(binary->right.get());

        std::string temp = newTemp();

        instructions.push_back({
            binary->op,
            temp,
            {left, right}
        });

        return temp;
    }

    // Handle function calls
    if (const auto* call = dynamic_cast<const CallExpr*>(expression)) {
        std::vector<std::string> arguments;

        for (const auto& argument : call->arguments) {
            arguments.push_back(generateExpression(argument.get()));
        }

        std::string temp = newTemp();

        instructions.push_back({
            "CALL_" + call->functionName,
            temp,
            arguments
        });

        return temp;
    }

    return "ERROR";
}

void IRGenerator::generateStatement(const Stmt* statement) {

    // Handle variable declarations
    if (const auto* declaration = dynamic_cast<const VarDeclStmt*>(statement)) {
        std::string value = generateExpression(declaration->initializer.get());

        instructions.push_back({
            "DECLARE_" + declaration->type,
            declaration->name,
            {}
        });

        instructions.push_back({
            "=",
            declaration->name,
            {value}
        });

        return;
    }

    // Handle assignments
    if (const auto* assignment = dynamic_cast<const AssignStmt*>(statement)) {
        std::string value = generateExpression(assignment->value.get());

        instructions.push_back({
            "=",
            assignment->name,
            {value}
        });

        return;
    }

    // Handle print statements
    if (const auto* print = dynamic_cast<const PrintStmt*>(statement)) {
        std::string value = generateExpression(print->expression.get());

        instructions.push_back({
            "PRINT",
            "",
            {value}
        });
    }
}

std::vector<IRInstruction> IRGenerator::generate(const Program& program) {
    instructions.clear();
    tempCount = 0;

    for (const auto& statement : program.statements) {
        generateStatement(statement.get());
    }

    return instructions;
}

void IRGenerator::printInstructions() const {
    std::cout << "\nTHREE-ADDRESS CODE\n";
    std::cout << "------------------\n";

    for (const auto& instruction : instructions) {

        if (instruction.op == "PRINT") {
            std::cout << "PRINT " << instruction.args[0] << '\n';
        }
        else if (instruction.op.rfind("DECLARE_", 0) == 0) {
            std::cout << instruction.op.substr(8)
                      << " " << instruction.result << '\n';
        }
        else if (instruction.op.rfind("CALL_", 0) == 0) {
            std::cout << instruction.result << " = "
                      << instruction.op.substr(5) << "(";

            for (std::size_t i = 0; i < instruction.args.size(); i++) {
                if (i > 0) std::cout << ", ";
                std::cout << instruction.args[i];
            }

            std::cout << ")\n";
        }
        else if (instruction.op == "=") {
            std::cout << instruction.result << " = "
                      << instruction.args[0] << '\n';
        }
        else {
            std::cout << instruction.result << " = "
                      << instruction.args[0] << " "
                      << instruction.op << " "
                      << instruction.args[1] << '\n';
        }
    }
}
