#ifndef GAIA_FRONTEND_PARSER_H
#define GAIA_FRONTEND_PARSER_H

#include "gaia/frontend/Lexer.h"
#include "gaia/frontend/ast/AST.h"

#include <cstddef>
#include <expected>
#include <iosfwd>
#include <span>
#include <string>
#include <vector>

namespace gaia::frontend {

struct ParseError {
  SourcePosition position;
  std::string message;
};

class Parser {
public:
  explicit Parser(std::span<const Token> tokens);

  std::expected<std::unique_ptr<ast::TranslationUnit>, ParseError> parse();

private:
  std::expected<std::vector<ast::NodePtr>, ParseError>
  parseItems(char closingDelimiter, ast::NodeKind scopeKind,
             char separator = '\0');
  std::expected<ast::NodePtr, ParseError>
  parseDelimitedGroup(const Token &openingToken, ast::NodeKind groupKind);

  std::span<const Token> tokens_;
  std::size_t cursor_ = 0;
};

void printAst(const ast::TranslationUnit &translationUnit,
              std::ostream &output);

} // namespace gaia::frontend

#endif // GAIA_FRONTEND_PARSER_H
