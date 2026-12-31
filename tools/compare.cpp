#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

#include "backends/p4tools/common/compiler/context.h"
#include "backends/p4tools/common/core/z3_solver.h"
#include "backends/p4tools/modules/flay/core/interpreter/equivalence.h"
#include "backends/p4tools/modules/flay/core/interpreter/target.h"
#include "backends/p4tools/modules/flay/register.h"
#include "backends/p4tools/modules/flay/toolname.h"
#include "ir/dbprint.h"

namespace P4::P4Tools::Flay {
namespace {

std::optional<SymbolicSummary> compileControl(const char *tool, const char *target,
                                              const char *arch, cstring block, const char *file) {
    auto ctx = FlayTarget::initializeTarget(TOOL_NAME, target, arch);
    if (!ctx) throw std::runtime_error("Could not initialize target");
    AutoCompileContext context(std::move(*ctx));
    auto &options = FlayOptions::get();
    if (options.process({tool, file}) != EXIT_SUCCESS)
        throw std::runtime_error("Invalid arguments");
    auto result = CompilerTarget::runCompiler(options, TOOL_NAME);
    if (!result) throw std::runtime_error("Compilation failed");
    const auto *info = FlayTarget::produceProgramInfo(result->get());
    if (!info) throw std::runtime_error("Could not determine pipeline");
    for (const auto *node : *info->getPipelineSequence()) {
        const auto *control = node->to<IR::P4Control>();
        if (control && info->getCanonicalBlockName(control->getName()) == block) {
            return summarizeControl(*info, *control);
        }
    }
    throw std::runtime_error("No control for architecture block " + block);
}

}  // namespace
}  // namespace P4::P4Tools::Flay

int main(int argc, char **argv) {
    using namespace P4;
    using namespace P4::P4Tools;
    using namespace P4::P4Tools::Flay;
    if (argc != 6) {
        std::cerr << "Usage: flay_compare TARGET ARCH BLOCK SOURCE.p4 CANDIDATE.p4\n";
        return 2;
    }
    try {
        registerFlayTargets();
        AutoCompileContext context(std::make_unique<CompileContext<FlayOptions>>());
        const cstring block(argv[3]);
        auto source = compileControl(argv[0], argv[1], argv[2], block, argv[4]);
        auto candidate = compileControl(argv[0], argv[1], argv[2], block, argv[5]);
        if (source && candidate) {
            Z3Solver solver;
            auto result = checkEquivalence(*source, *candidate, solver);
            if (result.status == EquivalenceResult::Status::Equivalent) {
                std::cout << "Equivalent\n";
                return 0;
            }
            if (result.status == EquivalenceResult::Status::Different) {
                std::cout << "Different\n" << DBPrint::setprec(DBPrint::Prec_Low);
                for (const auto &[input, value] : result.counterexample) {
                    std::cout << input->label << " = " << *value << '\n';
                }
                return 1;
            }
        }
        std::cout << "Inconclusive\n";
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
    }
    return 2;
}
