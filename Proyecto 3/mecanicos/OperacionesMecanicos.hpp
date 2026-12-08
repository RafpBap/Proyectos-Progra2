#ifndef TALLER_MECANICO_V3_OPERACIONES_MECANICOS_HPP
#define TALLER_MECANICO_V3_OPERACIONES_MECANICOS_HPP

#include "Mecanico.hpp"
#include "../utilidades/Resultado.hpp"
#include <vector>

class OperacionesMecanicos {
public:
    static Resultado registrar(Mecanico& mecanico);
    static Resultado obtenerPorID(int id, Mecanico& mecanico);
    static bool listar(std::vector<Mecanico>& resultados);
    static Resultado darDeBaja(int id);
    static int contarOrdenesAbiertas(int idMecanico);
};

#endif
