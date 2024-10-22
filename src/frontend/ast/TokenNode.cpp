#include "gaia/frontend/ast/AST.h"

namespace gaia::frontend::ast {

TokenNode::TokenNode(NodeKind kind, Token token) : kind_(kind), token_(token) {
}

NodeKind TokenNode::kind() const noexcept {
  return kind_;
}

std::string_view TokenNode::text() const noexcept {
  return token_.text;
}

SourcePosition TokenNode::begin() const noexcept {
  return token_.begin;
}

SourcePosition TokenNode::end() const noexcept {
  return token_.end;
}

TokenKind TokenNode::tokenKind() const noexcept {
  return token_.kind;
}

std::span<const NodePtr> TokenNode::children() const noexcept {
  return {};
}

} // namespace gaia::frontend::ast
