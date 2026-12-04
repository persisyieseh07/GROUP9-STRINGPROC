
#ifndef OPTIMISER_H
#define OPTIMISER_H

#include "ir.h"

#include <vector>

class Optimiser {
public:
    std::vector<IRInstruction> optimise(
        const std::vector<IRInstruction>& instructions
    );
};

#endif
