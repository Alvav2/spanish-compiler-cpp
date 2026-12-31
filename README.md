# Spanish Mini-Compiler & Interpreter (C++17)

Compilador e intérprete modular en **C++17** para un lenguaje imperativo con palabras reservadas en español (`inicio`, `fin`, `entero`, `decimal`, `cadena`, `si`, `entonces`, `ver`, `salto`). Implementa las cuatro fases clásicas desde cero sin generadores externos: **análisis léxico (AFD)**, **análisis sintáctico**, **análisis semántico** y **ejecución interpretada con evaluación posfija (Shunting-Yard)**.

[![C++ CI](https://github.com/Alvav2/spanish-compiler-cpp/actions/workflows/cpp-ci.yml/badge.svg)](https://github.com/Alvav2/spanish-compiler-cpp/actions/workflows/cpp-ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

---

## Arquitectura del compilador

```mermaid
flowchart LR
    A["Código fuente (.spl)"] --> B["Fase 1: Analizador Léxico<br/>(AFD con línea/columna)"]
    B --> C["Fase 2: Analizador Sintáctico<br/>(Estructura, balance y reglas)"]
    C --> D["Fase 3: Analizador Semántico<br/>(Tabla de símbolos y tipos)"]
    D --> E["Fase 4: Intérprete<br/>(Shunting-Yard infija→posfija)"]
    E --> F["Salida consola + reporte (.txt)"]
```

## Estructura del proyecto

```text
spanish-compiler-cpp/
├── .github/workflows/cpp-ci.yml   # CI automático (CMake + CTest + smoke test)
├── include/
│   ├── token.hpp                  # Definición de estados AFD, tokens y delimitadores
│   ├── lexer.hpp                  # Fase 1: analizador léxico
│   ├── analyzer.hpp               # Fases 2 y 3: sintáctico y semántico
│   └── interpreter.hpp            # Fase 4: intérprete y evaluador posfijo
├── src/
│   ├── lexer.cpp
│   ├── analyzer.cpp
│   ├── interpreter.cpp
│   └── main.cpp                   # CLI: ./spl_compiler [entrada.spl] [salida.txt]
├── examples/
│   ├── basico.spl                 # Ejemplo completo válido
│   └── errores.spl                # Ejemplo con errores semánticos controlados
├── tests/
│   └── test_compiler.cpp          # Pruebas unitarias de las 4 fases
├── CMakeLists.txt
└── LICENSE
```

## Ejemplo de programa (`examples/basico.spl`)

```text
inicio
    entero a = 10;
    entero b = 5;
    entero suma = 0;
    decimal promedio = 0.0;
    cadena saludo = "Hola desde el compilador en C++17";

    suma = (a + b) * 2;
    promedio = (a + b) / 2;

    ver saludo;
    ver "Resultado suma: " suma;
    ver "Promedio: " promedio;
    ver "Notacion posfija: " evalPos "(3+4)*2";
fin
```

## Compilación, ejecución y pruebas

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# Ejecutar pruebas automatizadas
ctest --test-dir build --output-on-failure

# Ejecutar programa de ejemplo
./build/spl_compiler examples/basico.spl salida.txt
```

También compila directamente con `g++`:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/lexer.cpp src/analyzer.cpp src/interpreter.cpp src/main.cpp -o spl_compiler
./spl_compiler examples/basico.spl salida.txt
```

## Licencia

Distribuido bajo licencia [MIT](LICENSE).
