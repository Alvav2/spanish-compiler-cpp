#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "analyzer.hpp"
#include "interpreter.hpp"
#include "lexer.hpp"

int main(int argc, char** argv) {
    const std::string archivoEntrada = argc > 1 ? argv[1] : "codigo.txt";
    const std::string archivoSalida = argc > 2 ? argv[2] : "salida.txt";

    std::ifstream entrada(archivoEntrada);
    if (!entrada.is_open()) {
        std::cerr << "Error: no se pudo abrir '" << archivoEntrada << "'.\n";
        std::cerr << "Uso: " << argv[0] << " [archivo_entrada.spl] [archivo_salida.txt]\n";
        return 1;
    }

    std::ofstream salida(archivoSalida);
    if (!salida.is_open()) {
        std::cerr << "Error: no se pudo abrir '" << archivoSalida << "' para escritura.\n";
        return 1;
    }

    std::stringstream buffer;
    buffer << entrada.rdbuf();
    entrada.close();

    spl::AnalizadorLexico lexer;
    const std::vector<spl::Token> tokens = lexer.analizar(buffer.str());

    salida << "=== Análisis Léxico ===\n";
    for (const auto& t : tokens) {
        salida << "Tipo: " << t.tipo << ", Valor: " << t.valor
               << ", Línea: " << t.linea << ", Columna: " << t.columna << "\n";
    }

    salida << "\n=== Análisis Sintáctico ===\n";
    const bool okSintaxis = spl::analizarSintactico(tokens, salida);

    salida << "\n=== Análisis Semántico ===\n";
    const bool okSemantica = spl::analizarSemantico(tokens, salida);

    if (!okSintaxis || !okSemantica) {
        salida << "\nEjecución abortada por errores en compilación.\n";
        std::cerr << "Compilación finalizada con errores. Revisa '" << archivoSalida << "'.\n";
        return 2;
    }

    salida << "\n=== Ejecución del Programa ===\n";
    spl::Interprete interprete;
    const std::string salidaPrograma = interprete.ejecutar(tokens, salida);
    std::cout << salidaPrograma;
    std::cout << "Análisis y ejecución completados. Reporte guardado en '" << archivoSalida << "'.\n";
    return 0;
}
