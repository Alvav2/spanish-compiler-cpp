#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>
#include <unordered_set>

namespace spl {

inline const std::unordered_set<char> DELIMITADORES = {';', '{', '}', '(', ')', ',', '[', ']'};

enum class Estado {
    INICIO,
    IDENTIFICADOR,
    NUMERO,
    DECIMAL,
    CADENA,
    OPERADOR,
    COMPARACION,
    DELIMITADOR,
    ERROR
};

struct Token {
    std::string tipo;
    std::string valor;
    int linea = 1;
    int columna = 1;
};

}  // namespace spl

#endif  // TOKEN_HPP
