#ifndef GAIA_FRONTEND_AST_AST_H
#define GAIA_FRONTEND_AST_AST_H

#include "gaia/frontend/Lexer.h"

#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace gaia::frontend::ast {

enum class NodeKind {
  TranslationUnit,
  Declaration,
  VariableDeclaration,
  AttributeDeclaration,
  FunctionDeclaration,
  MethodDeclaration,
  TypeDeclaration,
  ScopeDeclaration,
  ImportDeclaration,
  MacroDeclaration,
  GenericDeclaration,
  Statement,
  BranchStatement,
  LoopStatement,
  JumpStatement,
  DeallocationStatement,
  BaseInitStatement,
  Pattern,
  Expression,
  LiteralExpression,
  IdentifierExpression,
  UnaryExpression,
  PostfixExpression,
  BinaryExpression,
  AccessExpression,
  CallExpression,
  ConstructionExpression,
  ConversionExpression,
  ConditionalExpression,
  RangeExpression,
  AllocationExpression,
  ErrorExpression,
  LambdaExpression,
  RequiresExpression,
  FoldExpression,
  Annotation,
  Block,
  TypeBody,
  ParameterList,
  ArgumentList,
  IndexArgumentList,
  ConditionGroup,
  TypeSyntax,
  ArrayLiteral,
  DelimitedGroup,
  Parameter,
  Identifier,
  Literal,
  Operator,
  Punctuation,
  Token
};

struct Symbol {
  std::string_view text;
  SourcePosition begin;
  SourcePosition end;
};

struct Annotation {
  Symbol symbol;
  std::vector<Symbol> arguments;
};

struct Identifier {
  Symbol symbol;
  std::vector<Annotation> annotations;
};

struct Type {
  std::vector<Symbol> tokens;
};

class Node;
using NodePtr = std::unique_ptr<Node>;

using GenericArgument = std::variant<Type, NodePtr>;

struct QualifiedSegment {
  Identifier name;
  std::vector<GenericArgument> genericArguments;
};

struct QualifiedName {
  std::vector<QualifiedSegment> segments;
  std::vector<Annotation> annotations;
};

struct TypeGenericParameter {
  Identifier name;
  std::vector<NodePtr> constraints;
  std::vector<Type> defaultTypes;
};

struct ValueGenericParameter {
  Identifier name;
  Type valueType;
  std::vector<NodePtr> defaultValues;
};

struct VariadicGenericParameter {
  Identifier name;
  std::vector<NodePtr> constraints;
};

using GenericParameter =
    std::variant<TypeGenericParameter, ValueGenericParameter,
                 VariadicGenericParameter>;

struct Parameter {
  Identifier name;
  Type type;
  bool isMut = false;
  bool isMove = false;
  std::vector<NodePtr> defaultValues;
  std::vector<Annotation> annotations;
};

enum class SelfKind { Shared, Mut, Move };

struct Visibility {
  enum class Kind { Private, Public, Sub, Types };

  Kind kind = Kind::Private;
  std::vector<Type> types;
};

enum class ExportMode { None, Module, CAbi };

enum class UnaryOperator {
  Plus,
  Minus,
  LogicalNot,
  BitwiseNot,
  Dereference,
  AddressOf,
  AddressOfMut,
  PrefixIncrement,
  PrefixDecrement,
  Move
};

enum class PostfixOperator { Increment, Decrement, TupleExpand };

enum class BinaryOperator {
  Add,
  Sub,
  Mul,
  Div,
  Mod,
  Shl,
  Shr,
  BitAnd,
  BitXor,
  BitOr,
  LogicalAnd,
  LogicalOr,
  NullCoalesce,
  Equal,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  ThreeWayCompare,
  Assign,
  AddAssign,
  SubAssign,
  MulAssign,
  DivAssign,
  ModAssign,
  BitAndAssign,
  BitOrAssign,
  BitXorAssign,
  ShlAssign,
  ShrAssign
};

class Node {
public:
  virtual ~Node() = default;

  virtual NodeKind kind() const noexcept = 0;
  virtual std::string_view text() const noexcept = 0;
  virtual SourcePosition begin() const noexcept = 0;
  virtual SourcePosition end() const noexcept = 0;
  virtual TokenKind tokenKind() const noexcept { return TokenKind::EndOfFile; }
  virtual std::span<const NodePtr> children() const noexcept = 0;
};

class SyntaxNode : public Node {
public:
  SyntaxNode(NodeKind kind, std::string_view text, SourcePosition begin,
             SourcePosition end, std::vector<NodePtr> children = {});

  NodeKind kind() const noexcept override;
  std::string_view text() const noexcept override;
  SourcePosition begin() const noexcept override;
  SourcePosition end() const noexcept override;
  std::span<const NodePtr> children() const noexcept override;

private:
  NodeKind kind_;
  std::string_view text_;
  SourcePosition begin_;
  SourcePosition end_;
  std::vector<NodePtr> children_;
};

template <NodeKind Kind>
class TypedNode final : public SyntaxNode {
public:
  TypedNode(std::string_view text, SourcePosition begin, SourcePosition end,
            std::vector<NodePtr> children = {})
      : SyntaxNode(Kind, text, begin, end, std::move(children)) {}

  NodeKind kind() const noexcept override { return Kind; }
};

using TranslationUnit = TypedNode<NodeKind::TranslationUnit>;
using DeclarationNode = TypedNode<NodeKind::Declaration>;
using VariableDeclaration = TypedNode<NodeKind::VariableDeclaration>;
using AttributeDeclaration = TypedNode<NodeKind::AttributeDeclaration>;
using FunctionDeclaration = TypedNode<NodeKind::FunctionDeclaration>;
using MethodDeclaration = TypedNode<NodeKind::MethodDeclaration>;
using TypeDeclaration = TypedNode<NodeKind::TypeDeclaration>;
using ScopeDeclaration = TypedNode<NodeKind::ScopeDeclaration>;
using ImportDeclaration = TypedNode<NodeKind::ImportDeclaration>;
using MacroDeclaration = TypedNode<NodeKind::MacroDeclaration>;
using Statement = TypedNode<NodeKind::Statement>;
using BranchStatement = TypedNode<NodeKind::BranchStatement>;
using LoopStatement = TypedNode<NodeKind::LoopStatement>;
using JumpStatement = TypedNode<NodeKind::JumpStatement>;
using Expression = TypedNode<NodeKind::Expression>;
using LiteralExpression = TypedNode<NodeKind::LiteralExpression>;
using IdentifierExpression = TypedNode<NodeKind::IdentifierExpression>;
using UnaryExpression = TypedNode<NodeKind::UnaryExpression>;
using PostfixExpression = TypedNode<NodeKind::PostfixExpression>;
using BinaryExpression = TypedNode<NodeKind::BinaryExpression>;
using AccessExpression = TypedNode<NodeKind::AccessExpression>;
using CallExpression = TypedNode<NodeKind::CallExpression>;
using ConstructionExpression = TypedNode<NodeKind::ConstructionExpression>;
using ConversionExpression = TypedNode<NodeKind::ConversionExpression>;
using ConditionalExpression = TypedNode<NodeKind::ConditionalExpression>;
using RangeExpression = TypedNode<NodeKind::RangeExpression>;
using AllocationExpression = TypedNode<NodeKind::AllocationExpression>;
using ErrorExpression = TypedNode<NodeKind::ErrorExpression>;
using LambdaExpression = TypedNode<NodeKind::LambdaExpression>;
using RequiresExpression = TypedNode<NodeKind::RequiresExpression>;
using FoldExpression = TypedNode<NodeKind::FoldExpression>;
using Block = TypedNode<NodeKind::Block>;
using TypeBody = TypedNode<NodeKind::TypeBody>;
using ParameterList = TypedNode<NodeKind::ParameterList>;
using ArgumentList = TypedNode<NodeKind::ArgumentList>;
using IndexArgumentList = TypedNode<NodeKind::IndexArgumentList>;
using ConditionGroup = TypedNode<NodeKind::ConditionGroup>;
using TypeSyntax = TypedNode<NodeKind::TypeSyntax>;
using ArrayLiteral = TypedNode<NodeKind::ArrayLiteral>;
using DelimitedGroup = TypedNode<NodeKind::DelimitedGroup>;
using ParameterNode = TypedNode<NodeKind::Parameter>;

class TokenNode final : public Node {
public:
  TokenNode(NodeKind kind, Token token);

  NodeKind kind() const noexcept override;
  std::string_view text() const noexcept override;
  SourcePosition begin() const noexcept override;
  SourcePosition end() const noexcept override;
  TokenKind tokenKind() const noexcept override;
  std::span<const NodePtr> children() const noexcept override;

private:
  NodeKind kind_;
  Token token_;
};

class IdentifierNode final : public Node {
public:
  explicit IdentifierNode(Identifier identifier);

  const Identifier &value() const noexcept;
  NodeKind kind() const noexcept override;
  std::string_view text() const noexcept override;
  SourcePosition begin() const noexcept override;
  SourcePosition end() const noexcept override;
  TokenKind tokenKind() const noexcept override;
  std::span<const NodePtr> children() const noexcept override;

private:
  Identifier identifier_;
};

class AnnotationNode final : public Node {
public:
  explicit AnnotationNode(Annotation annotation);

  const Annotation &value() const noexcept;
  NodeKind kind() const noexcept override;
  std::string_view text() const noexcept override;
  SourcePosition begin() const noexcept override;
  SourcePosition end() const noexcept override;
  TokenKind tokenKind() const noexcept override;
  std::span<const NodePtr> children() const noexcept override;

private:
  Annotation annotation_;
};

} // namespace gaia::frontend::ast

#endif // GAIA_FRONTEND_AST_AST_H
