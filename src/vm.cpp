
#include "vm.h"

#include <iostream>
#include <stdexcept>
#include <algorithm>

void VirtualMachine::push(Value value) {
    stack.push_back(value);
}

VirtualMachine::Value VirtualMachine::pop() {
    if (stack.empty()) {
        throw std::runtime_error("Virtual machine stack underflow.");
    }

    Value value = stack.back();
    stack.pop_back();
    return value;
}

VirtualMachine::Value VirtualMachine::getVariable(
    const std::string& name
) {
    auto it = variables.find(name);

    if (it == variables.end()) {
        throw std::runtime_error("Undefined variable: " + name);
    }

    return it->second;
}

void VirtualMachine::execute(
    const std::vector<TargetInstruction>& instructions
) {
    stack.clear();
    variables.clear();

    for (const auto& instruction : instructions) {

        if (instruction.opcode == "DECLARE_STRING") {
            variables[instruction.operand] = std::string("");
        }

        else if (instruction.opcode == "DECLARE_INT") {
            variables[instruction.operand] = 0;
        }

       
else if (instruction.opcode == "PUSH_STRING") {
    const std::string& value = instruction.operand;

    std::string raw = value.substr(1, value.size() - 2);
    std::string decoded;

    for (size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] == '\\' && i + 1 < raw.size()) {
            char next = raw[++i];

            switch (next) {
                case 'n':
                    decoded += '\n';
                    break;
                case 't':
                    decoded += '\t';
                    break;
                case 'r':
                    decoded += '\r';
                    break;
                case '\\':
                    decoded += '\\';
                    break;
                case '"':
                    decoded += '"';
                    break;
                default:
                    decoded += '\\';
                    decoded += next;
                    break;
            }
        } else {
            decoded += raw[i];
        }
    }

    push(decoded);
}


        else if (instruction.opcode == "PUSH_INT") {
            push(std::stoi(instruction.operand));
        }

        else if (instruction.opcode == "LOAD") {
            push(getVariable(instruction.operand));
        }

        else if (instruction.opcode == "STORE") {
            variables[instruction.operand] = pop();
        }

        else if (instruction.opcode == "CONCAT") {
            std::string right = std::get<std::string>(pop());
            std::string left = std::get<std::string>(pop());

            push(left + right);
        }

        else if (instruction.opcode == "CALL_LENGTH") {
            std::string value = std::get<std::string>(pop());

            push(static_cast<int>(value.length()));
        }

        else if (instruction.opcode == "CALL_SUBSTRING") {
            int length = std::get<int>(pop());
            int start = std::get<int>(pop());
            std::string value = std::get<std::string>(pop());

            if (start < 0 || length < 0 ||
                static_cast<std::size_t>(start) > value.size()) {
                throw std::runtime_error("Invalid substring arguments.");
            }

            push(value.substr(
                static_cast<std::size_t>(start),
                static_cast<std::size_t>(length)
            ));
        }

        else if (instruction.opcode == "CALL_COMPARE") {
            std::string right = std::get<std::string>(pop());
            std::string left = std::get<std::string>(pop());

            int result = 0;

            if (left < right) {
                result = -1;
            } else if (left > right) {
                result = 1;
            }

            push(result);
        }

        else if (instruction.opcode == "PRINT") {
            Value value = pop();

            if (std::holds_alternative<std::string>(value)) {
                std::cout << std::get<std::string>(value) << '\n';
            } else {
                std::cout << std::get<int>(value) << '\n';
            }
        }

        else {
            throw std::runtime_error(
                "Unknown instruction: " + instruction.opcode
            );
        }
    }

    if (!stack.empty()) {
        throw std::runtime_error(
            "Virtual machine finished with an unbalanced stack."
        );
    }
}
