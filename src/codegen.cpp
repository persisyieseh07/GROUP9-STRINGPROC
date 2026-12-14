
#include "codegen.h"

#include <iostream>
#include <cctype>
#include <string>
#include <vector>

void CodeGenerator::generateValue(const std::string& value) {
    if (value.empty()) {
        return;
    }

    // String literal
    if (value.front() == '"' && value.back() == '"') {
        targetCode.push_back({"PUSH_STRING", value});
        return;
    }

    // Integer literal
    bool isInteger = true;
    std::size_t start = (value.front() == '-') ? 1 : 0;

    if (start == value.size()) {
        isInteger = false;
    }

    for (std::size_t i = start; i < value.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(value[i]))) {
            isInteger = false;
            break;
        }
    }

    if (isInteger) {
        targetCode.push_back({"PUSH_INT", value});
    } else {
        targetCode.push_back({"LOAD", value});
    }
}

std::vector<TargetInstruction> CodeGenerator::generate(
    const std::vector<IRInstruction>& instructions
) {
    targetCode.clear();

    for (const auto& instruction : instructions) {

        if (instruction.op == "DECLARE_string") {
            targetCode.push_back({"DECLARE_STRING", instruction.result});
        }

        else if (instruction.op == "DECLARE_int") {
            targetCode.push_back({"DECLARE_INT", instruction.result});
        }

        else if (instruction.op == "=" &&
                 instruction.args.size() == 1) {
            generateValue(instruction.args[0]);
            targetCode.push_back({"STORE", instruction.result});
        }

        else if (instruction.op == "+" &&
                 instruction.args.size() == 2) {
            generateValue(instruction.args[0]);
            generateValue(instruction.args[1]);
            targetCode.push_back({"CONCAT", ""});
            targetCode.push_back({"STORE", instruction.result});
        }

        else if (instruction.op == "CALL_length") {
            generateValue(instruction.args[0]);
            targetCode.push_back({"CALL_LENGTH", ""});
            targetCode.push_back({"STORE", instruction.result});
        }

        else if (instruction.op == "CALL_substring") {
            for (const auto& argument : instruction.args) {
                generateValue(argument);
            }

            targetCode.push_back({"CALL_SUBSTRING", ""});
            targetCode.push_back({"STORE", instruction.result});
        }

        else if (instruction.op == "CALL_compare") {
            for (const auto& argument : instruction.args) {
                generateValue(argument);
            }

            targetCode.push_back({"CALL_COMPARE", ""});
            targetCode.push_back({"STORE", instruction.result});
        }

        else if (instruction.op == "PRINT" &&
                 instruction.args.size() == 1) {
            generateValue(instruction.args[0]);
            targetCode.push_back({"PRINT", ""});
        }
    }

    return targetCode;
}

void CodeGenerator::printTargetCode() const {
    for (const auto& instruction : targetCode) {
        std::cout << instruction.opcode;

        if (!instruction.operand.empty()) {
            std::cout << " " << instruction.operand;
        }

        std::cout << '\n';
    }
}
