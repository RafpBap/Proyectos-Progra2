#ifndef TALLER_MECANICO_V3_REPUESTO_HPP
#define TALLER_MECANICO_V3_REPUESTO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Repuesto {
private:
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Repuesto() noexcept;
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo) noexcept;
    int getId() const noexcept;
    const char* getCodigo() const noexcept;
    const char* getNombre() const noexcept;
    const char* getMarca() const noexcept;
    float getPrecio() const noexcept;
    int getStock() const noexcept;
    int getStockMinimo() const noexcept;
    bool getEliminado() const noexcept;
    time_t getFechaCreacion() const noexcept;
    time_t getFechaUltimaModificacion() const noexcept;
    bool setId(int valor) noexcept;
    bool setNombre(const char* valor) noexcept;
    bool setMarca(const char* valor) noexcept;
    bool setPrecio(float valor) noexcept;
    bool setStock(int valor) noexcept;
    bool setStockMinimo(int valor) noexcept;
    bool setEliminado(bool valor) noexcept;
    bool setFechaCreacion(time_t valor) noexcept;
    bool setFechaUltimaModificacion(time_t valor) noexcept;
    bool estaCompleto() const noexcept;
    static size_t obtenerTamano() noexcept;
};

static_assert(sizeof(Repuesto) == 208, "Repuesto debe conservar el formato binario del Proyecto 2");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Repuesto debe ser trivialmente copiable");

#endif
