#include "DetalleOrden.hpp"
#include <cmath>

DetalleOrden::DetalleOrden() noexcept : id(0), idOrden(0), idRepuesto(0),
    cantidad(0), precioHistorico(0), eliminado(false), fechaCreacion(0),
    fechaUltimaModificacion(0) {}
DetalleOrden::DetalleOrden(int io,int ir,int c,float p) noexcept : DetalleOrden() {
    setIdOrden(io); setIdRepuesto(ir); setCantidad(c); setPrecioHistorico(p);
}
int DetalleOrden::getId() const noexcept { return id; }
int DetalleOrden::getIdOrden() const noexcept { return idOrden; }
int DetalleOrden::getIdRepuesto() const noexcept { return idRepuesto; }
int DetalleOrden::getCantidad() const noexcept { return cantidad; }
float DetalleOrden::getPrecioHistorico() const noexcept { return precioHistorico; }
bool DetalleOrden::getEliminado() const noexcept { return eliminado; }
time_t DetalleOrden::getFechaCreacion() const noexcept { return fechaCreacion; }
time_t DetalleOrden::getFechaUltimaModificacion() const noexcept { return fechaUltimaModificacion; }
bool DetalleOrden::setId(int v) noexcept { if(v<0)return false;id=v;return true; }
bool DetalleOrden::setIdOrden(int v) noexcept { if(v<=0)return false;idOrden=v;return true; }
bool DetalleOrden::setIdRepuesto(int v) noexcept { if(v<=0)return false;idRepuesto=v;return true; }
bool DetalleOrden::setCantidad(int v) noexcept { if(v<=0)return false;cantidad=v;return true; }
bool DetalleOrden::setPrecioHistorico(float v) noexcept { if(!std::isfinite(v)||v<=0)return false;precioHistorico=v;return true; }
bool DetalleOrden::setEliminado(bool v) noexcept { eliminado=v;return true; }
bool DetalleOrden::setFechaCreacion(time_t v) noexcept { if(v<0)return false;fechaCreacion=v;return true; }
bool DetalleOrden::setFechaUltimaModificacion(time_t v) noexcept { if(v<0)return false;fechaUltimaModificacion=v;return true; }
bool DetalleOrden::estaCompleto() const noexcept { return idOrden>0&&idRepuesto>0&&cantidad>0&&std::isfinite(precioHistorico)&&precioHistorico>0; }
size_t DetalleOrden::obtenerTamano() noexcept { return sizeof(DetalleOrden); }
