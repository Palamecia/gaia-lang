cmake_minimum_required(VERSION 3.20)
project(gaia-compiler VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ICU REQUIRED COMPONENTS uc i18n)

include_directories(include)

add_executable(gaia)

target_sources(
    gaia
PUBLIC
    include/gaia/frontend/Lexer.h
    include/gaia/frontend/Parser.h
    include/gaia/frontend/ast/AST.h
PRIVATE
    src/main.cpp
    src/driver/Cli.cpp
    src/driver/ConfigParser.cpp
    src/driver/DependencyGraph.cpp
    src/driver/BuildScheduler.cpp
    src/diagnostics/DiagnosticEngine.cpp
    src/diagnostics/WarningContext.cpp
    src/frontend/Lexer.cpp
    src/frontend/Parser.cpp
    src/frontend/ast/AnnotationNode.cpp
    src/frontend/ast/IdentifierNode.cpp
    src/frontend/ast/SyntaxNode.cpp
    src/frontend/ast/TokenNode.cpp
    src/sema/Discovery.cpp
    src/sema/Resolver.cpp
    src/sema/TypeSystem.cpp
    src/sema/OverloadResolver.cpp
    src/sema/Templates.cpp
    src/sema/cfg/MoveAnalyzer.cpp
    src/sema/cfg/Nullability.cpp
    src/sema/cfg/InitSafety.cpp
    src/metaprogramming/MacroEvaluator.cpp
    src/metaprogramming/MetasyntaxTypes.cpp
    src/metaprogramming/ConstEvaluator.cpp
    src/interop/ClangBridge.cpp
    src/interop/TypeMapper.cpp
    src/interop/CExporter.cpp
    src/serialization/ModuleWriter.cpp
    src/serialization/ModuleReader.cpp
    src/codegen/IrGenerator.cpp
    src/codegen/Linker.cpp
)

target_link_libraries(
    gaia
PRIVATE
    ICU::uc
    ICU::i18n
)
