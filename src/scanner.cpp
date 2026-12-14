
#include "scanner.h"

#include <cctype>
#include <iostream>
#include <unordered_map>
#include <stdexcept>
#include <string>

Scanner::Scanner(const std::string& sourceCode)
    : source(sourceCode) {}

bool Scanner::isAtEnd() const {
    return current >= source.length();
}

char Scanner::advance() {
    char c = source[current++];

    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }

    return c;
}

char Scanner::peek() const {
    if (isAtEnd()) return '\0';
    return source[current];
}

char Scanner::peekNext() const {
    if (current + 1 >= source.length()) return '\0';
    return source[current + 1];
}

bool Scanner::match(char expected) {
    if (isAtEnd() || source[current] != expected) {
        return false;
    }

    advance();
    return true;
}

bool Scanner::isDigit(char c) {
    return std::isdigit(static_cast<unsigned char>(c));
}

bool Scanner::isAlpha(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool Scanner::isAlphaNumeric(char c) {
    return isAlpha(c) || isDigit(c);
}

void Scanner::addToken(TokenType type) {
    tokens.push_back({
        type,
        source.substr(start, current - start),
        startLine,
        startColumn
    });
}

void Scanner::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();

        if (c == ' ' || c == '\r' || c == '\t' || c == '\n') {
            advance();
        } else if (c == '/' && peekNext() == '/') {
            while (!isAtEnd() && peek() != '\n') {
                advance();
            }
        } else {
            break;
        }
    }
}

void Scanner::scanNumber() {
    while (isDigit(peek())) {
        advance();
    }

    addToken(TokenType::INTEGER);
}

void Scanner::scanIdentifier() {
    while (isAlphaNumeric(peek())) {
        advance();
    }

    std::string word = source.substr(start, current - start);

    static const std::unordered_map<std::string, TokenType> keywords = {
        {"string", TokenType::KW_STRING},
        {"int", TokenType::KW_INT},
        {"print", TokenType::KW_PRINT},
        {"length", TokenType::KW_LENGTH},
        {"substring", TokenType::KW_SUBSTRING},
        {"compare", TokenType::KW_COMPARE}
    };

    auto found = keywords.find(word);

    if (found != keywords.end()) {
        addToken(found->second);
    } else {
        addToken(TokenType::IDENTIFIER);
    }
}

void Scanner::scanString() {
    while (!isAtEnd() && peek() != '"') {

        if (peek() == '\n') {
            throw std::runtime_error(
                "Lexical error at line " + std::to_string(line) +
                ", column " + std::to_string(column) +
                ": unterminated string literal"
            );
        }

        if (peek() == '\\') {
            advance();

            if (isAtEnd()) {
                break;
            }

            char escaped = advance();

            if (escaped != 'n' && escaped != 't' &&
                escaped != 'r' && escaped != '\\' &&
                escaped != '"') {

                throw std::runtime_error(
                    "Lexical error at line " + std::to_string(line) +
                    ", column " + std::to_string(column) +
                    ": invalid escape sequence"
                );
            }
        } else {
            advance();
        }
    }

    if (isAtEnd()) {
        throw std::runtime_error(
            "Lexical error at line " + std::to_string(startLine) +
            ", column " + std::to_string(startColumn) +
            ": unterminated string literal"
        );
    }

    advance();
    addToken(TokenType::STRING_LITERAL);
}

void Scanner::scanChar() {
    if (isAtEnd() || peek() == '\n') {
        throw std::runtime_error(
            "Lexical error at line " + std::to_string(startLine) +
            ", column " + std::to_string(startColumn) +
            ": unterminated character literal"
        );
    }

    if (peek() == '\\') {
        advance();

        if (isAtEnd()) {
            throw std::runtime_error(
                "Lexical error: incomplete character escape"
            );
        }

        char escaped = advance();

        if (escaped != 'n' && escaped != 't' &&
            escaped != 'r' && escaped != '\\' &&
            escaped != '\'') {

            throw std::runtime_error(
                "Lexical error at line " + std::to_string(line) +
                ", column " + std::to_string(column) +
                ": invalid character escape"
            );
        }
    } else {
        advance();
    }

    if (peek() != '\'') {
        throw std::runtime_error(
            "Lexical error at line " + std::to_string(line) +
            ", column " + std::to_string(column) +
            ": character literal must contain one character"
        );
    }

    advance();
    addToken(TokenType::CHAR_LITERAL);
}

void Scanner::scanToken() {
    char c = advance();

    switch (c) {
        case '+': addToken(TokenType::PLUS); break;
        case '-': addToken(TokenType::MINUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '/': addToken(TokenType::SLASH); break;
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '{': addToken(TokenType::LEFT_BRACE); break;
        case '}': addToken(TokenType::RIGHT_BRACE); break;
        case ',': addToken(TokenType::COMMA); break;
        case ';': addToken(TokenType::SEMICOLON); break;

        case '=':
            addToken(match('=') ? TokenType::EQUAL : TokenType::ASSIGN);
            break;

        case '!':
    if (match('=')) {
        addToken(TokenType::NOT_EQUAL);
    } else {
        throw std::runtime_error(
            "Lexical error at line " + std::to_string(startLine) +
            ", column " + std::to_string(startColumn) +
            ": unexpected character '!'; did you mean '!='?"
        );
    }
    break;

        case '<':
            addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
            break;

        case '>':
            addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
            break;

        case '"':
            scanString();
            break;

        case '\'':
            scanChar();
            break;

        default:
            if (isDigit(c)) {
                scanNumber();
            } else if (isAlpha(c)) {
                scanIdentifier();
            } else {
                throw std::runtime_error(
                    "Lexical error at line " + std::to_string(startLine) +
                    ", column " + std::to_string(startColumn) +
                    ": unexpected character '" + c + "'"
                );
            }
    }
}

std::vector<Token> Scanner::scanTokens() {
    while (!isAtEnd()) {
        skipWhitespace();

        if (isAtEnd()) break;

        start = current;
        startLine = line;
        startColumn = column;

        scanToken();
    }

    tokens.push_back({
        TokenType::END_OF_FILE,
        "",
        line,
        column
    });

    return tokens;
}

std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::END_OF_FILE: return "EOF";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::INTEGER: return "INTEGER";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL";
        case TokenType::CHAR_LITERAL: return "CHAR_LITERAL";
        case TokenType::KW_STRING: return "STRING";
        case TokenType::KW_INT: return "INT";
        case TokenType::KW_PRINT: return "PRINT";
        case TokenType::KW_LENGTH: return "LENGTH";
        case TokenType::KW_SUBSTRING: return "SUBSTRING";
        case TokenType::KW_COMPARE: return "COMPARE";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::NOT_EQUAL: return "NOT_EQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::GREATER: return "GREATER";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::LEFT_BRACE: return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE: return "RIGHT_BRACE";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::INVALID: return "INVALID";
    }

    return "UNKNOWN";
}
