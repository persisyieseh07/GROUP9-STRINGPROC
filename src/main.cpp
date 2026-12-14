
#include "scanner.h"
#include "parser.h"
#include "semantic.h"
#include "ir.h"
#include "optimiser.h"
#include "codegen.h"
#include "vm.h"

#include <iostream>
#include <vector>
#include <string>
#include <exception>
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {

    // Read the source file supplied in the command
    if (argc < 2) {
        std::cerr << "Usage: ./stringproc <source-file>\n";
        return 1;
    }

    std::ifstream file(argv[1]);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << argv[1] << '\n';
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    file.close();

    try {
        // PHASE 1: LEXICAL ANALYSIS
        Scanner scanner(source);
        std::vector<Token> tokens = scanner.scanTokens();

        std::cout << "\nSTRINGPROC SCANNER TEST\n";
        std::cout << "-----------------------\n";

        for (const Token& token : tokens) {
            std::cout << tokenTypeName(token.type)
                      << " | " << token.lexeme
                      << " | Line: " << token.line
                      << " | Column: " << token.column << '\n';
        }

        // PHASE 2: SYNTAX ANALYSIS
        std::cout << "\nSTRINGPROC PARSER TEST\n";
        std::cout << "----------------------\n";

        Parser parser(tokens);
        Program program = parser.parse();

        std::cout << "Syntax analysis successful!\n";
        std::cout << "Number of statements: "
                  << program.statements.size() << '\n';

        // PHASE 3: SEMANTIC ANALYSIS
        std::cout << "\nSTRINGPROC SEMANTIC TEST\n";
        std::cout << "------------------------\n";

        SemanticAnalyzer analyzer;

        if (!analyzer.analyze(program)) {
            std::cout << "Semantic analysis failed!\n";
            return 1;
        }

        std::cout << "Semantic analysis successful!\n";
        std::cout << "Declared variables: "
                  << analyzer.getSymbolTable().size() << '\n';

        // PHASE 4: INTERMEDIATE CODE GENERATION
        std::cout << "\nSTRINGPROC INTERMEDIATE CODE TEST\n";
        std::cout << "---------------------------------\n";

        IRGenerator irGenerator;
        irGenerator.generate(program);
        irGenerator.printInstructions();

        // PHASE 5: CODE OPTIMISATION
        std::cout << "\nSTRINGPROC OPTIMISATION TEST\n";
        std::cout << "----------------------------\n";

        Optimiser optimiser;

        std::vector<IRInstruction> optimisedCode =
            optimiser.optimise(irGenerator.generate(program));

        std::cout << "Optimisation completed successfully!\n";
        std::cout << "Optimised instructions:\n";

        for (const auto& instruction : optimisedCode) {
            std::cout << instruction.op << " | "
                      << instruction.result << " | ";

            for (const auto& argument : instruction.args) {
                std::cout << argument << " ";
            }

            std::cout << '\n';
        }

        // PHASE 5B: BASIC BLOCKS AND CONTROL FLOW GRAPH
        std::vector<BasicBlock> basicBlocks =
            optimiser.buildBasicBlocks(optimisedCode);

        optimiser.printControlFlowGraph(basicBlocks);

        // PHASE 6: TARGET CODE GENERATION
        std::cout << "\nSTRINGPROC TARGET CODE GENERATION\n";
        std::cout << "---------------------------------\n";

        CodeGenerator codeGenerator;

        std::vector<TargetInstruction> targetCode =
            codeGenerator.generate(optimisedCode);

        std::cout << "Target code generated successfully!\n";
        codeGenerator.printTargetCode();

        // PHASE 7: VIRTUAL MACHINE EXECUTION
        std::cout << "\nSTRINGPROC VIRTUAL MACHINE\n";
        std::cout << "--------------------------\n";

        VirtualMachine vm;
        vm.execute(targetCode);

        std::cout << "Virtual machine execution completed!\n";

    }
    catch (const std::exception& error) {
        std::cerr << "\nCompiler error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
