#include "gaia/frontend/Parser.h"

#include <algorithm>
#include <iterator>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>

namespace gaia::frontend {

namespace {

template <ast::NodeKind Kind>
ast::NodePtr makeTypedNode(std::string_view text, SourcePosition begin,
                           SourcePosition end,
                           std::vector<ast::NodePtr> children) {
  return std::make_unique<ast::TypedNode<Kind>>(text, begin, end,
                                                std::move(children));
}

ast::NodePtr makeCompositeNode(ast::NodeKind kind, std::string_view text,
                               SourcePosition begin, SourcePosition end,
                               std::vector<ast::NodePtr> children) {
  switch (kind) {
  case ast::NodeKind::TranslationUnit:
    return makeTypedNode<ast::NodeKind::TranslationUnit>(text, begin, end,
                                                         std::move(children));
  case ast::NodeKind::Declaration:
    return makeTypedNode<ast::NodeKind::Declaration>(text, begin, end,
                                                     std::move(children));
  case ast::NodeKind::VariableDeclaration:
    return makeTypedNode<ast::NodeKind::VariableDeclaration>(
        text, begin, end, std::move(children));
  case ast::NodeKind::AttributeDeclaration:
    return makeTypedNode<ast::NodeKind::AttributeDeclaration>(
        text, begin, end, std::move(children));
  case ast::NodeKind::FunctionDeclaration:
    return makeTypedNode<ast::NodeKind::FunctionDeclaration>(
        text, begin, end, std::move(children));
  case ast::NodeKind::MethodDeclaration:
    return makeTypedNode<ast::NodeKind::MethodDeclaration>(text, begin, end,
                                                           std::move(children));
  case ast::NodeKind::TypeDeclaration:
    return makeTypedNode<ast::NodeKind::TypeDeclaration>(text, begin, end,
                                                         std::move(children));
  case ast::NodeKind::ScopeDeclaration:
    return makeTypedNode<ast::NodeKind::ScopeDeclaration>(text, begin, end,
                                                          std::move(children));
  case ast::NodeKind::ImportDeclaration:
    return makeTypedNode<ast::NodeKind::ImportDeclaration>(text, begin, end,
                                                           std::move(children));
  case ast::NodeKind::MacroDeclaration:
    return makeTypedNode<ast::NodeKind::MacroDeclaration>(text, begin, end,
                                                          std::move(children));
  case ast::NodeKind::GenericDeclaration:
    return makeTypedNode<ast::NodeKind::GenericDeclaration>(
        text, begin, end, std::move(children));
  case ast::NodeKind::Statement:
    return makeTypedNode<ast::NodeKind::Statement>(text, begin, end,
                                                   std::move(children));
  case ast::NodeKind::BranchStatement:
    return makeTypedNode<ast::NodeKind::BranchStatement>(text, begin, end,
                                                         std::move(children));
  case ast::NodeKind::LoopStatement:
    return makeTypedNode<ast::NodeKind::LoopStatement>(text, begin, end,
                                                       std::move(children));
  case ast::NodeKind::JumpStatement:
    return makeTypedNode<ast::NodeKind::JumpStatement>(text, begin, end,
                                                       std::move(children));
  case ast::NodeKind::DeallocationStatement:
    return makeTypedNode<ast::NodeKind::DeallocationStatement>(
        text, begin, end, std::move(children));
  case ast::NodeKind::BaseInitStatement:
    return makeTypedNode<ast::NodeKind::BaseInitStatement>(text, begin, end,
                                                           std::move(children));
  case ast::NodeKind::Pattern:
    return makeTypedNode<ast::NodeKind::Pattern>(text, begin, end,
                                                 std::move(children));
  case ast::NodeKind::Expression:
    return makeTypedNode<ast::NodeKind::Expression>(text, begin, end,
                                                    std::move(children));
  case ast::NodeKind::LiteralExpression:
    return makeTypedNode<ast::NodeKind::LiteralExpression>(text, begin, end,
                                                           std::move(children));
  case ast::NodeKind::IdentifierExpression:
    return makeTypedNode<ast::NodeKind::IdentifierExpression>(
        text, begin, end, std::move(children));
  case ast::NodeKind::UnaryExpression:
    return makeTypedNode<ast::NodeKind::UnaryExpression>(text, begin, end,
                                                         std::move(children));
  case ast::NodeKind::PostfixExpression:
    return makeTypedNode<ast::NodeKind::PostfixExpression>(text, begin, end,
                                                           std::move(children));
  case ast::NodeKind::BinaryExpression:
    return makeTypedNode<ast::NodeKind::BinaryExpression>(text, begin, end,
                                                          std::move(children));
  case ast::NodeKind::AccessExpression:
    return makeTypedNode<ast::NodeKind::AccessExpression>(text, begin, end,
                                                          std::move(children));
  case ast::NodeKind::CallExpression:
    return makeTypedNode<ast::NodeKind::CallExpression>(text, begin, end,
                                                        std::move(children));
  case ast::NodeKind::ConstructionExpression:
    return makeTypedNode<ast::NodeKind::ConstructionExpression>(
        text, begin, end, std::move(children));
  case ast::NodeKind::ConversionExpression:
    return makeTypedNode<ast::NodeKind::ConversionExpression>(
        text, begin, end, std::move(children));
  case ast::NodeKind::ConditionalExpression:
    return makeTypedNode<ast::NodeKind::ConditionalExpression>(
        text, begin, end, std::move(children));
  case ast::NodeKind::RangeExpression:
    return makeTypedNode<ast::NodeKind::RangeExpression>(text, begin, end,
                                                         std::move(children));
  case ast::NodeKind::AllocationExpression:
    return makeTypedNode<ast::NodeKind::AllocationExpression>(
        text, begin, end, std::move(children));
  case ast::NodeKind::ErrorExpression:
    return makeTypedNode<ast::NodeKind::ErrorExpression>(text, begin, end,
                                                         std::move(children));
  case ast::NodeKind::LambdaExpression:
    return makeTypedNode<ast::NodeKind::LambdaExpression>(text, begin, end,
                                                          std::move(children));
  case ast::NodeKind::RequiresExpression:
    return makeTypedNode<ast::NodeKind::RequiresExpression>(
        text, begin, end, std::move(children));
  case ast::NodeKind::FoldExpression:
    return makeTypedNode<ast::NodeKind::FoldExpression>(text, begin, end,
                                                        std::move(children));
  case ast::NodeKind::Block:
    return makeTypedNode<ast::NodeKind::Block>(text, begin, end,
                                               std::move(children));
  case ast::NodeKind::TypeBody:
    return makeTypedNode<ast::NodeKind::TypeBody>(text, begin, end,
                                                  std::move(children));
  case ast::NodeKind::ParameterList:
    return makeTypedNode<ast::NodeKind::ParameterList>(text, begin, end,
                                                       std::move(children));
  case ast::NodeKind::ArgumentList:
    return makeTypedNode<ast::NodeKind::ArgumentList>(text, begin, end,
                                                      std::move(children));
  case ast::NodeKind::IndexArgumentList:
    return makeTypedNode<ast::NodeKind::IndexArgumentList>(text, begin, end,
                                                           std::move(children));
  case ast::NodeKind::ConditionGroup:
    return makeTypedNode<ast::NodeKind::ConditionGroup>(text, begin, end,
                                                        std::move(children));
  case ast::NodeKind::TypeSyntax:
    return makeTypedNode<ast::NodeKind::TypeSyntax>(text, begin, end,
                                                    std::move(children));
  case ast::NodeKind::ArrayLiteral:
    return makeTypedNode<ast::NodeKind::ArrayLiteral>(text, begin, end,
                                                      std::move(children));
  case ast::NodeKind::DelimitedGroup:
    return makeTypedNode<ast::NodeKind::DelimitedGroup>(text, begin, end,
                                                        std::move(children));
  case ast::NodeKind::Parameter:
    return makeTypedNode<ast::NodeKind::Parameter>(text, begin, end,
                                                   std::move(children));
  case ast::NodeKind::Annotation:
  case ast::NodeKind::Identifier:
  case ast::NodeKind::Literal:
  case ast::NodeKind::Operator:
  case ast::NodeKind::Punctuation:
  case ast::NodeKind::Token:
    break;
  }
  return std::make_unique<ast::SyntaxNode>(kind, text, begin, end,
                                           std::move(children));
}

ast::NodePtr makeTokenNode(const Token &token) {
  const ast::Symbol symbol{token.text, token.begin, token.end};
  switch (token.kind) {
  case TokenKind::Identifier:
    return std::make_unique<ast::IdentifierNode>(ast::Identifier{symbol, {}});
  case TokenKind::Annotation:
    return std::make_unique<ast::AnnotationNode>(ast::Annotation{
        ast::Symbol{token.text.substr(1), token.begin, token.end}, {}});
  case TokenKind::IntegerLiteral:
  case TokenKind::FloatingLiteral:
  case TokenKind::CharacterLiteral:
  case TokenKind::StringLiteral:
    return std::make_unique<ast::TokenNode>(ast::NodeKind::Literal, token);
  case TokenKind::Operator:
    return std::make_unique<ast::TokenNode>(ast::NodeKind::Operator, token);
  case TokenKind::Punctuation:
    return std::make_unique<ast::TokenNode>(ast::NodeKind::Punctuation, token);
  case TokenKind::Keyword:
  case TokenKind::EndOfFile:
    return std::make_unique<ast::TokenNode>(ast::NodeKind::Token, token);
  }
  return std::make_unique<ast::TokenNode>(ast::NodeKind::Token, token);
}

char matchingDelimiter(char openingDelimiter) {
  switch (openingDelimiter) {
  case '(':
    return ')';
  case '[':
    return ']';
  case '{':
    return '}';
  default:
    return '\0';
  }
}

bool isOpeningDelimiter(const Token &token) {
  return token.kind == TokenKind::Punctuation &&
         (token.text == "(" || token.text == "[" || token.text == "{");
}

bool isClosingDelimiter(const Token &token) {
  return token.kind == TokenKind::Punctuation &&
         (token.text == ")" || token.text == "]" || token.text == "}");
}

std::string_view tokenKindName(TokenKind kind) {
  switch (kind) {
  case TokenKind::Identifier:
    return "Identifier";
  case TokenKind::Keyword:
    return "Keyword";
  case TokenKind::Annotation:
    return "Annotation";
  case TokenKind::IntegerLiteral:
    return "IntegerLiteral";
  case TokenKind::FloatingLiteral:
    return "FloatingLiteral";
  case TokenKind::CharacterLiteral:
    return "CharacterLiteral";
  case TokenKind::StringLiteral:
    return "StringLiteral";
  case TokenKind::Operator:
    return "Operator";
  case TokenKind::Punctuation:
    return "Punctuation";
  case TokenKind::EndOfFile:
    return "EndOfFile";
  }
  return "Unknown";
}

bool isDeclarationKeyword(std::string_view text) {
  return text == "class" || text == "concept" || text == "const" ||
         text == "enum" || text == "extend" || text == "fn" ||
         text == "import" || text == "let" || text == "macro" ||
         text == "module" || text == "namespace" || text == "static" ||
         text == "struct" || text == "type" || text == "specialize";
}

bool isStatementKeyword(std::string_view text) {
  return text == "break" || text == "case" || text == "continue" ||
         text == "default" || text == "delete" || text == "do" ||
         text == "for" || text == "if" || text == "match" || text == "return" ||
         text == "switch" || text == "throw" || text == "try" ||
         text == "while";
}

bool isDeclarationNode(ast::NodeKind kind) {
  return kind == ast::NodeKind::Declaration ||
         kind == ast::NodeKind::VariableDeclaration ||
         kind == ast::NodeKind::AttributeDeclaration ||
         kind == ast::NodeKind::FunctionDeclaration ||
         kind == ast::NodeKind::MethodDeclaration ||
         kind == ast::NodeKind::TypeDeclaration ||
         kind == ast::NodeKind::ScopeDeclaration ||
         kind == ast::NodeKind::ImportDeclaration ||
         kind == ast::NodeKind::MacroDeclaration ||
         kind == ast::NodeKind::GenericDeclaration;
}

bool isStatementNode(ast::NodeKind kind) {
  return kind == ast::NodeKind::Statement ||
         kind == ast::NodeKind::BranchStatement ||
         kind == ast::NodeKind::LoopStatement ||
         kind == ast::NodeKind::JumpStatement ||
         kind == ast::NodeKind::DeallocationStatement ||
         kind == ast::NodeKind::BaseInitStatement;
}

ast::NodeKind classifyExpression(const std::vector<ast::NodePtr> &children) {
  if (children.empty())
    return ast::NodeKind::Expression;

  const ast::Node &first = *children.front();
  if (first.kind() == ast::NodeKind::Literal)
    return ast::NodeKind::LiteralExpression;
  if (first.text() == "true" || first.text() == "false" ||
      first.text() == "null")
    return ast::NodeKind::LiteralExpression;
  if (first.kind() == ast::NodeKind::Identifier && children.size() == 1)
    return ast::NodeKind::IdentifierExpression;
  if (first.kind() == ast::NodeKind::DelimitedGroup ||
      first.kind() == ast::NodeKind::ArrayLiteral)
    return ast::NodeKind::LiteralExpression;
  if (first.text() == "new")
    return ast::NodeKind::AllocationExpression;
  if (first.text() == "try" || first.text() == "catch")
    return ast::NodeKind::ErrorExpression;
  if (first.text() == "requires")
    return ast::NodeKind::RequiresExpression;
  if (first.text() == "move" || first.kind() == ast::NodeKind::Operator) {
    if ((first.text() == "-" || first.text() == "+") && children.size() > 1 &&
        children[1]->kind() == ast::NodeKind::Literal)
      return ast::NodeKind::LiteralExpression;
    return ast::NodeKind::UnaryExpression;
  }

  if (children.size() > 1 &&
      children.back()->kind() == ast::NodeKind::Operator &&
      (children.back()->text() == "++" || children.back()->text() == "--"))
    return ast::NodeKind::PostfixExpression;
  if (children.size() > 1 && children.back()->text() == "...")
    return ast::NodeKind::PostfixExpression;

  for (std::size_t index = 0; index < children.size(); ++index) {
    const ast::Node &child = *children[index];
    if (child.text() == "?")
      return ast::NodeKind::ConditionalExpression;
    if (child.text() == ".." || child.text() == "...")
      return ast::NodeKind::RangeExpression;
    if (child.text() == "as")
      return ast::NodeKind::ConversionExpression;
  }

  if (children.size() > 1 &&
      (children[1]->kind() == ast::NodeKind::ArgumentList ||
       children[1]->kind() == ast::NodeKind::IndexArgumentList)) {
    if (children[1]->text() == "(" || children[1]->text() == "[")
      return ast::NodeKind::CallExpression;
  }

  if (children.size() > 1 && children[1]->kind() == ast::NodeKind::Operator &&
      (children[1]->text() == "." || children[1]->text() == "->" ||
       children[1]->text() == "?."))
    return ast::NodeKind::AccessExpression;
  if (children.size() > 1 && children[1]->kind() == ast::NodeKind::Block)
    return ast::NodeKind::ConstructionExpression;

  if (std::any_of(children.begin(), children.end(),
                  [](const ast::NodePtr &node) {
                    return node->kind() == ast::NodeKind::Operator;
                  }))
    return ast::NodeKind::BinaryExpression;
  return ast::NodeKind::Expression;
}

ast::NodeKind classifyItem(const std::vector<ast::NodePtr> &children,
                           ast::NodeKind scopeKind) {
  if (children.empty())
    return ast::NodeKind::Expression;

  if (children.front()->text() == "{")
    return ast::NodeKind::Block;

  bool sawModifier = false;
  for (std::size_t index = 0; index < children.size(); ++index) {
    const ast::Node &child = *children[index];
    if (!child.children().empty() || child.kind() == ast::NodeKind::Block ||
        child.kind() == ast::NodeKind::TypeBody ||
        child.kind() == ast::NodeKind::DelimitedGroup) {
      if (sawModifier)
        continue;
      break;
    }
    if (child.text() == "pub" || child.text() == "export" ||
        child.text() == "virtual" || child.text() == "final" ||
        child.text() == "implicit" || child.text() == "mut" ||
        child.text().starts_with("@")) {
      sawModifier = true;
      continue;
    }
    if (sawModifier && child.kind() == ast::NodeKind::Literal)
      continue;
    if (child.text() == "fn")
      return scopeKind == ast::NodeKind::TypeBody
                 ? ast::NodeKind::MethodDeclaration
                 : ast::NodeKind::FunctionDeclaration;
    if (child.text() == "init" || child.text() == "deinit")
      return ast::NodeKind::MethodDeclaration;
    if (child.text() == "class" || child.text() == "struct" ||
        child.text() == "enum" || child.text() == "type")
      return ast::NodeKind::TypeDeclaration;
    if (child.text() == "static" && index + 1 < children.size() &&
        children[index + 1]->text() == "fn")
      return ast::NodeKind::MethodDeclaration;
    if (child.text() == "let" || child.text() == "static" ||
        child.text() == "const")
      return ast::NodeKind::VariableDeclaration;
    if (child.text() == "namespace" || child.text() == "module" ||
        child.text() == "extend")
      return ast::NodeKind::ScopeDeclaration;
    if (child.text() == "import")
      return ast::NodeKind::ImportDeclaration;
    if (child.text() == "macro")
      return ast::NodeKind::MacroDeclaration;
    if (child.text() == "concept" || child.text() == "specialize")
      return ast::NodeKind::GenericDeclaration;
    if (isDeclarationKeyword(child.text()))
      return ast::NodeKind::Declaration;
    if (child.text() == "if" || child.text() == "switch" ||
        child.text() == "match")
      return ast::NodeKind::BranchStatement;
    if (child.text() == "for" || child.text() == "while" ||
        child.text() == "do")
      return ast::NodeKind::LoopStatement;
    if (child.text() == "break" || child.text() == "continue" ||
        child.text() == "return" || child.text() == "throw")
      return ast::NodeKind::JumpStatement;
    if (child.text() == "delete")
      return ast::NodeKind::DeallocationStatement;
    if (child.text() == "case" || child.text() == "default")
      return ast::NodeKind::BranchStatement;
    if (isStatementKeyword(child.text()))
      return ast::NodeKind::Statement;
    break;
  }

  if ((scopeKind == ast::NodeKind::Block ||
       scopeKind == ast::NodeKind::TypeBody) &&
      children.size() > 1 && children[0]->kind() == ast::NodeKind::Identifier &&
      children[1]->text() == ":")
    return ast::NodeKind::AttributeDeclaration;
  if (scopeKind == ast::NodeKind::ParameterList)
    return ast::NodeKind::Parameter;

  if (scopeKind == ast::NodeKind::TranslationUnit)
    return ast::NodeKind::Declaration;
  return classifyExpression(children);
}

using NodeList = std::vector<ast::NodePtr>;

std::string_view firstIdentifier(const NodeList &children,
                                 NodeList::const_iterator begin) {
  const auto identifier =
      std::find_if(begin, children.end(), [](const ast::NodePtr &child) {
        return child->kind() == ast::NodeKind::Identifier;
      });
  return identifier == children.end() ? std::string_view{}
                                      : (*identifier)->text();
}

std::string_view firstIdentifier(const NodeList &children) {
  return firstIdentifier(children, children.begin());
}

std::string_view scopeDeclarationText(const NodeList &children) {
  const auto extend = std::find_if(
      children.begin(), children.end(),
      [](const ast::NodePtr &child) { return child->text() == "extend"; });
  if (extend == children.end())
    return firstIdentifier(children);

  auto target = std::next(extend);
  if (target != children.end() && (*target)->text() == "<") {
    std::size_t depth = 0;
    for (; target != children.end(); ++target) {
      if ((*target)->text() == "<") {
        ++depth;
      } else if ((*target)->text() == ">" && --depth == 0) {
        ++target;
        break;
      }
    }
  }
  return firstIdentifier(children, target);
}

std::string_view itemText(ast::NodeKind kind, const NodeList &children) {
  if (kind == ast::NodeKind::Parameter) {
    const auto name = std::find_if(
        children.begin(), children.end(), [](const ast::NodePtr &child) {
          return child->kind() == ast::NodeKind::Identifier ||
                 child->text() == "self";
        });
    if (name != children.end())
      return (*name)->text();
  }

  if (kind == ast::NodeKind::FunctionDeclaration ||
      kind == ast::NodeKind::MethodDeclaration) {
    const auto specialMethod = std::find_if(
        children.begin(), children.end(), [](const ast::NodePtr &child) {
          return child->text() == "init" || child->text() == "deinit";
        });
    if (specialMethod != children.end())
      return (*specialMethod)->text();

    const auto functionKeyword = std::find_if(
        children.begin(), children.end(),
        [](const ast::NodePtr &child) { return child->text() == "fn"; });
    if (functionKeyword != children.end() &&
        std::next(functionKeyword) != children.end()) {
      const ast::Node &name = **std::next(functionKeyword);
      if (name.kind() == ast::NodeKind::ArrayLiteral)
        return "[]";
      if (name.kind() == ast::NodeKind::ParameterList)
        return "()";
      if (name.kind() == ast::NodeKind::Identifier ||
          name.kind() == ast::NodeKind::Operator)
        return name.text();
    }
  }

  switch (kind) {
  case ast::NodeKind::Declaration:
  case ast::NodeKind::VariableDeclaration:
  case ast::NodeKind::AttributeDeclaration:
  case ast::NodeKind::TypeDeclaration:
  case ast::NodeKind::ImportDeclaration:
  case ast::NodeKind::MacroDeclaration:
  case ast::NodeKind::GenericDeclaration: {
    const std::string_view name = firstIdentifier(children);
    if (!name.empty())
      return name;
    break;
  }
  case ast::NodeKind::ScopeDeclaration: {
    const std::string_view name = scopeDeclarationText(children);
    if (!name.empty())
      return name;
    break;
  }
  default:
    break;
  }

  return children.front()->text();
}

void printIndentation(std::ostream &output, std::size_t indentation) {
  for (std::size_t index = 0; index < indentation; ++index)
    output << "  ";
}

void printEscapedText(std::ostream &output, std::string_view text) {
  constexpr std::string_view hexadecimal = "0123456789ABCDEF";
  output << '"';
  for (const unsigned char character : text) {
    switch (character) {
    case '\\':
      output << "\\\\";
      break;
    case '"':
      output << "\\\"";
      break;
    case '\n':
      output << "\\n";
      break;
    case '\r':
      output << "\\r";
      break;
    case '\t':
      output << "\\t";
      break;
    default:
      if (character < 0x20 || character == 0x7F) {
        output << "\\x" << hexadecimal[character >> 4]
               << hexadecimal[character & 0x0F];
      } else {
        output << static_cast<char>(character);
      }
      break;
    }
  }
  output << '"';
}

std::string_view nodeKindName(ast::NodeKind kind) {
  switch (kind) {
  case ast::NodeKind::TranslationUnit:
    return "TranslationUnit";
  case ast::NodeKind::Declaration:
    return "Declaration";
  case ast::NodeKind::VariableDeclaration:
    return "VariableDeclaration";
  case ast::NodeKind::AttributeDeclaration:
    return "AttributeDeclaration";
  case ast::NodeKind::FunctionDeclaration:
    return "FunctionDeclaration";
  case ast::NodeKind::MethodDeclaration:
    return "MethodDeclaration";
  case ast::NodeKind::TypeDeclaration:
    return "TypeDeclaration";
  case ast::NodeKind::ScopeDeclaration:
    return "ScopeDeclaration";
  case ast::NodeKind::ImportDeclaration:
    return "ImportDeclaration";
  case ast::NodeKind::MacroDeclaration:
    return "MacroDeclaration";
  case ast::NodeKind::GenericDeclaration:
    return "GenericDeclaration";
  case ast::NodeKind::Statement:
    return "Statement";
  case ast::NodeKind::BranchStatement:
    return "BranchStatement";
  case ast::NodeKind::LoopStatement:
    return "LoopStatement";
  case ast::NodeKind::JumpStatement:
    return "JumpStatement";
  case ast::NodeKind::DeallocationStatement:
    return "DeallocationStatement";
  case ast::NodeKind::BaseInitStatement:
    return "BaseInitStatement";
  case ast::NodeKind::Pattern:
    return "Pattern";
  case ast::NodeKind::Expression:
    return "Expression";
  case ast::NodeKind::LiteralExpression:
    return "LiteralExpression";
  case ast::NodeKind::IdentifierExpression:
    return "IdentifierExpression";
  case ast::NodeKind::UnaryExpression:
    return "UnaryExpression";
  case ast::NodeKind::PostfixExpression:
    return "PostfixExpression";
  case ast::NodeKind::BinaryExpression:
    return "BinaryExpression";
  case ast::NodeKind::AccessExpression:
    return "AccessExpression";
  case ast::NodeKind::CallExpression:
    return "CallExpression";
  case ast::NodeKind::ConstructionExpression:
    return "ConstructionExpression";
  case ast::NodeKind::ConversionExpression:
    return "ConversionExpression";
  case ast::NodeKind::ConditionalExpression:
    return "ConditionalExpression";
  case ast::NodeKind::RangeExpression:
    return "RangeExpression";
  case ast::NodeKind::AllocationExpression:
    return "AllocationExpression";
  case ast::NodeKind::ErrorExpression:
    return "ErrorExpression";
  case ast::NodeKind::LambdaExpression:
    return "LambdaExpression";
  case ast::NodeKind::RequiresExpression:
    return "RequiresExpression";
  case ast::NodeKind::FoldExpression:
    return "FoldExpression";
  case ast::NodeKind::Annotation:
    return "Annotation";
  case ast::NodeKind::Block:
    return "Block";
  case ast::NodeKind::TypeBody:
    return "TypeBody";
  case ast::NodeKind::ParameterList:
    return "ParameterList";
  case ast::NodeKind::ArgumentList:
    return "ArgumentList";
  case ast::NodeKind::IndexArgumentList:
    return "IndexArgumentList";
  case ast::NodeKind::ConditionGroup:
    return "ConditionGroup";
  case ast::NodeKind::TypeSyntax:
    return "TypeSyntax";
  case ast::NodeKind::ArrayLiteral:
    return "ArrayLiteral";
  case ast::NodeKind::DelimitedGroup:
    return "DelimitedGroup";
  case ast::NodeKind::Parameter:
    return "Parameter";
  case ast::NodeKind::Identifier:
    return "Identifier";
  case ast::NodeKind::Literal:
    return "Literal";
  case ast::NodeKind::Operator:
    return "Operator";
  case ast::NodeKind::Punctuation:
    return "Punctuation";
  case ast::NodeKind::Token:
    return "Token";
  }
  return "Unknown";
}

void printNode(const ast::Node &node, std::ostream &output,
               std::size_t indentation) {
  printIndentation(output, indentation);
  if (node.kind() == ast::NodeKind::Identifier ||
      node.kind() == ast::NodeKind::Annotation ||
      node.kind() == ast::NodeKind::Literal ||
      node.kind() == ast::NodeKind::Operator ||
      node.kind() == ast::NodeKind::Punctuation ||
      node.kind() == ast::NodeKind::Token) {
    output << nodeKindName(node.kind()) << '('
           << tokenKindName(node.tokenKind()) << ") ";
  } else {
    output << nodeKindName(node.kind()) << ' ';
  }
  printEscapedText(output, node.text());
  output << " [" << node.begin().line << ':' << node.begin().column << "]\n";
  for (const ast::NodePtr &child : node.children())
    printNode(*child, output, indentation + 1);
}

ParseError makeError(const Token &token, std::string message) {
  return ParseError{token.begin, std::move(message)};
}

} // namespace

Parser::Parser(std::span<const Token> tokens) : tokens_(tokens) {
}

std::expected<std::unique_ptr<ast::TranslationUnit>, ParseError>
Parser::parse() {
  if (tokens_.empty() || tokens_.back().kind != TokenKind::EndOfFile) {
    const SourcePosition position =
        tokens_.empty() ? SourcePosition{} : tokens_.back().end;
    return std::unexpected(
        ParseError{position, "token stream is missing its end-of-file marker"});
  }

  auto items = parseItems('\0', ast::NodeKind::TranslationUnit);
  if (!items)
    return std::unexpected(items.error());
  const SourcePosition begin =
      items->empty() ? SourcePosition{} : items->front()->begin();
  const SourcePosition end =
      items->empty() ? SourcePosition{} : items->back()->end();
  return std::make_unique<ast::TranslationUnit>("TranslationUnit", begin, end,
                                                std::move(*items));
}

std::expected<std::vector<ast::NodePtr>, ParseError>
Parser::parseItems(char closingDelimiter, ast::NodeKind scopeKind,
                   char separator) {
  std::vector<ast::NodePtr> items;
  std::vector<ast::NodePtr> children;
  SourcePosition itemBegin;
  SourcePosition itemEnd;
  bool hasItemPosition = false;

  auto finishItem = [&] {
    if (children.empty())
      return;
    const ast::NodeKind kind = classifyItem(children, scopeKind);
    const std::string_view text = itemText(kind, children);
    items.push_back(
        makeCompositeNode(kind, text, itemBegin, itemEnd, std::move(children)));
    children.clear();
    hasItemPosition = false;
  };

  while (cursor_ < tokens_.size()) {
    const Token &token = tokens_[cursor_];
    if (token.kind == TokenKind::EndOfFile) {
      if (closingDelimiter != '\0') {
        return std::unexpected(makeError(token, std::string("expected '") +
                                                    closingDelimiter +
                                                    "' before end of file"));
      }
      finishItem();
      ++cursor_;
      if (cursor_ != tokens_.size()) {
        return std::unexpected(makeError(
            tokens_[cursor_], "tokens found after end-of-file marker"));
      }
      return items;
    }

    if (isClosingDelimiter(token)) {
      const char actualDelimiter = token.text.front();
      if (actualDelimiter != closingDelimiter) {
        if (closingDelimiter == '\0') {
          return std::unexpected(
              makeError(token, std::string("unexpected closing delimiter '") +
                                   actualDelimiter + "'"));
        }
        return std::unexpected(
            makeError(token, std::string("expected '") + closingDelimiter +
                                 "' before '" + actualDelimiter + "'"));
      }
      finishItem();
      ++cursor_;
      return items;
    }

    if (separator != '\0' && token.kind == TokenKind::Punctuation &&
        token.text.size() == 1 && token.text.front() == separator) {
      if (!hasItemPosition) {
        itemBegin = token.begin;
        hasItemPosition = true;
      }
      itemEnd = token.end;
      children.push_back(makeTokenNode(token));
      ++cursor_;
      finishItem();
      continue;
    }

    if (!hasItemPosition) {
      itemBegin = token.begin;
      hasItemPosition = true;
    }
    itemEnd = token.end;

    if (isOpeningDelimiter(token)) {
      ++cursor_;
      const ast::NodeKind itemKind = classifyItem(children, scopeKind);
      const bool isTypeBody =
          token.text == "{" && itemKind == ast::NodeKind::TypeDeclaration;
      ast::NodeKind groupKind = ast::NodeKind::DelimitedGroup;
      if (token.text == "{")
        groupKind = isTypeBody ? ast::NodeKind::TypeBody : ast::NodeKind::Block;
      else if (token.text == "(") {
        const bool hasFunctionKeyword = std::any_of(
            children.begin(), children.end(), [](const ast::NodePtr &child) {
              return child->text() == "fn" || child->text() == "init" ||
                     child->text() == "deinit";
            });
        const bool hasConditionKeyword = std::any_of(
            children.begin(), children.end(), [](const ast::NodePtr &child) {
              return child->text() == "if" || child->text() == "while" ||
                     child->text() == "for" || child->text() == "switch";
            });
        if (hasFunctionKeyword)
          groupKind = ast::NodeKind::ParameterList;
        else if (hasConditionKeyword)
          groupKind = ast::NodeKind::ConditionGroup;
        else if (!children.empty() &&
                 (children.back()->kind() == ast::NodeKind::Identifier ||
                  children.back()->kind() == ast::NodeKind::DelimitedGroup))
          groupKind = ast::NodeKind::ArgumentList;
      } else if (token.text == "[") {
        if (children.empty())
          groupKind = ast::NodeKind::ArrayLiteral;
        else if (children.back()->text() == ":")
          groupKind = ast::NodeKind::TypeSyntax;
        else if (children.back()->kind() == ast::NodeKind::Identifier)
          groupKind = ast::NodeKind::IndexArgumentList;
        else
          groupKind = ast::NodeKind::ArrayLiteral;
      }
      auto group = parseDelimitedGroup(token, groupKind);
      if (!group)
        return std::unexpected(group.error());
      itemEnd = (*group)->end();
      const bool isBody =
          token.text == "{" &&
          (children.empty() || scopeKind == ast::NodeKind::TranslationUnit ||
           isDeclarationNode(itemKind) || isStatementNode(itemKind));
      children.push_back(std::move(*group));
      if (isBody)
        finishItem();
      continue;
    }

    children.push_back(makeTokenNode(token));
    ++cursor_;

    if (token.kind == TokenKind::Punctuation && token.text == ";")
      finishItem();
  }

  return std::unexpected(
      ParseError{SourcePosition{}, "token stream ended unexpectedly"});
}

std::expected<ast::NodePtr, ParseError>
Parser::parseDelimitedGroup(const Token &openingToken,
                            ast::NodeKind groupKind) {
  const char openingDelimiter = openingToken.text.front();
  const char closingDelimiter = matchingDelimiter(openingDelimiter);
  const char separator = openingDelimiter == '{' ? '\0' : ',';
  auto children = parseItems(closingDelimiter, groupKind, separator);
  if (!children)
    return std::unexpected(children.error());

  SourcePosition end = openingToken.end;
  if (cursor_ > 0 && cursor_ - 1 < tokens_.size())
    end = tokens_[cursor_ - 1].end;

  return makeCompositeNode(groupKind, openingToken.text, openingToken.begin,
                           end, std::move(*children));
}

void printAst(const ast::TranslationUnit &translationUnit,
              std::ostream &output) {
  printNode(translationUnit, output, 0);
}

} // namespace gaia::frontend
