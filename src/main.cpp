#include "scanner.h"
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string source = R"(
        string first = "Hello";
        string second = "World";
        string message = first + second;

        int size = length(message);
        string part = substring(message, 0, 5);
        int result = compare(first, second);

        print(message);
        print(part);
        print(result);
        print("Line one\nLine two");
        print("A tab\tbetween words");
    )";

    Scanner scanner(source);
    std::vector<Token> tokens = scanner.scanTokens();

    std::cout << "\nSTRINGPROC SCANNER TEST\n";
    std::cout << "-----------------------\n";

    for (const Token& token : tokens) {
        std::cout << tokenTypeName(token.type)
                  << " | " << token.lexeme
                  << " | Line: " << token.line
                  << " | Column: " << token.column << '\n';
    }

    return 0;
}