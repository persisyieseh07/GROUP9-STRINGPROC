
#ifndef AST_H
#define AST_H

#include <memory>
#include <string>
#include <vector>

// Base class for all expressions
struct Expr {
    virtual ~Expr() = default;
};

// String or integer literal
struct LiteralExpr : Expr {
    std::string value;
    bool isString;

    LiteralExpr(const std::string& value, bool isString)
        : value(value), isString(isString) {}
};

// Variable reference
struct VariableExpr : Expr {
    std::string name;

    explicit VariableExpr(const std::string& name)
        : name(name) {}
};

// Addition or string concatenation
struct BinaryExpr : Expr {
    std::unique_ptr<Expr> left;
    std::string op;
    std::unique_ptr<Expr> right;

    BinaryExpr(std::unique_ptr<Expr> left,
               const std::string& op,
               std::unique_ptr<Expr> right)
        : left(std::move(left)), op(op), right(std::move(right)) {}
};

// Function call
struct CallExpr : Expr {
    std::string functionName;
    std::vector<std::unique_ptr<Expr>> arguments;

    CallExpr(const std::string& name,
             std::vector<std::unique_ptr<Expr>> arguments)
        : functionName(name), arguments(std::move(arguments)) {}
};

// Base class for statements
struct Stmt {
    virtual ~Stmt() = default;
};

// Variable declaration
struct VarDeclStmt : Stmt {
    std::string type;
    std::string name;
    std::unique_ptr<Expr> initializer;

    VarDeclStmt(const std::string& type,
                const std::string& name,
                std::unique_ptr<Expr> initializer)
        : type(type), name(name), initializer(std::move(initializer)) {}
};

// Variable assignment
struct AssignStmt : Stmt {
    std::string name;
    std::unique_ptr<Expr> value;

    AssignStmt(const std::string& name, std::unique_ptr<Expr> value)
        : name(name), value(std::move(value)) {}
};

// Print statement
struct PrintStmt : Stmt {
    std::unique_ptr<Expr> expression;

    explicit PrintStmt(std::unique_ptr<Expr> expression)
        : expression(std::move(expression)) {}
};

// Complete program
struct Program {
    std::vector<std::unique_ptr<Stmt>> statements;
};

#endif
