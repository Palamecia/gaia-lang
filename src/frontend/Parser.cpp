#include "gaia/frontend/Parser.h"

#include <ostream>
#include <string>
#include <string_view>
#include <utility>

namespace gaia::frontend {
namespace {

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

bool isOpeningDelimiter(const Token &token) {
  return token.kind == TokenKind::Punctuation &&
         (token.text == "(" || token.text == "[" || token.text == "{");
}

bool isClosingDelimiter(const Token &token) {
  return token.kind == TokenKind::Punctuation &&
         (token.text == ")" || token.text == "]" || token.text == "}");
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

std::string_view groupName(char openingDelimiter) {
  switch (openingDelimiter) {
  case '(':
    return "ParenthesizedGroup";
  case '[':
    return "BracketedGroup";
  case '{':
    return "BraceGroup";
  default:
    return "DelimitedGroup";
  }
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

ParseError makeError(const Token &token, std::string message) {
  return ParseError{token.begin, std::move(message)};
}

} // namespace

Parser::Parser(std::span<const Token> tokens) : tokens_(tokens) {
}

std::expected<void, ParseError> Parser::parse(std::ostream &output) {
  if (tokens_.empty() || tokens_.back().kind != TokenKind::EndOfFile) {
    const SourcePosition position =
        tokens_.empty() ? SourcePosition{} : tokens_.back().end;
    return std::unexpected(
        ParseError{position, "token stream is missing its end-of-file marker"});
  }

  output << "TranslationUnit\n";
  return parseScope(output, '\0', 1);
}

std::expected<void, ParseError> Parser::parseScope(std::ostream &output,
                                                   char closingDelimiter,
                                                   std::size_t indentation) {
  while (cursor_ < tokens_.size()) {
    const Token &token = tokens_[cursor_];

    if (token.kind == TokenKind::EndOfFile) {
      if (closingDelimiter != '\0') {
        return std::unexpected(makeError(token, std::string("expected '") +
                                                    closingDelimiter +
                                                    "' before end of file"));
      }
      ++cursor_;
      if (cursor_ != tokens_.size()) {
        return std::unexpected(makeError(
            tokens_[cursor_], "tokens found after end-of-file marker"));
      }
      return {};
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

      printIndentation(output, indentation - 1);
      output << "EndGroup ";
      printEscapedText(output, token.text);
      output << " [" << token.begin.line << ':' << token.begin.column << "]\n";
      ++cursor_;
      return {};
    }

    if (isOpeningDelimiter(token)) {
      const char openingDelimiter = token.text.front();
      printIndentation(output, indentation);
      output << groupName(openingDelimiter) << ' ';
      printEscapedText(output, token.text);
      output << " [" << token.begin.line << ':' << token.begin.column << "]\n";
      ++cursor_;

      if (auto result = parseScope(output, matchingDelimiter(openingDelimiter),
                                   indentation + 1);
          !result)
        return result;
      continue;
    }

    printIndentation(output, indentation);
    output << tokenKindName(token.kind) << ' ';
    printEscapedText(output, token.text);
    output << " [" << token.begin.line << ':' << token.begin.column << "]\n";
    ++cursor_;
  }

  return std::unexpected(
      ParseError{SourcePosition{}, "token stream ended unexpectedly"});
}

} // namespace gaia::frontend
