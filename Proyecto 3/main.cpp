#include "interfaz/Interfaz.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include <iostream>

int main() {
    if (!GestorArchivos::inicializar(Rutas::VEHICULOS) ||
        !GestorArchivos::inicializar(Rutas::MECANICOS) ||
        !GestorArchivos::inicializar(Rutas::REPUESTOS) ||
        !GestorArchivos::inicializar(Rutas::ORDENES) ||
        !GestorArchivos::inicializar(Rutas::DETALLES) ||
        !GestorArchivos::inicializarTaller(Rutas::TALLER)) {
        std::cerr << "No se pudieron inicializar los archivos del sistema.\n";
        return 1;
    }
    Interfaz interfaz;
    interfaz.ejecutar();
    return 0;
}
