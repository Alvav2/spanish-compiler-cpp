#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "token.hpp"

namespace spl {

class Interprete {
public:
    std::string convertirAPosfija(const std::string& infija) const;
    double evaluarPosfija(const std::string& posfija) const;
    std::string ejecutar(const std::vector<Token>& tokens, std::ostream& out);

private:
    std::unordered_map<std::string, std::string> variablesCadena_;
    std::unordered_map<std::string, int> variablesEntero_;
    std::unordered_map<std::string, double> variablesDecimal_;

    static int precedencia(char op);
    static double aplicarOperacion(char op, double b, double a);
};

}  // namespace spl

#endif  // INTERPRETER_HPP
