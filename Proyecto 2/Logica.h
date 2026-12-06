#pragma once
#include "Entidades.h"
#include <string>
#include <vector>

enum class Resultado {
    EXITO, NO_EXISTE, ELIMINADO, DUPLICADO, DATO_INVALIDO,
    TIENE_REFERENCIAS, STOCK_INSUFICIENTE, ESTADO_INVALIDO,
    LIMITE_ALCANZADO, ARCHIVO_ERROR
};

Resultado abrirOrden(int idVehiculo, int idMecanico,
                     const char* falla, int kilometraje);
Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
Resultado quitarRepuesto(int idOrden, int idRepuesto);
Resultado cerrarOrden(int idOrden, float manoObra);
Resultado anularOrden(int idOrden);
Resultado darBajaMecanico(int idMecanico);
float calcularTotalOrden(int idOrden);
Resultado registrarEntradaRepuesto(int idRepuesto, int cantidad);
Resultado cambiarPrecioRepuesto(int idRepuesto, float precio);
Resultado eliminarRepuesto(int idRepuesto);

Resultado registrarVehiculo(const Vehiculo& datos);
Resultado registrarMecanico(const Mecanico& datos);
Resultado registrarRepuesto(const Repuesto& datos);

bool buscarVehiculoPorPlaca(const char* placa, Vehiculo& salida);
Resultado obtenerVehiculoPorID(int id, Vehiculo& salida);
Resultado eliminarVehiculo(int id);
bool buscarRepuestoPorCodigo(const char* codigo, Repuesto& salida);
bool listarVehiculosActivos(std::vector<Vehiculo>& salida);
bool listarMecanicos(std::vector<Mecanico>& salida);
bool listarRepuestosActivos(std::vector<Repuesto>& salida);
bool listarDetallesOrden(int idOrden, std::vector<DetalleOrden>& salida);

void verificarIntegridad();
