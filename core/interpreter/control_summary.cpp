#include <string>
#include <utility>

#include "backends/p4tools/common/lib/variables.h"
#include "backends/p4tools/modules/flay/core/interpreter/equivalence.h"
#include "backends/p4tools/modules/flay/core/interpreter/target.h"

namespace P4::P4Tools::Flay {
namespace {

bool isScalar(const IR::Type *type) {
    if (const auto *bits = type->to<IR::Type_Bits>()) return bits->size > 0 && !bits->isSigned;
    return type->is<IR::Type_Boolean>();
}

bool isReference(const IR::Expression *expr) {
    while (const auto *member = expr->to<IR::Member>()) expr = member->expr;
    return expr->is<IR::PathExpression>();
}

const IR::Expression *validityReceiver(const IR::Expression *expr) {
    const auto *call = expr->to<IR::MethodCallExpression>();
    if (!call || !call->arguments->empty()) return nullptr;
    const auto *method = call->method->to<IR::Member>();
    if (!method || method->member != IR::Type_Header::isValid ||
        !method->expr->type->is<IR::Type_Header>() || !isReference(method->expr)) {
        return nullptr;
    }
    return method->expr;
}

bool impliesValidity(const IR::Expression *condition, bool value, const IR::Expression *header) {
    if (const auto *neg = condition->to<IR::LNot>()) {
        return impliesValidity(neg->expr, !value, header);
    }
    // Both operands of a true conjunction or a false disjunction have the same value.
    if ((value && condition->is<IR::LAnd>()) || (!value && condition->is<IR::LOr>())) {
        const auto *op = condition->checkedTo<IR::Operation_Binary>();
        return impliesValidity(op->left, value, header) ||
               impliesValidity(op->right, value, header);
    }
    const auto *receiver = validityReceiver(condition);
    return value && receiver && receiver->equiv(*header);
}

// Specialization can approximate externs and table applications. Check the entire body
// before execution so that an unmodeled effect cannot disappear from the final values.
class CheckControl : public Inspector, public P4WriteContext {
    const ExecutionState &state;

    // Validity cannot change in the supported subset. A test in an enclosing branch
    // therefore still holds when the control reads the field.
    bool guarded(const IR::Expression *header) const {
        for (auto *ctx = getContext(); ctx; ctx = ctx->parent) {
            if (ctx->child_index == 0) continue;
            const bool thenBranch = ctx->child_index == 1;
            if (const auto *stmt = ctx->node->to<IR::IfStatement>()) {
                if (impliesValidity(stmt->condition, thenBranch, header)) return true;
            } else if (const auto *mux = ctx->node->to<IR::Mux>()) {
                if (impliesValidity(mux->e0, thenBranch, header)) return true;
            } else if (const auto *op = ctx->node->to<IR::LAnd>()) {
                if (impliesValidity(op->left, true, header)) return true;
            } else if (const auto *op = ctx->node->to<IR::LOr>()) {
                if (impliesValidity(op->left, false, header)) return true;
            }
        }
        return false;
    }

    bool preorder(const IR::Statement *stmt) override {
        if (const auto *assign = stmt->to<IR::AssignmentStatement>()) {
            supported &= assign->left->is<IR::PathExpression>() || assign->left->is<IR::Member>();
        } else {
            supported &= stmt->is<IR::BlockStatement>() || stmt->is<IR::IfStatement>() ||
                         stmt->is<IR::EmptyStatement>();
        }
        return supported;
    }

    bool preorder(const IR::Declaration_Variable *) override {
        supported = false;
        return false;
    }

    bool preorder(const IR::Expression *expr) override {
        if (const auto *header = validityReceiver(expr)) {
            supported &= state.exists(ToolsVariables::getHeaderValidity(header));
            return false;
        }
        if (expr->is<IR::PathExpression>() || expr->is<IR::Member>()) {
            supported &= isReference(expr) && state.exists(ToolsVariables::convertReference(expr));
            const auto *member = expr->to<IR::Member>();
            if (supported && member &&
                state.resolveType(member->expr->type)->is<IR::Type_Header>() && isRead()) {
                supported &= guarded(member->expr);
            }
            return false;
        }
        if (const auto *slice = expr->to<IR::Slice>()) {
            supported &= slice->e1->is<IR::Constant>() && slice->e2->is<IR::Constant>();
            return supported;
        }
        if (expr->is<IR::Constant>() || expr->is<IR::BoolLiteral>()) return false;
        supported &=
            isScalar(expr->type) &&
            (expr->is<IR::Cast>() || expr->is<IR::Neg>() || expr->is<IR::Cmpl>() ||
             expr->is<IR::LNot>() || expr->is<IR::Add>() || expr->is<IR::Sub>() ||
             expr->is<IR::Mul>() || expr->is<IR::Operation_Relation>() || expr->is<IR::BAnd>() ||
             expr->is<IR::BOr>() || expr->is<IR::BXor>() || expr->is<IR::LAnd>() ||
             expr->is<IR::LOr>() || expr->is<IR::Concat>() || expr->is<IR::Mux>());
        return supported;
    }

 public:
    bool supported = true;
    explicit CheckControl(const ExecutionState &state) : state(state) { visitDagOnce = false; }
};

class CheckDefined : public Inspector {
    bool preorder(const IR::TaintExpression *) override {
        defined = false;
        return false;
    }

 public:
    bool defined = true;
};

class ControlSummary {
    const ProgramInfo &program;
    ExecutionState state;
    SymbolicSummary summary;
    std::map<cstring, IR::StateVariable> outputs;

    // Bind the control's own parameter names to symbols shared by both executions.
    bool bind(const IR::StateVariable &ref, cstring name, IR::Direction direction) {
        const auto *type = ref->type;
        if (const auto *structure = type->to<IR::Type_StructLike>()) {
            if (structure->is<IR::Type_Header>()) {
                if (direction != IR::Direction::In && direction != IR::Direction::InOut)
                    return false;
                if (!bind(ToolsVariables::getHeaderValidity(ref),
                          name + "." + ToolsVariables::VALID, direction)) {
                    return false;
                }
            } else if (!structure->is<IR::Type_Struct>()) {
                return false;
            }
            for (const auto *field : structure->fields) {
                const auto *fieldType = state.resolveType(field->type);
                if (structure->is<IR::Type_Header>() && !isScalar(fieldType)) return false;
                const auto *member = new IR::Member(fieldType, ref, field->name);
                if (!bind(member, name + "." + field->name.name, direction)) return false;
            }
            return true;
        }
        if (!isScalar(type)) return false;
        if (direction == IR::Direction::In || direction == IR::Direction::InOut) {
            const auto *input = ToolsVariables::getSymbolicVariable(type, name);
            summary.inputs.emplace(name, input);
            state.set(ref, input);
        } else {
            state.set(ref, ToolsVariables::getTaintExpression(type));
        }
        if (direction == IR::Direction::Out || direction == IR::Direction::InOut) {
            outputs.emplace(name, ref);
        }
        return true;
    }

 public:
    explicit ControlSummary(const ProgramInfo &program)
        : program(program), state(&program.getP4Program(), /*collectAnnotations=*/false) {}

    std::optional<SymbolicSummary> run(const IR::P4Control &control) {
        state.pushNamespace(&control);
        size_t index = 0;
        for (const auto *param : control.getApplyParameters()->parameters) {
            const auto *ref =
                new IR::PathExpression(state.resolveType(param->type), new IR::Path(param->name));
            if (param->direction == IR::Direction::None ||
                !bind(ref, "arg" + std::to_string(index++), param->direction)) {
                return std::nullopt;
            }
        }
        for (const auto *decl : control.controlLocals) {
            if (const auto *var = decl->to<IR::Declaration_Variable>()) {
                const auto *ref =
                    new IR::PathExpression(state.resolveType(var->type), new IR::Path(var->name));
                if (var->initializer || !bind(ref, var->name.name, IR::Direction::None)) {
                    return std::nullopt;
                }
            }
        }
        CheckControl check(state);
        control.body->apply(check);
        if (!check.supported) return std::nullopt;

        ControlPlaneConstraints constraints;
        auto &stepper = FlayTarget::getStepper(program, constraints, state);
        control.body->apply(stepper);
        if (errorCount() > 0) return std::nullopt;
        for (const auto &[name, ref] : outputs) {
            const auto *value = state.get(ref);
            CheckDefined checkDefined;
            value->apply(checkDefined);
            if (!checkDefined.defined) return std::nullopt;
            Observation output{value};
            const auto *member = ref->to<IR::Member>();
            if (member && member->expr->type->is<IR::Type_Header>() &&
                member->member != ToolsVariables::VALID) {
                output.defined = state.get(ToolsVariables::getHeaderValidity(member->expr));
            }
            summary.outputs.emplace(name, output);
        }
        return std::move(summary);
    }
};

}  // namespace

std::optional<SymbolicSummary> summarizeControl(const ProgramInfo &program,
                                                const IR::P4Control &control) {
    return ControlSummary(program).run(control);
}

}  // namespace P4::P4Tools::Flay
