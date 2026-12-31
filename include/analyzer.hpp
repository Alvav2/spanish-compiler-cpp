#ifndef ANALYZER_HPP
#define ANALYZER_HPP

#include <ostream>
#include <vector>

#include "token.hpp"

namespace spl {

bool analizarSintactico(const std::vector<Token>& tokens, std::ostream& salida);
bool analizarSemantico(const std::vector<Token>& tokens, std::ostream& salida);

}  // namespace spl

#endif  // ANALYZER_HPP
