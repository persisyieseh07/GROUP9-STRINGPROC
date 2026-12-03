
#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symbol_table.h"

#include <string>
#include <memory>

class SemanticAnalyzer {
private:
    SymbolTable symbolTable;
    bool hasErrors = false;

    void analyzeStatement(const Stmt* statement);
    std::string analyzeExpression(const Expr* expression);

    void reportError(const std::string& message);

public:
    bool analyze(const Program& program);

    const SymbolTable& getSymbolTable() const;
};

#endif
