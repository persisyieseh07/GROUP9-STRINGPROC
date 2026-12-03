
#ifndef SCANNER_H
#define SCANNER_H

#include <string>
#include <vector>

enum class TokenType {
    END_OF_FILE,
    IDENTIFIER,
    INTEGER,
    STRING_LITERAL,
    CHAR_LITERAL,

    KW_STRING,
    KW_INT,
    KW_PRINT,
    KW_LENGTH,
    KW_SUBSTRING,
    KW_COMPARE,

    PLUS,
    MINUS,
    STAR,
    SLASH,
    ASSIGN,
    EQUAL,
    NOT_EQUAL,
    LESS,
    GREATER,
    LESS_EQUAL,
    GREATER_EQUAL,

    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    COMMA,
    SEMICOLON,

    INVALID
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};

class Scanner {
private:
    std::string source;
    std::vector<Token> tokens;

    std::size_t start = 0;
    std::size_t current = 0;

    int line = 1;
    int column = 1;
    int startLine = 1;
    int startColumn = 1;

    bool isAtEnd() const;
    char advance();
    char peek() const;
    char peekNext() const;
    bool match(char expected);

    void addToken(TokenType type);
    void scanToken();
    void scanString();
    void scanChar();
    void scanNumber();
    void scanIdentifier();

    void skipWhitespace();

    static bool isDigit(char c);
    static bool isAlpha(char c);
    static bool isAlphaNumeric(char c);

public:
    explicit Scanner(const std::string& sourceCode);
    std::vector<Token> scanTokens();
};

std::string tokenTypeName(TokenType type);

#endif
