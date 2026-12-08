#ifndef TALLER_MECANICO_V3_VEHICULO_HPP
#define TALLER_MECANICO_V3_VEHICULO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Vehiculo {
private:
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Vehiculo() noexcept;
    Vehiculo(const char* placa, const char* marca, const char* modelo,
             int anio, int kilometraje, const char* nombrePropietario,
             const char* cedulaPropietario, const char* telefonoPropietario) noexcept;
    int getId() const noexcept;
    const char* getPlaca() const noexcept;
    const char* getMarca() const noexcept;
    const char* getModelo() const noexcept;
    int getAnio() const noexcept;
    int getKilometraje() const noexcept;
    const char* getNombrePropietario() const noexcept;
    const char* getCedulaPropietario() const noexcept;
    const char* getTelefonoPropietario() const noexcept;
    bool getEliminado() const noexcept;
    time_t getFechaCreacion() const noexcept;
    time_t getFechaUltimaModificacion() const noexcept;
    bool setId(int valor) noexcept;
    bool setMarca(const char* valor) noexcept;
    bool setModelo(const char* valor) noexcept;
    bool setAnio(int valor) noexcept;
    bool setKilometraje(int valor) noexcept;
    bool setNombrePropietario(const char* valor) noexcept;
    bool setCedulaPropietario(const char* valor) noexcept;
    bool setTelefonoPropietario(const char* valor) noexcept;
    bool setEliminado(bool valor) noexcept;
    bool setFechaCreacion(time_t valor) noexcept;
    bool setFechaUltimaModificacion(time_t valor) noexcept;
    bool estaCompleto() const noexcept;
    static size_t obtenerTamano() noexcept;
};

static_assert(sizeof(Vehiculo) == 288, "Vehiculo debe conservar el formato binario del Proyecto 2");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Vehiculo debe ser trivialmente copiable");

#endif
