#include "gaia/frontend/Lexer.h"
#include "gaia/frontend/Parser.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <source-file>\n";
    return 2;
  }

  std::ifstream input(argv[1], std::ios::binary);
  if (!input) {
    std::cerr << argv[1] << ": error: unable to open source file\n";
    return EXIT_FAILURE;
  }

  const std::string source{std::istreambuf_iterator<char>(input),
                           std::istreambuf_iterator<char>()};
  if (input.bad()) {
    std::cerr << argv[1] << ": error: failed to read source file\n";
    return EXIT_FAILURE;
  }

  auto tokens = gaia::frontend::Lexer(source).lex();
  if (!tokens) {
    const auto &error = tokens.error();
    std::cerr << argv[1] << ':' << error.position.line << ':'
              << error.position.column << ": lexical error: " << error.message
              << '\n';
    return EXIT_FAILURE;
  }

  auto result = gaia::frontend::Parser(*tokens).parse(std::cout);
  if (!result) {
    const auto &error = result.error();
    std::cerr << argv[1] << ':' << error.position.line << ':'
              << error.position.column << ": syntax error: " << error.message
              << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
