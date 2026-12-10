#ifndef TALLER_MECANICO_V3_ORDEN_SERVICIO_HPP
#define TALLER_MECANICO_V3_ORDEN_SERVICIO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class OrdenServicio {
private:
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    OrdenServicio() noexcept;
    OrdenServicio(int idVehiculo, int idMecanico, const char* fechaApertura,
                  const char* estado, const char* descripcionFalla,
                  int kilometrajeIngreso) noexcept;
    int getId() const noexcept;
    int getIdVehiculo() const noexcept;
    int getIdMecanico() const noexcept;
    const char* getFechaApertura() const noexcept;
    const char* getFechaCierre() const noexcept;
    const char* getEstado() const noexcept;
    const char* getDescripcionFalla() const noexcept;
    int getKilometrajeIngreso() const noexcept;
    float getManoObra() const noexcept;
    bool getEliminado() const noexcept;
    time_t getFechaCreacion() const noexcept;
    time_t getFechaUltimaModificacion() const noexcept;
    bool setId(int valor) noexcept;
    bool setIdVehiculo(int valor) noexcept;
    bool setIdMecanico(int valor) noexcept;
    bool setFechaApertura(const char* valor) noexcept;
    bool setFechaCierre(const char* valor) noexcept;
    bool setEstado(const char* valor) noexcept;
    bool setDescripcionFalla(const char* valor) noexcept;
    bool setKilometrajeIngreso(int valor) noexcept;
    bool setManoObra(float valor) noexcept;
    bool setEliminado(bool valor) noexcept;
    bool setFechaCreacion(time_t valor) noexcept;
    bool setFechaUltimaModificacion(time_t valor) noexcept;
    bool estaCompleto() const noexcept;
    static size_t obtenerTamano() noexcept;
};

static_assert(sizeof(OrdenServicio) == 280, "OrdenServicio debe conservar el formato binario del Proyecto 2");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe ser trivialmente copiable");

#endif
