#ifndef BACKENDS_P4TOOLS_MODULES_FLAY_CORE_INTERPRETER_EQUIVALENCE_H_
#define BACKENDS_P4TOOLS_MODULES_FLAY_CORE_INTERPRETER_EQUIVALENCE_H_

#include <map>
#include <optional>
#include <vector>

#include "ir/solver.h"

namespace P4::P4Tools::Flay {

class ProgramInfo;

struct Observation {
    const IR::Expression *value;
    const IR::Expression *defined = IR::BoolLiteral::get(true);
};

/// Both executions must use the same labels and types for corresponding input symbols.
struct SymbolicSummary {
    std::map<cstring, const IR::SymbolicVariable *> inputs;
    std::map<cstring, Observation> outputs;
};

/// Execute a compiled control in isolation. Parameter positions and field names identify
/// inputs and outputs. Return no summary if the interpreter cannot model the control precisely.
[[nodiscard]] std::optional<SymbolicSummary> summarizeControl(const ProgramInfo &program,
                                                              const IR::P4Control &control);

struct EquivalenceResult {
    enum class Status { Equivalent, Different, Inconclusive };
    Status status;
    /// A possibly partial model, meaningful only for Different.
    SymbolicMapping counterexample;
};

/// For every input satisfying the assumptions, the candidate must preserve each output
/// wherever the source defines it. Incompatible interfaces and solver unknown are inconclusive.
[[nodiscard]] EquivalenceResult checkEquivalence(const SymbolicSummary &source,
                                                 const SymbolicSummary &candidate,
                                                 AbstractSolver &solver,
                                                 std::vector<const Constraint *> assumptions = {});

}  // namespace P4::P4Tools::Flay

#endif  // BACKENDS_P4TOOLS_MODULES_FLAY_CORE_INTERPRETER_EQUIVALENCE_H_
