
#ifndef VM_H
#define VM_H

#include "codegen.h"

#include <map>
#include <string>
#include <variant>
#include <vector>

class VirtualMachine {
private:
    using Value = std::variant<std::string, int>;

    std::vector<Value> stack;
    std::map<std::string, Value> variables;

    void push(Value value);
    Value pop();
    Value getVariable(const std::string& name);

public:
    void execute(const std::vector<TargetInstruction>& instructions);
};

#endif
