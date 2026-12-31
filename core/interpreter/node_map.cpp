#include "backends/p4tools/modules/flay/core/interpreter/node_map.h"

namespace P4::P4Tools::Flay {

bool NodeAnnotationMap::initializeReachabilityMapping(const IR::Node *node,
                                                      const IR::Expression *cond) {
    SymbolCollector collector;
    cond->apply(collector);
    const auto &collectedSymbols = collector.collectedSymbols();
    for (const auto &symbol : collectedSymbols) {
        _reachabilitySymbolMap[symbol.get()].emplace(node);
    }

    auto it = _reachabilityMap.find(node);
    if (it != _reachabilityMap.end()) {
        it->second->addCondition(cond);
        return false;
    }
    return _reachabilityMap.emplace(node, new ReachabilityExpression(cond)).second;
}

bool NodeAnnotationMap::initializeExpressionMapping(const IR::Expression *expression,
                                                    const IR::Expression *value,
                                                    const IR::Expression *cond) {
    return mergeExpression(expression, new SubstitutionExpression(cond, value));
}

bool NodeAnnotationMap::mergeExpression(const IR::Expression *expression,
                                        SubstitutionExpression *value) {
    // Unrolling can produce several copies of a single read. A substitution in the original
    // program affects every iteration, so discard it if the copies disagree.
    auto [it, inserted] = _substitutionMap.emplace(expression, value);
    auto *previous = it->second;
    if (previous == nullptr || previous == value) return inserted;
    if (value == nullptr || !previous->originalExpression()->equiv(*value->originalExpression())) {
        it->second = nullptr;
    }
    return inserted;
}

void NodeAnnotationMap::mergeAnnotationMapping(const NodeAnnotationMap &otherMap) {
    _reachabilityMap.insert(otherMap._reachabilityMap.begin(), otherMap._reachabilityMap.end());
    for (const auto &[expression, value] : otherMap._substitutionMap) {
        mergeExpression(expression, value);
    }

    for (const auto &symbol : otherMap.reachabilitySymbolMap()) {
        _reachabilitySymbolMap[symbol.first.get()].insert(symbol.second.begin(),
                                                          symbol.second.end());
    }
}

void NodeAnnotationMap::substitutePlaceholders(Transform &substitute) {
    for (auto &[node, reachabilityExpression] : _reachabilityMap) {
        reachabilityExpression->setCondition(
            reachabilityExpression->getCondition()->apply(substitute));
    }
    // TODO: Substitions for the expression map.
    P4C_UNIMPLEMENTED("NodeAnnotationMap::substitutePlaceholders not implemented");
}

SymbolMap NodeAnnotationMap::reachabilitySymbolMap() const { return _reachabilitySymbolMap; }

SymbolMap NodeAnnotationMap::expressionSymbolMap() const {
    SymbolMap dependencies;
    for (const auto &[expression, value] : _substitutionMap) {
        if (value == nullptr) continue;
        SymbolCollector collector;
        value->originalExpression()->apply(collector);
        for (const auto &symbol : collector.collectedSymbols()) {
            dependencies[symbol.get()].emplace(expression);
        }
    }
    return dependencies;
}

ReachabilityMap NodeAnnotationMap::reachabilityMap() const { return _reachabilityMap; }

const SubstitutionMap &NodeAnnotationMap::substitutionMap() const { return _substitutionMap; }

}  // namespace P4::P4Tools::Flay
