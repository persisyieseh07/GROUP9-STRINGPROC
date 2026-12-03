
#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"
#include "ast.h"

#include <memory>
#include <vector>
#include <stdexcept>
#include <string>

class Parser {
private:
    std::vector<Token> tokens;
    std::size_t current = 0;

    bool isAtEnd() const;
    Token peek() const;
    Token previous() const;
    Token advance();

    bool check(TokenType type) const;
    bool match(TokenType type);

    Token consume(TokenType type, const std::string& message);

    std::unique_ptr<Stmt> declaration();
    std::unique_ptr<Stmt> statement();

    std::unique_ptr<Stmt> variableDeclaration();
    std::unique_ptr<Stmt> assignment();
    std::unique_ptr<Stmt> printStatement();

    std::unique_ptr<Expr> expression();
    std::unique_ptr<Expr> term();
    std::unique_ptr<Expr> primary();

    std::unique_ptr<Expr> functionCall();

public:
    explicit Parser(const std::vector<Token>& tokens);

    Program parse();
};

#endif
