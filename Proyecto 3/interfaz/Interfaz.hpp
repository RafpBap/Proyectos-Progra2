#ifndef TALLER_MECANICO_V3_INTERFAZ_HPP
#define TALLER_MECANICO_V3_INTERFAZ_HPP

class Interfaz {
public:
    void ejecutar();
private:
    void menuVehiculos();
    void menuMecanicos();
    void menuRepuestos();
    void menuOrdenes();
    void menuReportes();
    void menuMantenimiento();
    static int leerEntero(const char* mensaje);
    static float leerDecimal(const char* mensaje);
    static bool leerTexto(const char* mensaje, char* destino, unsigned long capacidad);
    static void mostrarResultado(int resultado);
};

#endif
