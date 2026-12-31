#ifndef LEXER_HPP
#define LEXER_HPP

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "token.hpp"

namespace spl {

class AnalizadorLexico {
public:
    std::vector<Token> analizar(const std::string& texto) const;

private:
    std::unordered_map<std::string, std::string> palabrasReservadas_ = {
        {"inicio", "Palabra Reservada"},
        {"fin", "Palabra Reservada"},
        {"entero", "Tipo de Dato"},
        {"decimal", "Tipo de Dato"},
        {"cadena", "Tipo de Dato"},
        {"si", "Palabra Reservada"},
        {"entonces", "Palabra Reservada"},
        {"ver", "Palabra Reservada"},
        {"salto", "Palabra Reservada"},
    };
    std::unordered_set<char> operadores_ = {'+', '-', '*', '/', '='};
    std::unordered_set<char> operadoresComparacion_ = {'<', '>', '!'};
};

}  // namespace spl

#endif  // LEXER_HPP
