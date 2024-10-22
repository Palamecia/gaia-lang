#include "gaia/frontend/Lexer.h"

#include <unicode/uchar.h>

#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <utility>

namespace gaia::frontend {
namespace {

struct CodePoint {
  UChar32 value;
  std::size_t length;
};

std::optional<CodePoint> decodeUtf8(std::string_view source,
                                    std::size_t offset) {
  if (offset >= source.size())
    return std::nullopt;

  const auto first = static_cast<unsigned char>(source[offset]);
  if (first < 0x80)
    return CodePoint{first, 1};

  std::size_t length = 0;
  UChar32 value = 0;
  if ((first & 0xE0) == 0xC0) {
    length = 2;
    value = first & 0x1F;
  } else if ((first & 0xF0) == 0xE0) {
    length = 3;
    value = first & 0x0F;
  } else if ((first & 0xF8) == 0xF0) {
    length = 4;
    value = first & 0x07;
  } else {
    return std::nullopt;
  }

  if (offset + length > source.size())
    return std::nullopt;

  for (std::size_t index = 1; index < length; ++index) {
    const auto continuation =
        static_cast<unsigned char>(source[offset + index]);
    if ((continuation & 0xC0) != 0x80)
      return std::nullopt;
    value = (value << 6) | (continuation & 0x3F);
  }

  if ((length == 2 && value < 0x80) || (length == 3 && value < 0x800) ||
      (length == 4 && value < 0x10000) || value > 0x10FFFF ||
      (value >= 0xD800 && value <= 0xDFFF))
    return std::nullopt;

  return CodePoint{value, length};
}

bool isLineBreak(UChar32 value) {
  return value == 0x0A || value == 0x0D || value == 0x85 || value == 0x2028 ||
         value == 0x2029;
}

bool isIdentifierStart(UChar32 value) {
  return value == '_' || u_hasBinaryProperty(value, UCHAR_ID_START);
}

bool isIdentifierContinue(UChar32 value) {
  return u_hasBinaryProperty(value, UCHAR_ID_CONTINUE);
}

bool isAsciiDigit(char value) {
  return value >= '0' && value <= '9';
}

char toLowerAscii(char value) {
  if (value >= 'A' && value <= 'Z')
    return static_cast<char>(value - 'A' + 'a');
  return value;
}

bool isKeyword(std::string_view text) {
  static constexpr std::array keywords = {
      "class",    "concept",  "const",      "enum",      "extend", "fn",
      "let",      "macro",    "static",     "struct",    "type",   "deinit",
      "delete",   "implicit", "init",       "move",      "mut",    "new",
      "export",   "import",   "module",     "namespace", "pub",    "final",
      "override", "virtual",  "break",      "case",      "catch",  "continue",
      "default",  "do",       "else",       "for",       "if",     "in",
      "match",    "return",   "switch",     "throw",     "try",    "while",
      "as",       "requires", "specialize", "false",     "null",   "self",
      "Self",     "true"};
  return std::find(keywords.begin(), keywords.end(), text) != keywords.end();
}

bool isPunctuation(char value) {
  constexpr std::string_view punctuation = "()[]{},;:";
  return punctuation.find(value) != std::string_view::npos;
}

bool isOperatorCharacter(char value) {
  constexpr std::string_view characters = "+-*/%&|^~!<>=?.";
  return characters.find(value) != std::string_view::npos;
}

constexpr std::array OperatorSpellings = {
    "+",  "-",  "*",  "/",  "%",  "&",  "|",  "^",  "~",   "!",   "=",
    "<",  ">",  ".",  "++", "--", "+=", "-=", "*=", "/=",  "%=",  "&=",
    "|=", "^=", "==", "!=", "<=", ">=", "<<", ">>", "<<=", ">>=", "<=>",
    "&&", "||", "??", "?",  "?.", "->", "::", "..", "...", "=>"};

bool isOperator(std::string_view text) {
  return std::find(OperatorSpellings.begin(), OperatorSpellings.end(), text) !=
         OperatorSpellings.end();
}

bool isOperatorPrefix(std::string_view text) {
  return std::any_of(
      OperatorSpellings.begin(), OperatorSpellings.end(),
      [text](auto op) { return std::string_view(op).starts_with(text); });
}

class Scanner {
public:
  explicit Scanner(std::string_view source) : source_(source) {}

  std::expected<std::vector<Token>, LexError> run() {
    std::vector<Token> tokens;
    while (true) {
      if (auto result = skipTrivia(); !result)
        return std::unexpected(result.error());
      if (offset_ == source_.size())
        break;

      auto token = lexToken();
      if (!token)
        return std::unexpected(token.error());
      tokens.push_back(*token);
    }

    tokens.push_back({TokenKind::EndOfFile, {}, position_, position_});
    return tokens;
  }

private:
  std::expected<void, LexError> skipTrivia() {
    while (offset_ < source_.size()) {
      const auto codePoint = decodeUtf8(source_, offset_);
      if (!codePoint)
        return std::unexpected(error("invalid UTF-8 sequence"));

      if (u_isUWhiteSpace(codePoint->value)) {
        advance(*codePoint);
        continue;
      }

      if (source_[offset_] != '/' || offset_ + 1 >= source_.size())
        return {};

      const char next = source_[offset_ + 1];
      if (next == '/') {
        advanceAscii();
        advanceAscii();
        while (offset_ < source_.size()) {
          const auto character = decodeUtf8(source_, offset_);
          if (!character)
            return std::unexpected(error("invalid UTF-8 sequence"));
          if (isLineBreak(character->value))
            break;
          advance(*character);
        }
        continue;
      }

      if (next == '*') {
        const SourcePosition commentStart = position_;
        advanceAscii();
        advanceAscii();
        bool closed = false;
        while (offset_ < source_.size()) {
          if (source_[offset_] == '*' && offset_ + 1 < source_.size() &&
              source_[offset_ + 1] == '/') {
            advanceAscii();
            advanceAscii();
            closed = true;
            break;
          }

          const auto character = decodeUtf8(source_, offset_);
          if (!character)
            return std::unexpected(error("invalid UTF-8 sequence"));
          advance(*character);
        }
        if (!closed)
          return std::unexpected(
              LexError{commentStart, "unterminated block comment"});
        continue;
      }

      return {};
    }
    return {};
  }

  std::expected<Token, LexError> lexToken() {
    const SourcePosition begin = position_;
    const std::size_t start = offset_;

    if (const auto prefix = stringPrefixLength(); prefix != 0) {
      if (source_[offset_ + prefix] == '\'')
        return lexCharacter(begin, start, prefix);
      return lexString(begin, start, prefix);
    }

    if (source_[offset_] == '"')
      return lexString(begin, start, 0);
    if (source_[offset_] == '\'')
      return lexCharacter(begin, start, 0);
    if (source_[offset_] == '@')
      return lexAnnotation(begin, start);

    const auto character = decodeUtf8(source_, offset_);
    if (!character)
      return std::unexpected(error("invalid UTF-8 sequence"));

    if (isAsciiDigit(source_[offset_]))
      return lexNumber(begin, start);
    if (source_[offset_] == '.' && offset_ + 1 < source_.size() &&
        isAsciiDigit(source_[offset_ + 1]))
      return std::unexpected(
          error("floating-point literals require a leading digit"));
    if (isIdentifierStart(character->value))
      return lexIdentifier(begin, start);
    if (isPunctuation(source_[offset_]))
      return lexPunctuation(begin, start);
    if (isOperatorCharacter(source_[offset_]) || source_[offset_] == ':')
      return lexOperator(begin, start);

    return std::unexpected(error("invalid character"));
  }

  std::size_t stringPrefixLength() const {
    for (const std::string_view prefix : {"u8", "u16", "u32"}) {
      if (source_.substr(offset_).starts_with(prefix) &&
          offset_ + prefix.size() < source_.size() &&
          (source_[offset_ + prefix.size()] == '"' ||
           source_[offset_ + prefix.size()] == '\''))
        return prefix.size();
    }
    return 0;
  }

  std::expected<Token, LexError> lexIdentifier(SourcePosition begin,
                                               std::size_t start) {
    const auto first = *decodeUtf8(source_, offset_);
    advance(first);
    while (offset_ < source_.size()) {
      const auto character = decodeUtf8(source_, offset_);
      if (!character)
        return std::unexpected(error("invalid UTF-8 sequence"));
      if (!isIdentifierContinue(character->value))
        break;
      advance(*character);
    }

    const std::string_view text = source_.substr(start, offset_ - start);
    const TokenKind kind =
        isKeyword(text) ? TokenKind::Keyword : TokenKind::Identifier;
    return Token{kind, text, begin, position_};
  }

  std::expected<Token, LexError> lexAnnotation(SourcePosition begin,
                                               std::size_t start) {
    advanceAscii();
    if (offset_ == source_.size())
      return std::unexpected(error("expected annotation identifier after '@'"));

    const auto first = decodeUtf8(source_, offset_);
    if (!first)
      return std::unexpected(error("invalid UTF-8 sequence"));
    if (!isIdentifierStart(first->value))
      return std::unexpected(error("expected annotation identifier after '@'"));

    advance(*first);
    while (offset_ < source_.size()) {
      const auto character = decodeUtf8(source_, offset_);
      if (!character)
        return std::unexpected(error("invalid UTF-8 sequence"));
      if (!isIdentifierContinue(character->value))
        break;
      advance(*character);
    }

    return Token{TokenKind::Annotation, source_.substr(start, offset_ - start),
                 begin, position_};
  }

  std::expected<Token, LexError> lexPunctuation(SourcePosition begin,
                                                std::size_t start) {
    if (source_[offset_] == ':' && offset_ + 1 < source_.size() &&
        source_[offset_ + 1] == ':')
      return lexOperator(begin, start);

    advanceAscii();
    return Token{TokenKind::Punctuation, source_.substr(start, offset_ - start),
                 begin, position_};
  }

  std::expected<Token, LexError> lexOperator(SourcePosition begin,
                                             std::size_t start) {
    std::size_t cursor = offset_;
    std::size_t longestMatch = 0;
    std::string candidate;
    while (cursor < source_.size() &&
           (isOperatorCharacter(source_[cursor]) || source_[cursor] == ':')) {
      candidate.push_back(source_[cursor]);
      ++cursor;
      if (isOperator(candidate))
        longestMatch = candidate.size();
      if (!isOperatorPrefix(candidate))
        break;
    }

    if (longestMatch == 0)
      return std::unexpected(error("invalid operator"));
    while (offset_ < start + longestMatch)
      advanceAscii();

    return Token{TokenKind::Operator, source_.substr(start, longestMatch),
                 begin, position_};
  }

  std::expected<Token, LexError> lexNumber(SourcePosition begin,
                                           std::size_t start) {
    bool isFloating = false;

    if (source_[offset_] == '0' && offset_ + 1 < source_.size()) {
      const char prefix = toLowerAscii(source_[offset_ + 1]);
      if (prefix == 'b' || prefix == 'o' || prefix == 'x') {
        const unsigned radix = prefix == 'b' ? 2 : prefix == 'o' ? 8 : 16;
        advanceAscii();
        advanceAscii();
        if (!scanDigitSequence(radix))
          return std::unexpected(
              error("expected digits after numeric base prefix"));
        scanIntegerSuffix();
        if (hasInvalidNumericContinuation())
          return std::unexpected(
              error("invalid digit or suffix in numeric literal"));
        return Token{TokenKind::IntegerLiteral,
                     source_.substr(start, offset_ - start), begin, position_};
      }
    }

    if (!scanDigitSequence(10))
      return std::unexpected(error("expected decimal digits"));

    if (offset_ + 1 < source_.size() && source_[offset_] == '.' &&
        isAsciiDigit(source_[offset_ + 1])) {
      isFloating = true;
      advanceAscii();
      if (!scanDigitSequence(10))
        return std::unexpected(error("expected digits after decimal point"));
    }

    if (offset_ < source_.size() &&
        (source_[offset_] == 'e' || source_[offset_] == 'E')) {
      isFloating = true;
      advanceAscii();
      if (offset_ < source_.size() &&
          (source_[offset_] == '+' || source_[offset_] == '-'))
        advanceAscii();
      if (!scanDigitSequence(10))
        return std::unexpected(error("expected exponent digits"));
    }

    if (isFloating)
      scanFloatingSuffix();
    else
      scanIntegerSuffix();
    if (hasInvalidNumericContinuation())
      return std::unexpected(
          error("invalid digit or suffix in numeric literal"));

    return Token{isFloating ? TokenKind::FloatingLiteral
                            : TokenKind::IntegerLiteral,
                 source_.substr(start, offset_ - start), begin, position_};
  }

  bool scanDigitSequence(unsigned radix) {
    bool hasDigit = false;
    bool previousWasDigit = false;
    while (offset_ < source_.size()) {
      const char character = source_[offset_];
      if (digitValue(character) < radix) {
        hasDigit = true;
        previousWasDigit = true;
        advanceAscii();
        continue;
      }
      if (character != '_')
        break;

      if (!previousWasDigit || offset_ + 1 >= source_.size() ||
          digitValue(source_[offset_ + 1]) >= radix)
        return false;
      previousWasDigit = false;
      advanceAscii();
    }
    return hasDigit && previousWasDigit;
  }

  static unsigned digitValue(char character) {
    if (character >= '0' && character <= '9')
      return static_cast<unsigned>(character - '0');
    if (character >= 'a' && character <= 'f')
      return static_cast<unsigned>(character - 'a') + 10;
    if (character >= 'A' && character <= 'F')
      return static_cast<unsigned>(character - 'A') + 10;
    return 16;
  }

  void scanIntegerSuffix() {
    static constexpr std::array suffixes = {
        "i8", "i16", "i32", "i64", "u8", "u16", "u32", "u64", "size", "offset"};
    scanSuffix(suffixes);
  }

  void scanFloatingSuffix() {
    static constexpr std::array suffixes = {"f32", "f64"};
    scanSuffix(suffixes);
  }

  template <std::size_t Size>
  void scanSuffix(const std::array<const char *, Size> &suffixes) {
    for (const char *suffix : suffixes) {
      const std::string_view candidate(suffix);
      if (offset_ + candidate.size() > source_.size())
        continue;
      bool matches = true;
      for (std::size_t index = 0; index < candidate.size(); ++index) {
        if (toLowerAscii(source_[offset_ + index]) != candidate[index]) {
          matches = false;
          break;
        }
      }
      if (!matches)
        continue;
      for (std::size_t index = 0; index < candidate.size(); ++index)
        advanceAscii();
      break;
    }
  }

  bool hasInvalidNumericContinuation() const {
    if (offset_ >= source_.size())
      return false;
    const auto character = decodeUtf8(source_, offset_);
    return !character || isIdentifierContinue(character->value);
  }

  std::expected<Token, LexError> lexCharacter(SourcePosition begin,
                                              std::size_t start,
                                              std::size_t prefixLength) {
    const std::string_view prefix = source_.substr(start, prefixLength);
    while (prefixLength-- > 0)
      advanceAscii();
    advanceAscii();
    std::size_t codeUnits = 0;
    bool closed = false;
    while (offset_ < source_.size()) {
      if (source_[offset_] == '\'') {
        advanceAscii();
        closed = true;
        break;
      }
      if (source_[offset_] == '\\') {
        if (auto result = scanEscape(); !result)
          return std::unexpected(result.error());
        ++codeUnits;
        continue;
      }
      const auto character = decodeUtf8(source_, offset_);
      if (!character)
        return std::unexpected(error("invalid UTF-8 sequence"));
      if (isLineBreak(character->value))
        return std::unexpected(error("newline in character literal"));
      if (prefix == "u16")
        codeUnits += character->value > 0xFFFF ? 2 : 1;
      else if (prefix == "u32")
        ++codeUnits;
      else
        codeUnits += character->length;
      advance(*character);
    }
    if (!closed)
      return std::unexpected(error("unterminated character literal"));
    if (codeUnits != 1)
      return std::unexpected(
          error("character literal must contain exactly one code unit"));

    return Token{TokenKind::CharacterLiteral,
                 source_.substr(start, offset_ - start), begin, position_};
  }

  std::expected<Token, LexError>
  lexString(SourcePosition begin, std::size_t start, std::size_t prefixLength) {
    while (prefixLength-- > 0)
      advanceAscii();

    std::size_t quoteCount = 0;
    while (offset_ + quoteCount < source_.size() &&
           source_[offset_ + quoteCount] == '"')
      ++quoteCount;
    if (quoteCount >= 3)
      return lexRawString(begin, start, quoteCount);

    advanceAscii();
    bool closed = false;
    while (offset_ < source_.size()) {
      if (source_[offset_] == '"') {
        advanceAscii();
        closed = true;
        break;
      }
      if (source_[offset_] == '\\') {
        if (auto result = scanEscape(); !result)
          return std::unexpected(result.error());
        continue;
      }
      const auto character = decodeUtf8(source_, offset_);
      if (!character)
        return std::unexpected(error("invalid UTF-8 sequence"));
      advance(*character);
    }
    if (!closed)
      return std::unexpected(error("unterminated string literal"));

    return Token{TokenKind::StringLiteral,
                 source_.substr(start, offset_ - start), begin, position_};
  }

  std::expected<Token, LexError> lexRawString(SourcePosition begin,
                                              std::size_t start,
                                              std::size_t quoteCount) {
    for (std::size_t index = 0; index < quoteCount; ++index)
      advanceAscii();

    bool multiline = false;
    if (offset_ < source_.size()) {
      const auto next = decodeUtf8(source_, offset_);
      if (!next)
        return std::unexpected(error("invalid UTF-8 sequence"));
      multiline = isLineBreak(next->value);
      if (multiline) {
        advance(*next);
        if (next->value == 0x0D && offset_ < source_.size() &&
            source_[offset_] == '\n')
          advanceAscii();
      }
    }

    while (offset_ < source_.size()) {
      if (multiline && position_.column == 1 && source_[offset_] == '"') {
        std::size_t closingQuotes = 0;
        while (offset_ + closingQuotes < source_.size() &&
               source_[offset_ + closingQuotes] == '"')
          ++closingQuotes;
        if (closingQuotes >= quoteCount) {
          for (std::size_t index = 0; index < quoteCount; ++index)
            advanceAscii();
          return Token{TokenKind::StringLiteral,
                       source_.substr(start, offset_ - start), begin,
                       position_};
        }
      } else if (!multiline && source_[offset_] == '"') {
        std::size_t closingQuotes = 0;
        while (offset_ + closingQuotes < source_.size() &&
               source_[offset_ + closingQuotes] == '"')
          ++closingQuotes;
        if (closingQuotes >= quoteCount) {
          for (std::size_t index = 0; index < quoteCount; ++index)
            advanceAscii();
          return Token{TokenKind::StringLiteral,
                       source_.substr(start, offset_ - start), begin,
                       position_};
        }
      }

      const auto character = decodeUtf8(source_, offset_);
      if (!character)
        return std::unexpected(error("invalid UTF-8 sequence"));
      if (!multiline && isLineBreak(character->value))
        return std::unexpected(
            error("newline in single-line raw string literal"));
      advance(*character);
    }

    return std::unexpected(error("unterminated raw string literal"));
  }

  std::expected<void, LexError> scanEscape() {
    advanceAscii();
    if (offset_ == source_.size())
      return std::unexpected(error("incomplete escape sequence"));

    const char escape = source_[offset_];
    constexpr std::string_view simpleEscapes = "nrt\\'\"0";
    if (simpleEscapes.find(escape) != std::string_view::npos) {
      advanceAscii();
      return {};
    }

    unsigned radix = 0;
    switch (escape) {
    case 'x':
      radix = 16;
      break;
    case 'o':
      radix = 8;
      break;
    case 'b':
      radix = 2;
      break;
    default:
      return std::unexpected(error("invalid escape sequence"));
    }

    advanceAscii();
    if (offset_ == source_.size() || source_[offset_] != '{')
      return std::unexpected(error("expected '{' in numeric escape"));
    advanceAscii();
    if (!scanDigitSequence(radix))
      return std::unexpected(error("invalid digits in numeric escape"));
    if (offset_ == source_.size() || source_[offset_] != '}')
      return std::unexpected(error("expected '}' in numeric escape"));
    advanceAscii();
    return {};
  }

  void advanceAscii() {
    const char character = source_[offset_++];
    ++position_.offset;
    if (character == '\r') {
      ++position_.line;
      position_.column = 1;
      previousWasCarriageReturn_ = true;
    } else if (character == '\n') {
      if (!previousWasCarriageReturn_)
        ++position_.line;
      position_.column = 1;
      previousWasCarriageReturn_ = false;
    } else {
      ++position_.column;
      previousWasCarriageReturn_ = false;
    }
  }

  void advance(CodePoint character) {
    offset_ += character.length;
    position_.offset = offset_;
    if (isLineBreak(character.value)) {
      if (character.value != 0x0A || !previousWasCarriageReturn_)
        ++position_.line;
      position_.column = 1;
      previousWasCarriageReturn_ = character.value == 0x0D;
      return;
    }
    ++position_.column;
    previousWasCarriageReturn_ = false;
  }

  LexError error(std::string message) const {
    return LexError{position_, std::move(message)};
  }

  std::string_view source_;
  std::size_t offset_ = 0;
  SourcePosition position_;
  bool previousWasCarriageReturn_ = false;
};

} // namespace

Lexer::Lexer(std::string_view source) : source_(source) {
}

std::expected<std::vector<Token>, LexError> Lexer::lex() const {
  return Scanner(source_).run();
}

} // namespace gaia::frontend
