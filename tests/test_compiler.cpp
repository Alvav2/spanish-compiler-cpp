#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>

#include "analyzer.hpp"
#include "interpreter.hpp"
#include "lexer.hpp"

int main() {
    spl::AnalizadorLexico lexer;

    // 1. Programa válido completo
    const std::string validCode =
        "inicio\n"
        "  entero a = 10;\n"
        "  entero b = 5;\n"
        "  entero res = 0;\n"
        "  decimal prom = 0.0;\n"
        "  cadena msg = \"OK\";\n"
        "  res = (a + b) * 2;\n"
        "  prom = (a + b) / 2;\n"
        "  ver msg;\n"
        "  ver res;\n"
        "  ver prom;\n"
        "fin\n";

    const auto tokens = lexer.analizar(validCode);
    std::ostringstream logSin, logSem, logRun;
    assert(spl::analizarSintactico(tokens, logSin));
    assert(spl::analizarSemantico(tokens, logSem));

    spl::Interprete interp;
    const std::string output = interp.ejecutar(tokens, logRun);
    assert(output.find("OK") != std::string::npos);
    assert(output.find("30") != std::string::npos);
    assert(output.find("7.5") != std::string::npos);
    std::cout << "[OK] Valid program compiled and executed cleanly.\n";

    // 2. Conversión y evaluación posfija (Shunting-Yard)
    const std::string pos = interp.convertirAPosfija("(3+4)*2-5");
    assert(std::fabs(interp.evaluarPosfija(pos) - 9.0) < 1e-6);
    std::cout << "[OK] Shunting-Yard infix -> postfix evaluation verified.\n";

    // 3. Error semántico: variable no declarada y tipo inválido
    const std::string badCode =
        "inicio\n"
        "  entero x = 5;\n"
        "  x = \"no\";\n"
        "  ver fantasma;\n"
        "fin\n";
    const auto badTokens = lexer.analizar(badCode);
    std::ostringstream badSin, badSem;
    assert(spl::analizarSintactico(badTokens, badSin));
    assert(!spl::analizarSemantico(badTokens, badSem));
    std::cout << "[OK] Semantic analyzer caught invalid assignment and undeclared variable.\n";

    // 4. Error léxico: cadena no cerrada
    const auto lexErrTokens = lexer.analizar("inicio\n cadena s = \"sin cerrar\nfin");
    std::ostringstream lexLog;
    assert(!spl::analizarSintactico(lexErrTokens, lexLog));
    std::cout << "[OK] Lexer caught unterminated string literal.\n";

    // 5. División por cero controlada
    bool caughtDivZero = false;
    try {
        (void)interp.evaluarPosfija("10 0 /");
    } catch (const std::runtime_error&) {
        caughtDivZero = true;
    }
    assert(caughtDivZero);
    std::cout << "[OK] Runtime division-by-zero exception verified.\n";

    std::cout << "All compiler & interpreter tests passed.\n";
    return 0;
}
