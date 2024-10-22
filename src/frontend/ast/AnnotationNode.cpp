#include "gaia/frontend/ast/AST.h"

#include <utility>

namespace gaia::frontend::ast {

AnnotationNode::AnnotationNode(Annotation annotation)
    : annotation_(std::move(annotation)) {
}

const Annotation &AnnotationNode::value() const noexcept {
  return annotation_;
}

NodeKind AnnotationNode::kind() const noexcept {
  return NodeKind::Annotation;
}

std::string_view AnnotationNode::text() const noexcept {
  return annotation_.symbol.text;
}

SourcePosition AnnotationNode::begin() const noexcept {
  return annotation_.symbol.begin;
}

SourcePosition AnnotationNode::end() const noexcept {
  return annotation_.symbol.end;
}

TokenKind AnnotationNode::tokenKind() const noexcept {
  return TokenKind::Annotation;
}

std::span<const NodePtr> AnnotationNode::children() const noexcept {
  return {};
}

} // namespace gaia::frontend::ast
