
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>

struct Symbol {
    std::string name;
    std::string type;
};

class SymbolTable {
private:
    std::unordered_map<std::string, Symbol> symbols;

public:
    // Add a new variable to the symbol table
    bool declare(const std::string& name, const std::string& type);

    // Check whether a variable exists
    bool exists(const std::string& name) const;

    // Get the type of a variable
    std::string getType(const std::string& name) const;

    // Get the number of declared variables
    std::size_t size() const;

    // Clear all stored variables
    void clear();
};
#endif  // SYMBOL_TABLE_H
