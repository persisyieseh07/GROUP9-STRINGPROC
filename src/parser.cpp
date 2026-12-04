
#include "parser.h"

#include <utility>

Parser::Parser(const std::vector<Token>& inputTokens)
    : tokens(inputTokens) {}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
}

Token Parser::peek() const {
    return tokens[current];
}

Token Parser::previous() const {
    return tokens[current - 1];
}

Token Parser::advance() {
    if (!isAtEnd()) {
        current++;
    }
    return previous();
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return type == TokenType::END_OF_FILE;
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) return advance();

    throw std::runtime_error(
        "Syntax error at line " + std::to_string(peek().line) +
        ", column " + std::to_string(peek().column) +
        ": " + message
    );
}

Program Parser::parse() {
    Program program;

    while (!isAtEnd()) {
        program.statements.push_back(declaration());
    }

    return program;
}

std::unique_ptr<Stmt> Parser::declaration() {
    if (match(TokenType::KW_STRING)) {
        current--;
        return variableDeclaration();
    }

    if (match(TokenType::KW_INT)) {
        current--;
        return variableDeclaration();
    }

    return statement();
}

std::unique_ptr<Stmt> Parser::variableDeclaration() {
    std::string type;

    if (match(TokenType::KW_STRING)) {
        type = "string";
    } else if (match(TokenType::KW_INT)) {
        type = "int";
    } else {
        throw std::runtime_error("Expected a variable type.");
    }

    Token name = consume(
        TokenType::IDENTIFIER,
        "Expected a variable name."
    );

    consume(TokenType::ASSIGN, "Expected '=' after variable name.");

    std::unique_ptr<Expr> initializer = expression();

    consume(TokenType::SEMICOLON, "Expected ';' after declaration.");

    return std::make_unique<VarDeclStmt>(
        type, name.lexeme, std::move(initializer)
    );
}

std::unique_ptr<Stmt> Parser::statement() {
    if (match(TokenType::KW_PRINT)) {
        return printStatement();
    }

    if (match(TokenType::IDENTIFIER)) {
        current--;
        return assignment();
    }

    throw std::runtime_error(
        "Unexpected token at line " + std::to_string(peek().line)
    );
}

std::unique_ptr<Stmt> Parser::assignment() {
    Token name = consume(
        TokenType::IDENTIFIER,
        "Expected a variable name."
    );

    consume(TokenType::ASSIGN, "Expected '=' in assignment.");

    std::unique_ptr<Expr> value = expression();

    consume(TokenType::SEMICOLON, "Expected ';' after assignment.");

    return std::make_unique<AssignStmt>(
        name.lexeme, std::move(value)
    );
}

std::unique_ptr<Stmt> Parser::printStatement() {
    consume(TokenType::LEFT_PAREN, "Expected '(' after print.");

    std::unique_ptr<Expr> value = expression();

    consume(TokenType::RIGHT_PAREN, "Expected ')' after expression.");
    consume(TokenType::SEMICOLON, "Expected ';' after print statement.");

    return std::make_unique<PrintStmt>(std::move(value));
}

std::unique_ptr<Expr> Parser::expression() {
    return term();
}

std::unique_ptr<Expr> Parser::term() {
    std::unique_ptr<Expr> expr = primary();

    while (match(TokenType::PLUS)) {
        std::string op = previous().lexeme;
        std::unique_ptr<Expr> right = primary();

        expr = std::make_unique<BinaryExpr>(
            std::move(expr), op, std::move(right)
        );
    }

    return expr;
}

std::unique_ptr<Expr> Parser::primary() {
    if (match(TokenType::STRING_LITERAL)) {
        return std::make_unique<LiteralExpr>(
            previous().lexeme, true
        );
    }

    if (match(TokenType::INTEGER)) {
        return std::make_unique<LiteralExpr>(
            previous().lexeme, false
        );
    }

    if (match(TokenType::IDENTIFIER)) {
        return std::make_unique<VariableExpr>(
            previous().lexeme
        );
    }

    if (match(TokenType::KW_LENGTH) ||
        match(TokenType::KW_SUBSTRING) ||
        match(TokenType::KW_COMPARE)) {
        current--;
        return functionCall();
    }

    if (match(TokenType::LEFT_PAREN)) {
        std::unique_ptr<Expr> expr = expression();

        consume(
            TokenType::RIGHT_PAREN,
            "Expected ')' after expression."
        );

        return expr;
    }

    throw std::runtime_error(
        "Expected an expression at line " +
        std::to_string(peek().line)
    );
}

std::unique_ptr<Expr> Parser::functionCall() {
    Token function = advance();

    consume(
        TokenType::LEFT_PAREN,
        "Expected '(' after function name."
    );

    std::vector<std::unique_ptr<Expr>> arguments;

    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            arguments.push_back(expression());
        } while (match(TokenType::COMMA));
    }

    consume(
        TokenType::RIGHT_PAREN,
        "Expected ')' after function arguments."
    );

    return std::make_unique<CallExpr>(
        function.lexeme, std::move(arguments)
    );
}
