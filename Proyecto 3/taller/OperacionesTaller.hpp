#ifndef TALLER_MECANICO_V3_OPERACIONES_TALLER_HPP
#define TALLER_MECANICO_V3_OPERACIONES_TALLER_HPP

#include "Taller.hpp"
#include <string>
#include <vector>

class OperacionesTaller {
public:
    static bool cargar(Taller& taller);
    static bool verificarIntegridad(std::vector<std::string>& reporte);
    static bool crearBackup(std::string& ruta);
    static bool historialPorPlaca(const char* placa, std::vector<std::string>& reporte);
    static bool repuestosMasUtilizados(std::vector<std::string>& reporte);
    static bool facturacionMecanicos(std::vector<std::string>& reporte);
};

#endif
