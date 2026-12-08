#ifndef TALLER_MECANICO_V3_MECANICO_HPP
#define TALLER_MECANICO_V3_MECANICO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Mecanico {
private:
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Mecanico() noexcept;
    Mecanico(const char* nombre, const char* cedula, const char* especialidad,
             const char* fechaIngreso) noexcept;
    int getId() const noexcept;
    const char* getNombre() const noexcept;
    const char* getCedula() const noexcept;
    const char* getEspecialidad() const noexcept;
    const char* getFechaIngreso() const noexcept;
    bool getEliminado() const noexcept;
    time_t getFechaCreacion() const noexcept;
    time_t getFechaUltimaModificacion() const noexcept;
    bool setId(int valor) noexcept;
    bool setNombre(const char* valor) noexcept;
    bool setCedula(const char* valor) noexcept;
    bool setEspecialidad(const char* valor) noexcept;
    bool setFechaIngreso(const char* valor) noexcept;
    bool setEliminado(bool valor) noexcept;
    bool setFechaCreacion(time_t valor) noexcept;
    bool setFechaUltimaModificacion(time_t valor) noexcept;
    bool estaCompleto() const noexcept;
    static size_t obtenerTamano() noexcept;
};

static_assert(sizeof(Mecanico) == 176, "Mecanico debe conservar el formato binario del Proyecto 2");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe ser trivialmente copiable");

#endif
