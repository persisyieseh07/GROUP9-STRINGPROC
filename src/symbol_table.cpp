
#include "symbol_table.h"

bool SymbolTable::declare(
    const std::string& name,
    const std::string& type
) {
    if (exists(name)) {
        return false;
    }

    symbols[name] = {name, type};
    return true;
}

bool SymbolTable::exists(const std::string& name) const {
    return symbols.find(name) != symbols.end();
}

std::string SymbolTable::getType(const std::string& name) const {
    auto found = symbols.find(name);

    if (found == symbols.end()) {
        return "";
    }

    return found->second.type;
}

std::size_t SymbolTable::size() const {
    return symbols.size();
}

void SymbolTable::clear() {
    symbols.clear();
}
