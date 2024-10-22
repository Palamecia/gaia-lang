#ifndef GAIA_FRONTEND_LEXER_H
#define GAIA_FRONTEND_LEXER_H

#include <cstddef>
#include <expected>
#include <string>
#include <string_view>
#include <vector>

namespace gaia::frontend {

enum class TokenKind {
  Identifier,
  Keyword,
  Annotation,
  IntegerLiteral,
  FloatingLiteral,
  CharacterLiteral,
  StringLiteral,
  Operator,
  Punctuation,
  EndOfFile
};

struct SourcePosition {
  std::size_t offset = 0;
  std::size_t line = 1;
  std::size_t column = 1;
};

struct Token {
  TokenKind kind;
  std::string_view text;
  SourcePosition begin;
  SourcePosition end;
};

struct LexError {
  SourcePosition position;
  std::string message;
};

class Lexer {
public:
  explicit Lexer(std::string_view source);

  std::expected<std::vector<Token>, LexError> lex() const;

private:
  std::string_view source_;
};

} // namespace gaia::frontend

#endif // GAIA_FRONTEND_LEXER_H
