#include "OrdenServicio.hpp"
#include <cmath>
#include <cstring>

namespace {
template<size_t N>
bool copiar(char (&d)[N], const char* s) noexcept {
    if (!s || std::strlen(s) >= N) return false;
    std::strcpy(d,s);
    return true;
}
bool estadoValido(const char* s) noexcept {
    return std::strcmp(s,"ABIERTA")==0 || std::strcmp(s,"CERRADA")==0 ||
           std::strcmp(s,"ANULADA")==0;
}
}
OrdenServicio::OrdenServicio() noexcept : id(0), idVehiculo(0), idMecanico(0),
    fechaApertura{}, fechaCierre{}, estado{}, descripcionFalla{},
    kilometrajeIngreso(0), manoObra(0), eliminado(false), fechaCreacion(0),
    fechaUltimaModificacion(0) {}
OrdenServicio::OrdenServicio(int iv,int im,const char* fa,const char* e,const char* f,int km) noexcept : OrdenServicio() {
    setIdVehiculo(iv); setIdMecanico(im); setFechaApertura(fa); setEstado(e);
    setDescripcionFalla(f); setKilometrajeIngreso(km);
}
int OrdenServicio::getId() const noexcept { return id; }
int OrdenServicio::getIdVehiculo() const noexcept { return idVehiculo; }
int OrdenServicio::getIdMecanico() const noexcept { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const noexcept { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const noexcept { return fechaCierre; }
const char* OrdenServicio::getEstado() const noexcept { return estado; }
const char* OrdenServicio::getDescripcionFalla() const noexcept { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const noexcept { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const noexcept { return manoObra; }
bool OrdenServicio::getEliminado() const noexcept { return eliminado; }
time_t OrdenServicio::getFechaCreacion() const noexcept { return fechaCreacion; }
time_t OrdenServicio::getFechaUltimaModificacion() const noexcept { return fechaUltimaModificacion; }
bool OrdenServicio::setId(int v) noexcept { if(v<0)return false;id=v;return true; }
bool OrdenServicio::setIdVehiculo(int v) noexcept { if(v<=0)return false;idVehiculo=v;return true; }
bool OrdenServicio::setIdMecanico(int v) noexcept { if(v<=0)return false;idMecanico=v;return true; }
bool OrdenServicio::setFechaApertura(const char* v) noexcept { return copiar(fechaApertura,v); }
bool OrdenServicio::setFechaCierre(const char* v) noexcept { return copiar(fechaCierre,v); }
bool OrdenServicio::setEstado(const char* v) noexcept { if(!v||!estadoValido(v))return false;return copiar(estado,v); }
bool OrdenServicio::setDescripcionFalla(const char* v) noexcept { return copiar(descripcionFalla,v); }
bool OrdenServicio::setKilometrajeIngreso(int v) noexcept { if(v<0)return false;kilometrajeIngreso=v;return true; }
bool OrdenServicio::setManoObra(float v) noexcept { if(!std::isfinite(v)||v<0)return false;manoObra=v;return true; }
bool OrdenServicio::setEliminado(bool v) noexcept { eliminado=v;return true; }
bool OrdenServicio::setFechaCreacion(time_t v) noexcept { if(v<0)return false;fechaCreacion=v;return true; }
bool OrdenServicio::setFechaUltimaModificacion(time_t v) noexcept { if(v<0)return false;fechaUltimaModificacion=v;return true; }
bool OrdenServicio::estaCompleto() const noexcept { return idVehiculo>0 && idMecanico>0 && fechaApertura[0] && estadoValido(estado) && descripcionFalla[0] && kilometrajeIngreso>=0 && std::isfinite(manoObra) && manoObra>=0; }
size_t OrdenServicio::obtenerTamano() noexcept { return sizeof(OrdenServicio); }
