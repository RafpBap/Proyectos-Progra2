#ifndef TALLER_MECANICO_V3_OPERACIONES_ORDENES_HPP
#define TALLER_MECANICO_V3_OPERACIONES_ORDENES_HPP

#include "OrdenServicio.hpp"
#include "DetalleOrden.hpp"
#include "../utilidades/Resultado.hpp"
#include <vector>

class OperacionesOrdenes {
public:
    static Resultado abrir(int idVehiculo, int idMecanico, const char* falla,
                           int kilometraje, int& idAsignado);
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);
    static Resultado cerrar(int idOrden, float manoObra);
    static Resultado anular(int idOrden);
    static Resultado obtenerPorID(int id, OrdenServicio& orden);
    static bool listarPorEstado(const char* estado, std::vector<OrdenServicio>& resultados);
    static bool historialVehiculo(int idVehiculo, std::vector<OrdenServicio>& resultados);
    static bool listarDetalles(int idOrden, std::vector<DetalleOrden>& resultados);
    static float calcularTotal(int idOrden);
};

#endif
