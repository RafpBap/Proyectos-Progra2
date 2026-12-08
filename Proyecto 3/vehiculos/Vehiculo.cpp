#include "Vehiculo.hpp"
#include <cstring>

namespace {
template<size_t N>
bool copiar(char (&destino)[N], const char* origen) noexcept {
    if (origen == nullptr || origen[0] == '\0' || std::strlen(origen) >= N) return false;
    std::strcpy(destino, origen);
    return true;
}
}

Vehiculo::Vehiculo() noexcept
    : id(0), placa{}, marca{}, modelo{}, anio(0), kilometraje(0),
      nombrePropietario{}, cedulaPropietario{}, telefonoPropietario{},
      eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {}

Vehiculo::Vehiculo(const char* p, const char* ma, const char* mo, int a, int km,
                   const char* np, const char* cp, const char* tp) noexcept
    : Vehiculo() {
    copiar(placa, p);
    copiar(marca, ma);
    copiar(modelo, mo);
    setAnio(a);
    setKilometraje(km);
    copiar(nombrePropietario, np);
    copiar(cedulaPropietario, cp);
    copiar(telefonoPropietario, tp);
}
int Vehiculo::getId() const noexcept { return id; }
const char* Vehiculo::getPlaca() const noexcept { return placa; }
const char* Vehiculo::getMarca() const noexcept { return marca; }
const char* Vehiculo::getModelo() const noexcept { return modelo; }
int Vehiculo::getAnio() const noexcept { return anio; }
int Vehiculo::getKilometraje() const noexcept { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const noexcept { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const noexcept { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const noexcept { return telefonoPropietario; }
bool Vehiculo::getEliminado() const noexcept { return eliminado; }
time_t Vehiculo::getFechaCreacion() const noexcept { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const noexcept { return fechaUltimaModificacion; }
bool Vehiculo::setId(int v) noexcept { if (v < 0) return false; id = v; return true; }
bool Vehiculo::setMarca(const char* v) noexcept { return copiar(marca, v); }
bool Vehiculo::setModelo(const char* v) noexcept { return copiar(modelo, v); }
bool Vehiculo::setAnio(int v) noexcept { if (v < 1950 || v > 2027) return false; anio = v; return true; }
bool Vehiculo::setKilometraje(int v) noexcept { if (v < 0) return false; kilometraje = v; return true; }
bool Vehiculo::setNombrePropietario(const char* v) noexcept { return copiar(nombrePropietario, v); }
bool Vehiculo::setCedulaPropietario(const char* v) noexcept { return copiar(cedulaPropietario, v); }
bool Vehiculo::setTelefonoPropietario(const char* v) noexcept { return copiar(telefonoPropietario, v); }
bool Vehiculo::setEliminado(bool v) noexcept { eliminado = v; return true; }
bool Vehiculo::setFechaCreacion(time_t v) noexcept { if (v < 0) return false; fechaCreacion = v; return true; }
bool Vehiculo::setFechaUltimaModificacion(time_t v) noexcept { if (v < 0) return false; fechaUltimaModificacion = v; return true; }
bool Vehiculo::estaCompleto() const noexcept {
    return placa[0] && marca[0] && modelo[0] && anio >= 1950 &&
           anio <= 2027 && kilometraje >= 0 && nombrePropietario[0] &&
           cedulaPropietario[0] && telefonoPropietario[0];
}
size_t Vehiculo::obtenerTamano() noexcept { return sizeof(Vehiculo); }
