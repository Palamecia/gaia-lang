#include "gaia/frontend/ast/AST.h"

#include <utility>

namespace gaia::frontend::ast {

SyntaxNode::SyntaxNode(NodeKind kind, std::string_view text,
                       SourcePosition begin, SourcePosition end,
                       std::vector<NodePtr> children)
    : kind_(kind), text_(text), begin_(begin), end_(end),
      children_(std::move(children)) {
}

NodeKind SyntaxNode::kind() const noexcept {
  return kind_;
}

std::string_view SyntaxNode::text() const noexcept {
  return text_;
}

SourcePosition SyntaxNode::begin() const noexcept {
  return begin_;
}

SourcePosition SyntaxNode::end() const noexcept {
  return end_;
}

std::span<const NodePtr> SyntaxNode::children() const noexcept {
  return children_;
}

} // namespace gaia::frontend::ast
