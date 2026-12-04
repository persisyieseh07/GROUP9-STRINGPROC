
#include "optimiser.h"

#include <iostream>
#include <string>
#include <vector>

std::vector<IRInstruction> Optimiser::optimise(
    const std::vector<IRInstruction>& instructions
) {
    std::vector<IRInstruction> optimised;

    for (const auto& instruction : instructions) {

        // Remove unnecessary self-assignments, e.g. x = x
        if (instruction.op == "=" &&
            instruction.args.size() == 1 &&
            instruction.result == instruction.args[0]) {
            continue;
        }

        // Keep all other instructions unchanged
        optimised.push_back(instruction);
    }

    return optimised;
}
