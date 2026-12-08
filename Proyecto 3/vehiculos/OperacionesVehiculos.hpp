#ifndef TALLER_MECANICO_V3_OPERACIONES_VEHICULOS_HPP
#define TALLER_MECANICO_V3_OPERACIONES_VEHICULOS_HPP

#include "Vehiculo.hpp"
#include "../utilidades/Resultado.hpp"
#include <ios>
#include <vector>

class OperacionesVehiculos {
public:
    static Resultado registrar(Vehiculo& vehiculo);
    static Resultado obtenerPorID(int id, Vehiculo& vehiculo,
                                   std::streamoff* posicionLeida = nullptr);
    static bool obtenerPorPlaca(const char* placa, Vehiculo& vehiculo);
    static bool buscarPropietario(const char* texto, std::vector<Vehiculo>& resultados);
    static bool listar(std::vector<Vehiculo>& resultados);
    static Resultado actualizar(int id, const char* marca, const char* modelo,
                                int anio, const char* propietario,
                                const char* cedula, const char* telefono);
    static Resultado eliminar(int id);
};

#endif
