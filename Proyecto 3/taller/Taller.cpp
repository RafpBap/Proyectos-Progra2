#include "Taller.hpp"
#include <cstring>

namespace {
template<size_t N>
bool copiar(char (&d)[N], const char* s) noexcept {
    if (!s || !*s || std::strlen(s) >= N) return false;
    std::strcpy(d,s);
    return true;
}
}
Taller::Taller() noexcept : nombre{}, rif{}, direccion{}, telefono{},
    fechaCreacion(0), fechaUltimaModificacion(0) {}
Taller::Taller(const char* n,const char* r,const char* d,const char* t) noexcept : Taller() {
    copiar(nombre,n); copiar(rif,r); copiar(direccion,d); copiar(telefono,t);
}
const char* Taller::getNombre() const noexcept { return nombre; }
const char* Taller::getRif() const noexcept { return rif; }
const char* Taller::getDireccion() const noexcept { return direccion; }
const char* Taller::getTelefono() const noexcept { return telefono; }
time_t Taller::getFechaCreacion() const noexcept { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const noexcept { return fechaUltimaModificacion; }
bool Taller::setNombre(const char* v) noexcept { return copiar(nombre,v); }
bool Taller::setRif(const char* v) noexcept { return copiar(rif,v); }
bool Taller::setDireccion(const char* v) noexcept { return copiar(direccion,v); }
bool Taller::setTelefono(const char* v) noexcept { return copiar(telefono,v); }
bool Taller::setFechaCreacion(time_t v) noexcept { if(v<0)return false;fechaCreacion=v;return true; }
bool Taller::setFechaUltimaModificacion(time_t v) noexcept { if(v<0)return false;fechaUltimaModificacion=v;return true; }
bool Taller::estaCompleto() const noexcept { return nombre[0] && rif[0] && direccion[0] && telefono[0]; }
size_t Taller::obtenerTamano() noexcept { return sizeof(Taller); }
