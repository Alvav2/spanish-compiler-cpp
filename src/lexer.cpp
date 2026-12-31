#include "lexer.hpp"

#include <cctype>

namespace spl {

std::vector<Token> AnalizadorLexico::analizar(const std::string& texto) const {
    std::vector<Token> tokens;
    Estado estado = Estado::INICIO;
    std::string tokenActual;
    int linea = 1;
    int columna = 1;
    int inicioColumna = 1;
    bool cadenaIncompleta = false;
    bool tienePunto = false;

    auto emitirIdentificador = [&](int colFin) {
        const int col = colFin - static_cast<int>(tokenActual.length());
        auto it = palabrasReservadas_.find(tokenActual);
        if (it != palabrasReservadas_.end()) {
            tokens.push_back({it->second, tokenActual, linea, col});
        } else {
            tokens.push_back({"Identificador", tokenActual, linea, col});
        }
    };

    for (size_t i = 0; i < texto.length(); ++i) {
        const unsigned char uc = static_cast<unsigned char>(texto[i]);
        const char c = texto[i];

        switch (estado) {
            case Estado::INICIO:
                tokenActual.clear();
                tienePunto = false;
                if (std::isalpha(uc) || c == '_') {
                    tokenActual += c;
                    estado = Estado::IDENTIFICADOR;
                } else if (std::isdigit(uc)) {
                    tokenActual += c;
                    estado = Estado::NUMERO;
                } else if (c == '"') {
                    tokenActual += c;
                    estado = Estado::CADENA;
                    inicioColumna = columna;
                    cadenaIncompleta = true;
                } else if (operadores_.count(c)) {
                    tokens.push_back({"Operador", std::string(1, c), linea, columna});
                } else if (operadoresComparacion_.count(c)) {
                    tokenActual += c;
                    estado = Estado::COMPARACION;
                } else if (DELIMITADORES.count(c)) {
                    tokens.push_back({"Delimitador", std::string(1, c), linea, columna});
                } else if (!std::isspace(uc)) {
                    tokenActual += c;
                    estado = Estado::ERROR;
                }
                break;

            case Estado::NUMERO:
                if (std::isdigit(uc)) {
                    tokenActual += c;
                } else if (c == '.' && !tienePunto) {
                    tokenActual += c;
                    tienePunto = true;
                    estado = Estado::DECIMAL;
                } else {
                    tokens.push_back({tienePunto ? "Número Decimal" : "Número", tokenActual,
                                      linea, columna - static_cast<int>(tokenActual.length())});
                    estado = Estado::INICIO;
                    --i;
                    tokenActual.clear();
                    tienePunto = false;
                    continue;
                }
                break;

            case Estado::DECIMAL:
                if (std::isdigit(uc)) {
                    tokenActual += c;
                } else {
                    tokens.push_back({"Número Decimal", tokenActual,
                                      linea, columna - static_cast<int>(tokenActual.length())});
                    estado = Estado::INICIO;
                    --i;
                    tokenActual.clear();
                    tienePunto = false;
                    continue;
                }
                break;

            case Estado::CADENA:
                tokenActual += c;
                if (c == '"') {
                    cadenaIncompleta = false;
                    tokens.push_back({"Cadena", tokenActual, linea, inicioColumna});
                    estado = Estado::INICIO;
                    tokenActual.clear();
                } else if (c == '\n') {
                    tokens.push_back({"Error Léxico", "Cadena no cerrada", linea, inicioColumna});
                    estado = Estado::INICIO;
                    tokenActual.clear();
                    cadenaIncompleta = false;
                }
                break;

            case Estado::IDENTIFICADOR:
                if (std::isalnum(uc) || c == '_') {
                    tokenActual += c;
                } else {
                    emitirIdentificador(columna);
                    estado = Estado::INICIO;
                    --i;
                    tokenActual.clear();
                    continue;
                }
                break;

            case Estado::COMPARACION:
                if (c == '=' || operadoresComparacion_.count(c)) {
                    tokenActual += c;
                } else {
                    tokens.push_back({"Operador de Comparación", tokenActual,
                                      linea, columna - static_cast<int>(tokenActual.length())});
                    estado = Estado::INICIO;
                    --i;
                    tokenActual.clear();
                    continue;
                }
                break;

            case Estado::ERROR:
                if (std::isspace(uc) || DELIMITADORES.count(c)) {
                    tokens.push_back({"Error Léxico", tokenActual,
                                      linea, columna - static_cast<int>(tokenActual.length())});
                    estado = Estado::INICIO;
                    tokenActual.clear();
                    if (DELIMITADORES.count(c)) {
                        --i;
                        continue;
                    }
                } else {
                    tokenActual += c;
                }
                break;

            case Estado::OPERADOR:
            case Estado::DELIMITADOR:
                estado = Estado::INICIO;
                break;
        }

        if (c == '\n') {
            ++linea;
            columna = 1;
            if (cadenaIncompleta) {
                tokens.push_back({"Error Léxico", "Cadena no cerrada", linea - 1, inicioColumna});
                estado = Estado::INICIO;
                tokenActual.clear();
                cadenaIncompleta = false;
            }
        } else {
            ++columna;
        }
    }

    if (!tokenActual.empty()) {
        if (estado == Estado::CADENA) {
            tokens.push_back({"Error Léxico", "Cadena no cerrada", linea, inicioColumna});
        } else if (estado == Estado::IDENTIFICADOR) {
            emitirIdentificador(columna);
        } else if (estado == Estado::NUMERO) {
            tokens.push_back({"Número", tokenActual, linea, columna - static_cast<int>(tokenActual.length())});
        } else if (estado == Estado::DECIMAL) {
            tokens.push_back({"Número Decimal", tokenActual, linea, columna - static_cast<int>(tokenActual.length())});
        } else if (estado == Estado::COMPARACION) {
            tokens.push_back({"Operador de Comparación", tokenActual, linea, columna - static_cast<int>(tokenActual.length())});
        } else if (estado == Estado::ERROR) {
            tokens.push_back({"Error Léxico", tokenActual, linea, columna - static_cast<int>(tokenActual.length())});
        }
    }

    return tokens;
}

}  // namespace spl
