#include "../vehiculos/Vehiculo.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/Resultado.hpp"
#include <iostream>

int main() {
    Vehiculo vehiculo("TEST01", "Toyota", "Corolla", 2020, 1000,
                      "Cliente", "V-12345", "0414-1234567");
    const int anioOriginal = vehiculo.getAnio();
    if (vehiculo.setAnio(1900) || vehiculo.getAnio() != anioOriginal) return 1;

    const int activosAntes = GestorArchivos::contarActivos<Repuesto>(Rutas::REPUESTOS);
    if (activosAntes < 0) return 2;
    Repuesto invalido("INV-001", "Precio cero", "Marca", 0.0F, 5, 1);
    const Resultado resultado = OperacionesRepuestos::registrar(invalido);
    const int activosDespues = GestorArchivos::contarActivos<Repuesto>(Rutas::REPUESTOS);
    if (resultado != Resultado::DATO_INVALIDO || activosDespues != activosAntes) return 3;

    std::cout << "Anio 1900 rechazado; valor conservado: " << anioOriginal << '\n'
              << "Repuesto de precio 0 rechazado; activos sin cambios: "
              << activosAntes << '\n';
    return 0;
}
