
#include "semantic.h"

#include <iostream>
#include <vector>
#include <string>

void SemanticAnalyzer::reportError(const std::string& message) {
    hasErrors = true;
    std::cerr << "Semantic error: " << message << '\n';
}

std::string SemanticAnalyzer::analyzeExpression(const Expr* expression) {

    // Check literal expressions
    if (const auto* literal = dynamic_cast<const LiteralExpr*>(expression)) {
        return literal->isString ? "string" : "int";
    }

    // Check variable references
    if (const auto* variable = dynamic_cast<const VariableExpr*>(expression)) {
        if (!symbolTable.exists(variable->name)) {
            reportError("Variable '" + variable->name + "' is not declared.");
            return "error";
        }

        return symbolTable.getType(variable->name);
    }

    // Check binary expressions
    if (const auto* binary = dynamic_cast<const BinaryExpr*>(expression)) {
        std::string leftType = analyzeExpression(binary->left.get());
        std::string rightType = analyzeExpression(binary->right.get());

        if (leftType == "error" || rightType == "error") {
            return "error";
        }

        if (binary->op == "+" &&
            leftType == "string" &&
            rightType == "string") {
            return "string";
        }

        reportError("The '+' operator currently supports string concatenation only.");
        return "error";
    }

    // Check function calls
    if (const auto* call = dynamic_cast<const CallExpr*>(expression)) {
        std::vector<std::string> argumentTypes;

        for (const auto& argument : call->arguments) {
            argumentTypes.push_back(analyzeExpression(argument.get()));
        }

        for (const auto& type : argumentTypes) {
            if (type == "error") {
                return "error";
            }
        }

        if (call->functionName == "length") {
            if (argumentTypes.size() == 1 &&
                argumentTypes[0] == "string") {
                return "int";
            }

            reportError("length() requires exactly one string argument.");
            return "error";
        }

        if (call->functionName == "substring") {
            if (argumentTypes.size() == 3 &&
                argumentTypes[0] == "string" &&
                argumentTypes[1] == "int" &&
                argumentTypes[2] == "int") {
                return "string";
            }

            reportError("substring() requires a string and two integers.");
            return "error";
        }

        if (call->functionName == "compare") {
            if (argumentTypes.size() == 2 &&
                argumentTypes[0] == "string" &&
                argumentTypes[1] == "string") {
                return "int";
            }

            reportError("compare() requires exactly two string arguments.");
            return "error";
        }

        reportError("Unknown function '" + call->functionName + "'.");
        return "error";
    }

    reportError("Unknown expression type.");
    return "error";
}

// Analyse statements
void SemanticAnalyzer::analyzeStatement(const Stmt* statement) {

    // Variable declaration
    if (const auto* declaration = dynamic_cast<const VarDeclStmt*>(statement)) {

        if (symbolTable.exists(declaration->name)) {
            reportError("Variable '" + declaration->name + "' is already declared.");
            return;
        }

        std::string valueType =
            analyzeExpression(declaration->initializer.get());

        if (valueType != "error" && valueType != declaration->type) {
            reportError("Cannot assign " + valueType +
                        " to variable '" + declaration->name +
                        "' of type " + declaration->type + ".");
            return;
        }

        if (valueType != "error") {
            symbolTable.declare(declaration->name, declaration->type);
        }

        return;
    }

    // Variable assignment
    if (const auto* assignment = dynamic_cast<const AssignStmt*>(statement)) {

        if (!symbolTable.exists(assignment->name)) {
            reportError("Variable '" + assignment->name + "' is not declared.");
            return;
        }

        std::string valueType =
            analyzeExpression(assignment->value.get());

        std::string variableType =
            symbolTable.getType(assignment->name);

        if (valueType != "error" && valueType != variableType) {
            reportError("Type mismatch in assignment to '" +
                        assignment->name + "'.");
        }

        return;
    }

    // Print statement
    if (const auto* print = dynamic_cast<const PrintStmt*>(statement)) {
        analyzeExpression(print->expression.get());
    }
}

// Run semantic analysis on the complete program
bool SemanticAnalyzer::analyze(const Program& program) {
    hasErrors = false;
    symbolTable.clear();

    for (const auto& statement : program.statements) {
        analyzeStatement(statement.get());
    }

    return !hasErrors;
}

// Return the symbol table
const SymbolTable& SemanticAnalyzer::getSymbolTable() const {
    return symbolTable;
}
