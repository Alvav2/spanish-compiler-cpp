#include "interpreter.hpp"

#include <cctype>
#include <sstream>
#include <stack>
#include <stdexcept>

namespace spl {

int Interprete::precedencia(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double Interprete::aplicarOperacion(char op, double b, double a) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0.0) throw std::runtime_error("División por cero");
            return a / b;
        default:
            return 0.0;
    }
}

std::string Interprete::convertirAPosfija(const std::string& infija) const {
    std::stack<char> operadores;
    std::string posfija;
    std::string numero;

    for (char c : infija) {
        const unsigned char uc = static_cast<unsigned char>(c);
        if (std::isalnum(uc) || c == '.' || c == '_') {
            numero += c;
        } else {
            if (!numero.empty()) {
                posfija += numero + " ";
                numero.clear();
            }
            if (c == '(') {
                operadores.push(c);
            } else if (c == ')') {
                while (!operadores.empty() && operadores.top() != '(') {
                    posfija += operadores.top();
                    posfija += " ";
                    operadores.pop();
                }
                if (!operadores.empty() && operadores.top() == '(') {
                    operadores.pop();
                }
            } else if (c == '+' || c == '-' || c == '*' || c == '/') {
                while (!operadores.empty() && precedencia(operadores.top()) >= precedencia(c)) {
                    posfija += operadores.top();
                    posfija += " ";
                    operadores.pop();
                }
                operadores.push(c);
            }
        }
    }

    if (!numero.empty()) {
        posfija += numero + " ";
    }
    while (!operadores.empty()) {
        posfija += operadores.top();
        posfija += " ";
        operadores.pop();
    }
    return posfija;
}

double Interprete::evaluarPosfija(const std::string& posfija) const {
    std::stack<double> valores;
    std::istringstream iss(posfija);
    std::string token;

    while (iss >> token) {
        const unsigned char first = static_cast<unsigned char>(token[0]);
        if (std::isdigit(first) ||
            (token.size() > 1 && token[0] == '-' && std::isdigit(static_cast<unsigned char>(token[1])))) {
            valores.push(std::stod(token));
        } else if (token.size() == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/')) {
            if (valores.size() < 2) {
                throw std::runtime_error("Expresión inválida");
            }
            const double b = valores.top();
            valores.pop();
            const double a = valores.top();
            valores.pop();
            valores.push(aplicarOperacion(token[0], b, a));
        } else {
            auto itDec = variablesDecimal_.find(token);
            auto itInt = variablesEntero_.find(token);
            if (itDec != variablesDecimal_.end()) {
                valores.push(itDec->second);
            } else if (itInt != variablesEntero_.end()) {
                valores.push(static_cast<double>(itInt->second));
            } else {
                throw std::runtime_error("Variable no definida: " + token);
            }
        }
    }

    if (valores.empty()) {
        throw std::runtime_error("Expresión vacía");
    }
    return valores.top();
}

std::string Interprete::ejecutar(const std::vector<Token>& tokens, std::ostream& out) {
    variablesCadena_.clear();
    variablesEntero_.clear();
    variablesDecimal_.clear();
    std::ostringstream consola;

    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token& token = tokens[i];

        if (token.tipo == "Tipo de Dato" && i + 1 < tokens.size() && tokens[i + 1].tipo == "Identificador") {
            const std::string& nombreVar = tokens[i + 1].valor;
            if (token.valor == "entero") {
                variablesEntero_[nombreVar] = 0;
            } else if (token.valor == "decimal") {
                variablesDecimal_[nombreVar] = 0.0;
            } else if (token.valor == "cadena" || token.valor == "string") {
                variablesCadena_[nombreVar] = "";
            }

            if (i + 3 < tokens.size() && tokens[i + 2].valor == "=") {
                if ((token.valor == "cadena" || token.valor == "string") && tokens[i + 3].tipo == "Cadena") {
                    const std::string& raw = tokens[i + 3].valor;
                    variablesCadena_[nombreVar] = raw.size() >= 2 ? raw.substr(1, raw.size() - 2) : "";
                }
            }
        }

        if (token.valor == "=" && i > 0 && i + 1 < tokens.size()) {
            const std::string& variable = tokens[i - 1].valor;
            const Token& rhs = tokens[i + 1];
            if (rhs.tipo == "Identificador" || rhs.tipo == "Número" ||
                rhs.tipo == "Número Decimal" || rhs.valor == "(") {
                std::string expresion;
                for (size_t j = i + 1; j < tokens.size() && tokens[j].valor != ";"; ++j) {
                    expresion += tokens[j].valor;
                }
                try {
                    const double resultado = evaluarPosfija(convertirAPosfija(expresion));
                    if (variablesDecimal_.count(variable)) {
                        variablesDecimal_[variable] = resultado;
                        out << "Asignación: " << variable << " = " << resultado << "\n";
                    } else if (variablesEntero_.count(variable)) {
                        variablesEntero_[variable] = static_cast<int>(resultado);
                        out << "Asignación: " << variable << " = " << static_cast<int>(resultado) << "\n";
                    }
                } catch (const std::exception& e) {
                    out << "Error al evaluar expresión: " << e.what() << "\n";
                }
            }
        }

        if (token.valor == "ver") {
            std::string lineaSalida;
            for (size_t j = i + 1; j < tokens.size() && tokens[j].valor != ";"; ++j) {
                const Token& arg = tokens[j];
                if (arg.tipo == "Cadena") {
                    lineaSalida += arg.valor.size() >= 2 ? arg.valor.substr(1, arg.valor.size() - 2) : "";
                } else if (arg.tipo == "Identificador") {
                    if (arg.valor == "evalPos" && j + 1 < tokens.size() && tokens[j + 1].tipo == "Cadena") {
                        const std::string& raw = tokens[++j].valor;
                        const std::string infija = raw.size() >= 2 ? raw.substr(1, raw.size() - 2) : "";
                        lineaSalida += convertirAPosfija(infija);
                    } else if (variablesCadena_.count(arg.valor)) {
                        lineaSalida += variablesCadena_[arg.valor];
                    } else if (variablesEntero_.count(arg.valor)) {
                        lineaSalida += std::to_string(variablesEntero_[arg.valor]);
                    } else if (variablesDecimal_.count(arg.valor)) {
                        std::ostringstream ds;
                        ds << variablesDecimal_[arg.valor];
                        lineaSalida += ds.str();
                    }
                } else if (arg.tipo == "Número" || arg.tipo == "Número Decimal") {
                    lineaSalida += arg.valor;
                } else if (arg.valor == "salto") {
                    lineaSalida += "\n";
                }
            }
            out << lineaSalida << "\n";
            consola << lineaSalida << "\n";
        }
    }

    return consola.str();
}

}  // namespace spl
