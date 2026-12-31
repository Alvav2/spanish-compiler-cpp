#include "analyzer.hpp"

#include <algorithm>
#include <string>

namespace spl {

bool analizarSintactico(const std::vector<Token>& tokens, std::ostream& salida) {
    bool esCorrecto = true;
    bool dentroBloque = false;
    bool dentroExpresion = false;
    int contadorLlaves = 0;
    int contadorParentesis = 0;

    if (tokens.empty() || tokens.front().valor != "inicio") {
        salida << "Error Sintáctico: El programa debe iniciar con la palabra reservada 'inicio'.\n";
        esCorrecto = false;
    }

    if (tokens.empty() || tokens.back().valor != "fin") {
        salida << "Error Sintáctico: El programa debe finalizar con la palabra reservada 'fin'.\n";
        esCorrecto = false;
    }

    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token& token = tokens[i];

        if (token.tipo == "Error Léxico") {
            salida << "Error Léxico en línea " << token.linea
                   << ", columna " << token.columna
                   << ": token inválido '" << token.valor << "'.\n";
            esCorrecto = false;
            continue;
        }

        if (token.valor == "ver") {
            if (i + 1 < tokens.size()) {
                const Token& next = tokens[i + 1];
                if (next.tipo != "Cadena" && next.tipo != "Identificador" && next.valor != "salto") {
                    salida << "Error Sintáctico en línea " << token.linea
                           << ": El comando 'ver' debe ir seguido de una cadena, identificador o 'salto'.\n";
                    esCorrecto = false;
                }
            }
            continue;
        }

        if (i + 1 < tokens.size() && token.valor == ";") {
            bool ok = false;
            if (i > 0) {
                const Token& prev = tokens[i - 1];
                ok = prev.tipo == "Número" || prev.tipo == "Número Decimal" ||
                     prev.tipo == "Cadena" || prev.tipo == "Identificador" ||
                     prev.valor == ")" || prev.valor == "salto";
            }
            if (!ok) {
                salida << "Error Sintáctico en línea " << token.linea
                       << ": Punto y coma inesperado o en lugar incorrecto.\n";
                esCorrecto = false;
            }
            dentroExpresion = false;
            continue;
        }

        if (token.tipo == "Operador" || token.tipo == "Operador de Comparación") {
            dentroExpresion = true;
        }

        if (!dentroBloque && !dentroExpresion &&
            token.valor != "inicio" && token.valor != "fin") {
            if (token.tipo == "Número") {
                if (i > 0 && tokens[i - 1].tipo != "Operador" &&
                    tokens[i - 1].valor != "=" && tokens[i - 1].valor != "(") {
                    salida << "Error Sintáctico en línea " << token.linea
                           << ": Número '" << token.valor << "' aparece fuera de contexto válido.\n";
                    esCorrecto = false;
                }
            }

            const bool valido =
                token.tipo == "Tipo de Dato" || token.tipo == "Identificador" ||
                token.valor == "ver" || token.tipo == "Cadena" ||
                token.valor == "salto" || token.tipo == "Operador" ||
                (token.valor.length() == 1 && DELIMITADORES.count(token.valor[0]));

            if (!valido) {
                salida << "Error Sintáctico en línea " << token.linea
                       << ": Token inesperado '" << token.valor << "'.\n";
                esCorrecto = false;
            }
        }

        if (token.valor == "(") {
            ++contadorParentesis;
            dentroExpresion = true;
        } else if (token.valor == ")") {
            --contadorParentesis;
            if (contadorParentesis < 0) {
                salida << "Error Sintáctico en línea " << token.linea
                       << ": Paréntesis de cierre sin apertura.\n";
                esCorrecto = false;
            }
        } else if (token.valor == "{") {
            ++contadorLlaves;
            dentroBloque = true;
        } else if (token.valor == "}") {
            --contadorLlaves;
            if (contadorLlaves < 0) {
                salida << "Error Sintáctico en línea " << token.linea
                       << ": Llave de cierre sin apertura.\n";
                esCorrecto = false;
            }
            dentroBloque = (contadorLlaves > 0);
        }
    }

    if (contadorLlaves != 0) {
        salida << "Error Sintáctico: Número desbalanceado de llaves.\n";
        esCorrecto = false;
    }
    if (contadorParentesis != 0) {
        salida << "Error Sintáctico: Número desbalanceado de paréntesis.\n";
        esCorrecto = false;
    }

    if (esCorrecto) {
        salida << "El análisis sintáctico no encontró errores.\n";
    }
    return esCorrecto;
}

bool analizarSemantico(const std::vector<Token>& tokens, std::ostream& salida) {
    std::vector<std::string> variables;
    std::vector<std::string> variablesTipo;
    bool esCorrecto = true;

    auto existe = [&](const std::string& nombre) {
        return std::find(variables.begin(), variables.end(), nombre) != variables.end();
    };

    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token& token = tokens[i];

        if (token.valor == "entero" || token.valor == "cadena" ||
            token.valor == "string" || token.valor == "decimal") {
            if (i + 1 < tokens.size() && tokens[i + 1].tipo == "Identificador") {
                const std::string& nombreVar = tokens[i + 1].valor;
                if (existe(nombreVar)) {
                    salida << "Error Semántico: La variable '" << nombreVar
                           << "' ya fue declarada en línea " << token.linea << ".\n";
                    esCorrecto = false;
                } else {
                    variables.push_back(nombreVar);
                    variablesTipo.push_back(token.valor);
                }
            }
            continue;
        }

        if (token.tipo == "Identificador") {
            if (token.valor != "ver" && token.valor != "evalPos" && token.valor != "salto") {
                if (!existe(token.valor)) {
                    salida << "Error Semántico: Variable '" << token.valor
                           << "' no declarada en línea " << token.linea << ".\n";
                    esCorrecto = false;
                }
            }
        }

        if (token.valor == "=" && i > 0 && i + 1 < tokens.size()) {
            const std::string& var = tokens[i - 1].valor;
            auto it = std::find(variables.begin(), variables.end(), var);
            if (it != variables.end()) {
                const size_t idx = static_cast<size_t>(it - variables.begin());
                const std::string& tipoVar = variablesTipo[idx];
                const Token& rhs = tokens[i + 1];

                if (tipoVar == "entero" || tipoVar == "decimal") {
                    const bool ok = rhs.tipo == "Número" || rhs.tipo == "Número Decimal" ||
                                    rhs.valor == "(" ||
                                    (rhs.tipo == "Identificador" && existe(rhs.valor));
                    if (!ok) {
                        salida << "Error Semántico: Asignación inválida para variable numérica '"
                               << var << "' en línea " << token.linea << ".\n";
                        esCorrecto = false;
                    }
                } else if (tipoVar == "cadena" || tipoVar == "string") {
                    const bool ok = rhs.tipo == "Cadena" ||
                                    (rhs.tipo == "Identificador" && existe(rhs.valor));
                    if (!ok) {
                        salida << "Error Semántico: Asignación inválida para variable de cadena '"
                               << var << "' en línea " << token.linea << ".\n";
                        esCorrecto = false;
                    }
                }
            }
        }
    }

    if (esCorrecto) {
        salida << "El análisis semántico no encontró errores.\n";
    }
    return esCorrecto;
}

}  // namespace spl
