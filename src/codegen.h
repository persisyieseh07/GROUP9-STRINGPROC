
#ifndef CODEGEN_H
#define CODEGEN_H

#include "ir.h"

#include <string>
#include <vector>

// Represents one target virtual-machine instruction.
struct TargetInstruction {
    std::string opcode;
    std::string operand;
};

class CodeGenerator {
private:
    std::vector<TargetInstruction> targetCode;

    void generateValue(const std::string& value);

public:
    std::vector<TargetInstruction> generate(
        const std::vector<IRInstruction>& instructions
    );

    void printTargetCode() const;
};

#endif
