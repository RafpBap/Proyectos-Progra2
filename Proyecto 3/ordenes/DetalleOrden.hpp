#ifndef TALLER_MECANICO_V3_DETALLE_ORDEN_HPP
#define TALLER_MECANICO_V3_DETALLE_ORDEN_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class DetalleOrden {
private:
    int id;
    int idOrden;
    int idRepuesto;
    int cantidad;
    float precioHistorico;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    DetalleOrden() noexcept;
    DetalleOrden(int idOrden, int idRepuesto, int cantidad, float precioHistorico) noexcept;
    int getId() const noexcept;
    int getIdOrden() const noexcept;
    int getIdRepuesto() const noexcept;
    int getCantidad() const noexcept;
    float getPrecioHistorico() const noexcept;
    bool getEliminado() const noexcept;
    time_t getFechaCreacion() const noexcept;
    time_t getFechaUltimaModificacion() const noexcept;
    bool setId(int valor) noexcept;
    bool setIdOrden(int valor) noexcept;
    bool setIdRepuesto(int valor) noexcept;
    bool setCantidad(int valor) noexcept;
    bool setPrecioHistorico(float valor) noexcept;
    bool setEliminado(bool valor) noexcept;
    bool setFechaCreacion(time_t valor) noexcept;
    bool setFechaUltimaModificacion(time_t valor) noexcept;
    bool estaCompleto() const noexcept;
    static size_t obtenerTamano() noexcept;
};

static_assert(sizeof(DetalleOrden) == 40, "DetalleOrden debe conservar el formato binario del Proyecto 2");
static_assert(std::is_trivially_copyable<DetalleOrden>::value, "DetalleOrden debe ser trivialmente copiable");

#endif
