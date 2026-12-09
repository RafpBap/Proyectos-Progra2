#ifndef TALLER_MECANICO_V3_OPERACIONES_REPUESTOS_HPP
#define TALLER_MECANICO_V3_OPERACIONES_REPUESTOS_HPP

#include "Repuesto.hpp"
#include "../utilidades/Resultado.hpp"
#include <vector>

class OperacionesRepuestos {
public:
    static Resultado registrar(Repuesto& repuesto);
    static Resultado obtenerPorID(int id, Repuesto& repuesto);
    static bool buscarPorCodigo(const char* codigo, Repuesto& repuesto);
    static bool buscarPorNombre(const char* texto, std::vector<Repuesto>& resultados);
    static bool listar(std::vector<Repuesto>& resultados);
    static Resultado registrarEntrada(int id, int cantidad);
    static Resultado cambiarPrecio(int id, float precio);
    static Resultado eliminar(int id);
};

#endif
