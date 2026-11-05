#include <iostream>
#include <string>

int evaluarExpresion(const std::string& expr) {
    int resultadoTotal = 0;
    int numeroActual = 0;
    int signo = 1; // 1 para suma (+), -1 para resta (-)

    for (size_t i = 0; i < expr.length(); ++i) {
        char c = expr[i];

        // Si es un dígito, construimos el número (soporta múltiples dígitos)
        if (c >= '0' && c <= '9') {
            numeroActual = (numeroActual * 10) + (c - '0');
        }

        // Si encontramos un operador (+, -) o llegamos al final de la cadena
        if (c == '+' || c == '-' || i == expr.length() - 1) {
            resultadoTotal += (signo * numeroActual);
            numeroActual = 0; // Reiniciamos para el siguiente número

            if (c == '+') {
                signo = 1;
            } else if (c == '-') {
                signo = -1;
            }
        }
    }

    return resultadoTotal;
}

int main() {
    std::string expresionUsuario;

    std::cout << "=== PROCESADOR DE EXPRESIONES ARITMETICAS ===" << std::endl;
    std::cout << "Ingresa la operacion (ej. 6+8-4 o 2+5+5+65-1): ";
    std::cin >> expresionUsuario;

    int resultado = evaluarExpresion(expresionUsuario);

    std::cout << "Expresion ingresada: " << expresionUsuario << std::endl;
    std::cout << "Resultado de la operacion: " << resultado << std::endl;

    return 0;
}
