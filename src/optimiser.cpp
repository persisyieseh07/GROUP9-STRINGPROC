#include "optimiser.h"

#include <unordered_map>
#include <string>
#include <vector>
#include <cctype>

std::vector<IRInstruction> Optimiser::optimise(
    const std::vector<IRInstruction>& instructions
) {
    std::vector<IRInstruction> optimised;
    std::unordered_map<std::string, std::string> constants;
    std::unordered_map<std::string, std::string> copies;

    for (const auto& original : instructions) {
        IRInstruction instruction = original;

        if (instruction.op == "=" &&
            instruction.args.size() == 1 &&
            instruction.result == instruction.args[0]) {
            continue;
        }

        for (auto& argument : instruction.args) {
            auto constant = constants.find(argument);

            if (constant != constants.end()) {
                argument = constant->second;
                continue;
            }

            auto copy = copies.find(argument);

            if (copy != copies.end()) {
                argument = copy->second;
            }
        }

        if (instruction.op.rfind("DECLARE_", 0) == 0) {
            constants.erase(instruction.result);
            copies.erase(instruction.result);
        }
        else if (instruction.op == "=" &&
                 instruction.args.size() == 1) {

            const std::string destination = instruction.result;
            const std::string value = instruction.args[0];

            constants.erase(destination);
            copies.erase(destination);

            for (auto it = copies.begin(); it != copies.end();) {
                if (it->second == destination) {
                    it = copies.erase(it);
                } else {
                    ++it;
                }
            }

            bool isInteger = !value.empty();
            std::size_t start =
                (!value.empty() && value[0] == '-') ? 1 : 0;

            if (start == value.size()) {
                isInteger = false;
            }

            for (std::size_t i = start; i < value.size(); ++i) {
                if (!std::isdigit(
                    static_cast<unsigned char>(value[i]))) {
                    isInteger = false;
                    break;
                }
            }

            if ((!value.empty() && value.front() == '"') ||
                isInteger) {
                constants[destination] = value;
            } else {
                copies[destination] = value;
            }
        }
        else if (!instruction.result.empty()) {
            constants.erase(instruction.result);
            copies.erase(instruction.result);
        }

        optimised.push_back(instruction);
    }

    return optimised;
}

#include <iostream>

std::vector<BasicBlock> Optimiser::buildBasicBlocks(
    const std::vector<IRInstruction>& instructions
) {
    std::vector<BasicBlock> blocks;

    if (instructions.empty()) {
        return blocks;
    }

    BasicBlock block;
    block.id = 1;
    block.instructions = instructions;

    // The current language has no jump or branch instructions.
    // Therefore, all instructions belong to one straight-line block.
    blocks.push_back(block);

    return blocks;
}

void Optimiser::printControlFlowGraph(
    const std::vector<BasicBlock>& blocks
) {
    std::cout << "\nBASIC BLOCKS AND CONTROL FLOW GRAPH\n";
    std::cout << "-----------------------------------\n";

    if (blocks.empty()) {
        std::cout << "No basic blocks to display.\n";
        return;
    }

    for (const auto& block : blocks) {
        std::cout << "\nBasic Block B" << block.id << ":\n";

        for (const auto& instruction : block.instructions) {
            std::cout << "  " << instruction.op << " ";

            if (!instruction.result.empty()) {
                std::cout << instruction.result << " ";
            }

            for (const auto& argument : instruction.args) {
                std::cout << argument << " ";
            }

            std::cout << "\n";
        }

        std::cout << "Successors: ";

        if (block.successors.empty()) {
            std::cout << "None (straight-line execution)\n";
        } else {
            for (int successor : block.successors) {
                std::cout << "B" << successor << " ";
            }
            std::cout << "\n";
        }
    }
}
