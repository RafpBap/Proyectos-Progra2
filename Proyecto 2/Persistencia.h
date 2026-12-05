#pragma once
#include "Entidades.h"
#include <cstddef>
#include <string>

namespace Persistencia {
bool inicializarArchivo(const std::string& ruta, std::size_t tamRegistro = 0);
bool leerHeader(const std::string& ruta, ArchivoHeader& header);
bool actualizarHeader(const std::string& ruta, const ArchivoHeader& header);
bool inicializarSistemaDeArchivos();

bool guardarVehiculo(Vehiculo& registro, int& idAsignado);
bool leerVehiculo(int id, Vehiculo& registro);
bool sobrescribirVehiculo(const Vehiculo& registro);
bool eliminarVehiculoLogico(int id);
int contarVehiculosActivos();

bool guardarMecanico(Mecanico& registro, int& idAsignado);
bool leerMecanico(int id, Mecanico& registro);
bool sobrescribirMecanico(const Mecanico& registro);
bool eliminarMecanicoLogico(int id);
int contarMecanicosActivos();

bool guardarRepuesto(Repuesto& registro, int& idAsignado);
bool leerRepuesto(int id, Repuesto& registro);
bool sobrescribirRepuesto(const Repuesto& registro);
bool eliminarRepuestoLogico(int id);
int contarRepuestosActivos();

bool guardarOrden(OrdenServicio& registro, int& idAsignado);
bool leerOrden(int id, OrdenServicio& registro);
bool sobrescribirOrden(const OrdenServicio& registro);
bool eliminarOrdenLogica(int id);
int contarOrdenesActivas();

bool guardarDetalle(DetalleOrden& registro, int& idAsignado);
bool leerDetalle(int id, DetalleOrden& registro);
bool sobrescribirDetalle(const DetalleOrden& registro);
bool eliminarDetalleLogico(int id);
int contarDetallesActivos();

bool cargarTaller(Taller& taller);
bool guardarTaller(const Taller& taller);
bool crearBackup(std::string& rutaBackup);
}
