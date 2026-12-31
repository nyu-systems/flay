#include "backends/p4tools/modules/flay/core/interpreter/equivalence.h"

namespace P4::P4Tools::Flay {

EquivalenceResult checkEquivalence(const SymbolicSummary &source, const SymbolicSummary &candidate,
                                   AbstractSolver &solver,
                                   std::vector<const Constraint *> assumptions) {
    using Status = EquivalenceResult::Status;
    if (source.inputs.size() != candidate.inputs.size() || source.outputs.empty() ||
        source.outputs.size() != candidate.outputs.size()) {
        return {Status::Inconclusive, {}};
    }
    for (const auto &[name, input] : source.inputs) {
        auto it = candidate.inputs.find(name);
        if (it == candidate.inputs.end() || input->label != it->second->label ||
            !input->type->equiv(*it->second->type)) {
            return {Status::Inconclusive, {}};
        }
    }

    // Ask for one input that distinguishes any of the observable outputs.
    const IR::Expression *difference = nullptr;
    for (const auto &[name, before] : source.outputs) {
        auto it = candidate.outputs.find(name);
        if (it == candidate.outputs.end() || !before.value->type->equiv(*it->second.value->type)) {
            return {Status::Inconclusive, {}};
        }
        const auto &after = it->second;
        const bool sameDomain = before.defined->equiv(*after.defined);
        if (sameDomain && before.value->equiv(*after.value)) continue;
        const IR::Expression *changed = new IR::Neq(before.value, after.value);
        if (!sameDomain) {
            changed = new IR::LOr(new IR::LNot(after.defined), changed);
        }
        if (!before.defined->equiv(*IR::BoolLiteral::get(true))) {
            changed = new IR::LAnd(before.defined, changed);
        }
        difference = difference == nullptr ? changed : new IR::LOr(difference, changed);
    }
    if (difference == nullptr) return {Status::Equivalent, {}};
    assumptions.push_back(difference);
    auto sat = solver.checkSat(assumptions);
    if (!sat) return {Status::Inconclusive, {}};
    if (!*sat) return {Status::Equivalent, {}};
    return {Status::Different, solver.getSymbolicMapping()};
}

}  // namespace P4::P4Tools::Flay
