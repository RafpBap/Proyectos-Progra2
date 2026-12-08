#ifndef TALLER_MECANICO_V3_TALLER_HPP
#define TALLER_MECANICO_V3_TALLER_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Taller {
private:
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Taller() noexcept;
    Taller(const char* nombre, const char* rif, const char* direccion,
           const char* telefono) noexcept;
    const char* getNombre() const noexcept;
    const char* getRif() const noexcept;
    const char* getDireccion() const noexcept;
    const char* getTelefono() const noexcept;
    time_t getFechaCreacion() const noexcept;
    time_t getFechaUltimaModificacion() const noexcept;
    bool setNombre(const char* valor) noexcept;
    bool setRif(const char* valor) noexcept;
    bool setDireccion(const char* valor) noexcept;
    bool setTelefono(const char* valor) noexcept;
    bool setFechaCreacion(time_t valor) noexcept;
    bool setFechaUltimaModificacion(time_t valor) noexcept;
    bool estaCompleto() const noexcept;
    static size_t obtenerTamano() noexcept;
};

static_assert(sizeof(Taller) == 360, "Taller debe conservar el formato binario del Proyecto 2");
static_assert(std::is_trivially_copyable<Taller>::value, "Taller debe ser trivialmente copiable");

#endif
