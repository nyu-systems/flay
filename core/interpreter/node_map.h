#ifndef BACKENDS_P4TOOLS_MODULES_FLAY_CORE_INTERPRETER_NODE_MAP_H_
#define BACKENDS_P4TOOLS_MODULES_FLAY_CORE_INTERPRETER_NODE_MAP_H_

#include "backends/p4tools/modules/flay/core/interpreter/reachability_expression.h"
#include "backends/p4tools/modules/flay/core/interpreter/substitution_expression.h"
#include "ir/ir.h"
#include "ir/visitor.h"

namespace P4::P4Tools::Flay {

/// Annotates P4C nodes with specific information (e.g., reachability or the present value).
class NodeAnnotationMap {
 private:
    /// Associated reachability information with a particular node.
    ReachabilityMap _reachabilityMap;

    /// A null entry means that different visits to the expression produced different values.
    SubstitutionMap _substitutionMap;

    bool mergeExpression(const IR::Expression *expression, SubstitutionExpression *value);

    /// A mapping of symbolic variables to IR nodes that depend on these symbolic variables in the
    /// node annotation map. This map can we used for incremental re-computation.
    SymbolMap _reachabilitySymbolMap;

 public:
    /// Initialize the reachability mapping for the given node.
    /// @returns false if the node is already mapped.
    bool initializeReachabilityMapping(const IR::Node *node, const IR::Expression *cond);

    /// Initialize the expression mapping for the given node.
    /// @returns false if the node is already mapped.
    bool initializeExpressionMapping(const IR::Expression *expression, const IR::Expression *value,
                                     const IR::Expression *cond);

    /// Merge an other node annotation map into this node annotation map.
    void mergeAnnotationMapping(const NodeAnnotationMap &otherMap);

    /// Substitute all placeholders in the node annotation map and update each condition.
    void substitutePlaceholders(Transform &substitute);

    /// @returns the reachability symbol map accumulated in the map.
    [[nodiscard]] SymbolMap reachabilitySymbolMap() const;

    /// @returns the symbolic dependencies of unambiguous substitutions.
    [[nodiscard]] SymbolMap expressionSymbolMap() const;

    /// @returns the reachability map associated with the node annotation map.
    [[nodiscard]] ReachabilityMap reachabilityMap() const;

    /// A null value marks a read that differs between visits and cannot be substituted.
    [[nodiscard]] const SubstitutionMap &substitutionMap() const;
};

}  // namespace P4::P4Tools::Flay
#endif /* BACKENDS_P4TOOLS_MODULES_FLAY_CORE_INTERPRETER_NODE_MAP_H_ */
