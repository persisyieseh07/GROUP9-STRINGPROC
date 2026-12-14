#ifndef OPTIMISER_H
#define OPTIMISER_H

#include "ir.h"

#include <vector>

struct BasicBlock {
    int id;
    std::vector<IRInstruction> instructions;
    std::vector<int> successors;
};

class Optimiser {
public:
    std::vector<IRInstruction> optimise(
        const std::vector<IRInstruction>& instructions
    );

    std::vector<BasicBlock> buildBasicBlocks(
        const std::vector<IRInstruction>& instructions
    );

    void printControlFlowGraph(
        const std::vector<BasicBlock>& blocks
    );
};

#endif
