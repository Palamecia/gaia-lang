#ifndef GAIA_FRONTEND_PARSER_H
#define GAIA_FRONTEND_PARSER_H

#include "gaia/frontend/Lexer.h"

#include <cstddef>
#include <expected>
#include <iosfwd>
#include <span>
#include <string>

namespace gaia::frontend {

struct ParseError {
  SourcePosition position;
  std::string message;
};

class Parser {
public:
  explicit Parser(std::span<const Token> tokens);

  std::expected<void, ParseError> parse(std::ostream &output);

private:
  std::expected<void, ParseError> parseScope(std::ostream &output,
                                             char closingDelimiter,
                                             std::size_t indentation);

  std::span<const Token> tokens_;
  std::size_t cursor_ = 0;
};

} // namespace gaia::frontend

#endif // GAIA_FRONTEND_PARSER_H
