#include "gaia/frontend/ast/AST.h"

#include <utility>

namespace gaia::frontend::ast {

IdentifierNode::IdentifierNode(Identifier identifier)
    : identifier_(std::move(identifier)) {
}

const Identifier &IdentifierNode::value() const noexcept {
  return identifier_;
}

NodeKind IdentifierNode::kind() const noexcept {
  return NodeKind::Identifier;
}

std::string_view IdentifierNode::text() const noexcept {
  return identifier_.symbol.text;
}

SourcePosition IdentifierNode::begin() const noexcept {
  return identifier_.symbol.begin;
}

SourcePosition IdentifierNode::end() const noexcept {
  return identifier_.symbol.end;
}

TokenKind IdentifierNode::tokenKind() const noexcept {
  return TokenKind::Identifier;
}

std::span<const NodePtr> IdentifierNode::children() const noexcept {
  return {};
}

} // namespace gaia::frontend::ast
